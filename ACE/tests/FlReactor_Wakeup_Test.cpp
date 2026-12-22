//=============================================================================
/**
 * @file FlReactor_Wakeup_Test.cpp
 *
 * Verify that FLTK dispatches the current ACE interests without a window.
 */
//=============================================================================

#include "test_config.h"
#include "ace/FlReactor/FlReactor.h"
#include "ace/INET_Addr.h"
#include "ace/SOCK_Dgram.h"
#include "ace/OS_NS_sys_socket.h"
#if defined (ACE_LINUX)
# include "ace/OS_NS_unistd.h"
# include "ace/Signal.h"
#endif
#include <FL/Fl.H>

namespace
{
  class Handler : public ACE_Event_Handler
  {
  public:
    int handle_input (ACE_HANDLE fd) override
    {
      if (consume_)
        {
          char data;
          ACE_TEST_ASSERT (ACE_OS::recv (fd, &data, 1) == 1);
        }
      ++reads_;
      return 0;
    }

    int handle_output (ACE_HANDLE) override
    {
      ++writes_;
      return 0;
    }

    int handle_exception (ACE_HANDLE) override
    {
      ++notifications_;
      return 0;
    }

    int handle_timeout (ACE_Time_Value const &, void const *) override
    {
      ++timers_;
      return 0;
    }

    bool consume_ {};
    int timers_ {};
    int reads_ {};
    int writes_ {};
    int notifications_ {};
  };

  struct Deferred_Timer
  {
    ACE_FlReactor &reactor;
    Handler &handler;

    static void schedule (void *arg)
    {
      Deferred_Timer &timer = *static_cast<Deferred_Timer *> (arg);
      ACE_TEST_ASSERT (timer.reactor.schedule_timer (&timer.handler, nullptr, ACE_Time_Value::zero,
                                                     ACE_Time_Value::zero) != -1);
    }
  };

  void test_deferred_timer ()
  {
    Handler handler;
    ACE_FlReactor reactor;
    Deferred_Timer timer {reactor, handler};
    Fl::add_timeout (0, Deferred_Timer::schedule, &timer);

    // Begin an indefinite ACE wait with only an FLTK timeout queued.
    int dispatched {};
    while (handler.timers_ == 0)
      {
        int const result = reactor.handle_events ();
        ACE_TEST_ASSERT (result >= 0);
        dispatched += result;
      }
    ACE_TEST_ASSERT (handler.timers_ == 1 && dispatched == 1);
  }

  struct Nested_Loop
  {
    ACE_FlReactor &reactor;
    ACE_SOCK_Dgram &socket;
    ACE_INET_Addr const &address;
    Handler &handler;

    static void run (void *arg)
    {
      Nested_Loop &loop = *static_cast<Nested_Loop *> (arg);
      ACE_TEST_ASSERT (loop.socket.send ("x", 1, loop.address) == 1);
      long const timer = loop.reactor.schedule_timer (&loop.handler, nullptr, ACE_Time_Value::zero,
                                                      ACE_Time_Value (0, 10000));
      ACE_TEST_ASSERT (timer != -1);
      // A modal loop must consume I/O and rearm a recurring ACE timer
      // before returning to the surrounding handle_events().
      for (int i = 0; i < 100 && (loop.handler.reads_ == 0 || loop.handler.timers_ < 2); ++i)
        Fl::wait (0.02);
      ACE_TEST_ASSERT (loop.handler.reads_ == 1 && loop.handler.timers_ >= 2);
      ACE_TEST_ASSERT (loop.reactor.cancel_timer (timer) == 0);
    }
  };

  void test_nested_loop (ACE_SOCK_Dgram &socket, ACE_INET_Addr const &address)
  {
    Handler handler;
    handler.consume_ = true;
    ACE_FlReactor reactor;
    ACE_TEST_ASSERT (reactor.register_handler (socket.get_handle (), &handler, ACE_Event_Handler::READ_MASK) == 0);
    Nested_Loop loop {reactor, socket, address, handler};
    Fl::add_timeout (0, Nested_Loop::run, &loop);
    ACE_Time_Value limit (1);
    int const dispatched = reactor.handle_events (limit);
    ACE_TEST_ASSERT (dispatched == handler.reads_ + handler.timers_);
    ACE_TEST_ASSERT (reactor.close () == 0);
    ACE_TEST_ASSERT (reactor.cancel_timer (&handler) == 0);
    ACE_TEST_ASSERT (reactor.cancel_timer (1L) == 0);
    ACE_TEST_ASSERT (reactor.handle_events (limit) == -1);
  }

#if defined (ACE_LINUX)
  volatile sig_atomic_t interrupted {};

  void alarm_handler (int)
  {
    interrupted = 1;
  }

  void test_interrupted_wait (bool restart)
  {
    ACE_FlReactor reactor (ACE_Select_Reactor::DEFAULT_SIZE, restart);
    ACE_Sig_Action action (alarm_handler);
    ACE_Sig_Action original;
    ACE_TEST_ASSERT (action.register_action (SIGALRM, &original) == 0);

    ACE_Time_Value remaining (0, 250000);
    interrupted = 0;
    ACE_OS::ualarm (30000);
    int const result = reactor.handle_events (remaining);
    int const error = errno;
    ACE_OS::ualarm (0);
    ACE_TEST_ASSERT (action.restore_action (SIGALRM, original) == 0);

    ACE_TEST_ASSERT (interrupted == 1);
    if (restart)
      {
        ACE_TEST_ASSERT (result == 0 && remaining < ACE_Time_Value (0, 10000));
      }
    else
      {
        ACE_TEST_ASSERT (result == -1 && error == EINTR);
      }
  }
#endif

