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
#include <FL/Fl.H>

namespace
{
  class Handler : public ACE_Event_Handler
  {
  public:
    int handle_input (ACE_HANDLE) override
    {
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

    int reads_ {};
    int writes_ {};
    int notifications_ {};
  };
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
  ACE_TEST_ASSERT (reactor.remove_handler (fd, ACE_Event_Handler::ALL_EVENTS_MASK) == 0);

#if ACE_DISABLE_NOTIFY_PIPE_DEFAULT == 0
  ACE_TEST_ASSERT (reactor.notify (&handler, ACE_Event_Handler::EXCEPT_MASK) == 0);
  Fl::wait (0);
  ACE_TEST_ASSERT (handler.notifications_ == 1);
#endif
  ACE_TEST_ASSERT (socket.close () == 0);
  ACE_END_TEST;
  return 0;
}