  class Close_Test_Reactor : public ACE_FlReactor
  {
  public:
    bool watches_write (ACE_HANDLE fd) const { return this->wait_set_.wr_mask_.is_set (fd); }
  };

  void test_handlerless_close (ACE_HANDLE fd, bool explicit_close)
  {
    Handler handler;
    ACE_INET_Addr const address (u_short {}, static_cast<ACE_UINT32> (INADDR_LOOPBACK));
    ACE_SOCK_Dgram higher;
    ACE_TEST_ASSERT (higher.open (address) == 0);
    {
      Close_Test_Reactor reactor;
      ACE_TEST_ASSERT (reactor.register_handler (higher.get_handle (), &handler, ACE_Event_Handler::NULL_MASK) == 0);
      ACE_TEST_ASSERT (reactor.schedule_wakeup (fd, ACE_Event_Handler::WRITE_MASK) == 0);
      ACE_TEST_ASSERT (reactor.watches_write (fd));
      ACE_TEST_ASSERT (reactor.schedule_timer (&handler, nullptr, ACE_Time_Value::zero,
                                              ACE_Time_Value::zero) != -1);
      if (explicit_close)
        {
          ACE_TEST_ASSERT (reactor.close () == 0);
          ACE_TEST_ASSERT (!reactor.watches_write (fd));
        }
    }
    // Closing also cancels the queued FLTK timer.
#if defined (ACE_LINUX)
    // An open, writable socket would immediately wake the FLTK poll.
    ACE_TEST_ASSERT (Fl::wait (0) == 0);
#else
    Fl::wait (0);
#endif
    ACE_TEST_ASSERT (handler.timers_ == 0);
    ACE_TEST_ASSERT (higher.close () == 0);
  }

}

int
run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("FlReactor_Wakeup_Test"));
  ACE_SOCK_Dgram socket;
  ACE_INET_Addr address (u_short {}, static_cast<ACE_UINT32> (INADDR_LOOPBACK));
  ACE_TEST_ASSERT (socket.open (address) == 0);
  ACE_TEST_ASSERT (socket.get_local_addr (address) == 0);
  ACE_HANDLE const fd = socket.get_handle ();
  Handler handler;
  ACE_FlReactor reactor;

  // Drive FLTK directly so a later ACE select cannot hide a missing watch.
  ACE_TEST_ASSERT (reactor.register_handler (fd, &handler, ACE_Event_Handler::WRITE_MASK) == 0);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.writes_ == 1);
  ACE_TEST_ASSERT (reactor.remove_handler (fd, ACE_Event_Handler::ALL_EVENTS_MASK) == 0);

  ACE_TEST_ASSERT (reactor.register_handler (fd, &handler, ACE_Event_Handler::NULL_MASK) == 0);
  ACE_TEST_ASSERT (reactor.schedule_wakeup (fd, ACE_Event_Handler::READ_MASK) == 0);
  ACE_TEST_ASSERT (socket.send ("x", 1, address) == 1);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.reads_ == 1);

  ACE_TEST_ASSERT (reactor.schedule_wakeup (fd, ACE_Event_Handler::WRITE_MASK) != -1);
  ACE_TEST_ASSERT (reactor.remove_handler (fd, ACE_Event_Handler::WRITE_MASK | ACE_Event_Handler::DONT_CALL) == 0);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.reads_ == 2 && handler.writes_ == 1);

  ACE_TEST_ASSERT (reactor.suspend_handler (fd) == 0);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.reads_ == 2);
  ACE_TEST_ASSERT (reactor.resume_handler (fd) == 0);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.reads_ == 3);
  // The pending datagram is consumed during this call. Count it once.
  handler.consume_ = true;
  ACE_TEST_ASSERT (reactor.handle_events () == 1);
  ACE_TEST_ASSERT (handler.reads_ == 4);
  ACE_TEST_ASSERT (reactor.schedule_timer (&handler, nullptr, ACE_Time_Value::zero,
                                          ACE_Time_Value::zero) != -1);
  ACE_TEST_ASSERT (reactor.handle_events () == 1);
  ACE_TEST_ASSERT (handler.timers_ == 1);
  ACE_TEST_ASSERT (reactor.remove_handler (fd, ACE_Event_Handler::ALL_EVENTS_MASK) == 0);

#if ACE_DISABLE_NOTIFY_PIPE_DEFAULT == 0
  ACE_TEST_ASSERT (reactor.notify (&handler, ACE_Event_Handler::EXCEPT_MASK) == 0);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.notifications_ == 1);
#endif
  ACE_TEST_ASSERT (reactor.close () == 0);
  test_deferred_timer ();
  test_nested_loop (socket, address);
  test_handlerless_close (fd, true);
  test_handlerless_close (fd, false);
#if defined (ACE_LINUX)
  test_interrupted_wait (false);
  test_interrupted_wait (true);
#endif
  ACE_TEST_ASSERT (socket.close () == 0);
  ACE_END_TEST;
  return 0;
}
