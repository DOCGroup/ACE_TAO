
//=============================================================================
/**
 *  @file    Reactor_Registration_Test.cpp
 *
 *  This is a test of registering handlers with the Reactor.
 *
 *  @author Irfan Pyarali <irfan@oomworks.com>
 */
//=============================================================================

#include "test_config.h"
#include "ace/Pipe.h"
#include "ace/Reactor.h"
#include "ace/Select_Reactor.h"
#include "ace/TP_Reactor.h"
#include "ace/WFMO_Reactor.h"
#include "ace/ACE.h"
#include <cstdint>

static const char message[] = "abcdefghijklmnopqrstuvwxyz";
static constexpr size_t message_size = 26;
static int iteration = 1;

class Event_Handler : public ACE_Event_Handler
{
public:
  Event_Handler (ACE_Reactor &reactor,
                 ACE_HANDLE read,
                 ACE_HANDLE write);

  ~Event_Handler () override;

  int handle_input (ACE_HANDLE fd = ACE_INVALID_HANDLE) override;

  int handle_close (ACE_HANDLE handle,
                    ACE_Reactor_Mask close_mask) override;

  ACE_Pipe pipe_;
  bool ok_;
};

Event_Handler::Event_Handler (ACE_Reactor &reactor,
                              ACE_HANDLE read,
                              ACE_HANDLE write)
  : ACE_Event_Handler (&reactor),
    pipe_ (read, write),
    ok_ (false)
{
  if (read == ACE_INVALID_HANDLE)
    {
      if (0 != this->pipe_.open ())
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%p\n"),
                      ACE_TEXT ("Event_Handler pipe")));
          return;
        }
    }

  if (0 != this->reactor ()->register_handler (this->pipe_.read_handle (),
                                               this,
                                               ACE_Event_Handler::READ_MASK))
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("Event_Handler register_handler")));
      return;
    }

  ssize_t result = ACE::send_n (this->pipe_.write_handle (),
                                message,
                                message_size);
  if (result != ssize_t (message_size))
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Event_Handler sent %b bytes; should be %B\n"),
                  result, message_size));
      if (result <= 0)
        return;
    }

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Event_Handler::Event_Handler for %@\n"),
              this));
  this->ok_ = true;
}

Event_Handler::~Event_Handler ()
{
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Event_Handler::~Event_Handler for %@\n"),
              this));
}

int
Event_Handler::handle_input (ACE_HANDLE handle)
{
  char buf[message_size + 1];

  ssize_t result =
    ACE::recv_n (handle,
                 buf,
                 sizeof buf - 1);
  if (result != static_cast<ssize_t> (message_size))
    ACE_ERROR ((LM_ERROR, ACE_TEXT ("Handler recv'd %b bytes; expected %B\n"),
                result, message_size));
  buf[result > 0 ? result : 0] = '\0';

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Message %C received for %@\n"),
              buf,
              this));

  return -1;
}

int
Event_Handler::handle_close (ACE_HANDLE,
                             ACE_Reactor_Mask)
{
  switch (iteration)
    {
    case 1:
      new Event_Handler (*this->reactor (),
                         ACE_INVALID_HANDLE,
                         ACE_INVALID_HANDLE);
      break;
    case 2:
      new Event_Handler (*this->reactor (),
                         this->pipe_.read_handle (),
                         this->pipe_.write_handle ());
      break;
    case 3:
      this->reactor ()->end_reactor_event_loop ();
      break;
    }

  iteration++;
  delete this;

  return 0;
}

void
test (ACE_Reactor_Impl &reactor_impl,
      const char *reactor_type)
{
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("\nTesting with %C\n\n"),
              reactor_type));

  ACE_Reactor reactor (&reactor_impl,
                       false);

  Event_Handler *e = new Event_Handler (reactor,
                                        ACE_INVALID_HANDLE,
                                        ACE_INVALID_HANDLE);
  if (!e->ok_)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Error initializing test; aborting.\n")));
      delete e;
      return;
    }

  reactor.run_reactor_event_loop ();
}

static void
test_registered_masks ()
{
  struct Handler : ACE_Event_Handler
  {
    int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override
    {
      ++closes;
      return 0;
    }
    int closes {};
  } handler;

  ACE_Select_Reactor reactor;
  ACE_Pipe pipe;
  ACE_TEST_ASSERT (pipe.open () == 0);
  ACE_HANDLE const handle = pipe.read_handle ();
  int const read = ACE_Event_Handler::READ_MASK;
  int const write = ACE_Event_Handler::WRITE_MASK;
  int const except = ACE_Event_Handler::EXCEPT_MASK;
  int const accept = ACE_Event_Handler::ACCEPT_MASK;
  int const connect = ACE_Event_Handler::CONNECT_MASK;
#if defined (ACE_WIN32)
  int const connect_bits = read | write | except;
#else
  int const connect_bits = read | write;
#endif

  int const all = read | write | except;
  struct Mask_Case
  {
    int requested;
    int bits;
  };
  Mask_Case const cases[] = {
    {read, read}, {write, write}, {except, except}, {accept, read}, {connect, connect_bits}
  };
  ACE_TEST_ASSERT (reactor.register_handler (handle, &handler, all) == 0);
  for (Mask_Case const &mask : cases)
    {
      ACE_TEST_ASSERT (reactor.mask_ops (handle, mask.requested, ACE_Reactor::CLR_MASK) == all);
      ACE_TEST_ASSERT (reactor.mask_ops (handle, 0, ACE_Reactor::GET_MASK) == (all & ~mask.bits));
      ACE_TEST_ASSERT (reactor.mask_ops (handle, mask.requested, ACE_Reactor::ADD_MASK) == (all & ~mask.bits));
      ACE_TEST_ASSERT (reactor.mask_ops (handle, mask.requested, ACE_Reactor::SET_MASK) == all);
      ACE_TEST_ASSERT (reactor.mask_ops (handle, all, ACE_Reactor::SET_MASK) == mask.bits);
    }
  ACE_TEST_ASSERT (reactor.mask_ops (handle, connect, ACE_Reactor::SET_MASK) == all);

  ACE_TEST_ASSERT (reactor.suspend_handler (handle) == 0);
  ACE_TEST_ASSERT (reactor.handler (handle, connect_bits) == -1);
  ACE_TEST_ASSERT (reactor.mask_ops (handle, 0, ACE_Reactor::GET_MASK) == connect_bits);
  ACE_TEST_ASSERT (reactor.resume_handler (handle) == 0);
  ACE_TEST_ASSERT (reactor.handler (handle, connect_bits) == 0);
  ACE_TEST_ASSERT (reactor.mask_ops (handle, 0, ACE_Reactor::GET_MASK) == connect_bits);

  // Leave the closed socket registered in multiple masks. Recovery must
  // remove the handler and invoke handle_close exactly once.
  ACE_TEST_ASSERT (pipe.close_read () == 0);
  ACE_Time_Value poll = ACE_Time_Value::zero;
  ACE_TEST_ASSERT (reactor.handle_events (poll) >= 0);
  ACE_TEST_ASSERT (reactor.find_handler (handle) == nullptr);
  ACE_TEST_ASSERT (handler.closes == 1);
  ACE_TEST_ASSERT (pipe.close_write () == 0);
}

#if defined (ACE_WIN32)
static void
test_mask_capacity ()
{
  // Registration manipulates these handle values without polling them.
  struct Handler : ACE_Event_Handler {};
  Handler handler;
  ACE_Select_Reactor reactor (nullptr, nullptr, 1);
  ACE_Reactor_Mask const rw = ACE_Event_Handler::READ_MASK | ACE_Event_Handler::WRITE_MASK;
  ACE_HANDLE const subject = reinterpret_cast<ACE_HANDLE> (static_cast<std::uintptr_t> (ACE_FD_SETSIZE + 1));
  for (std::uintptr_t i = 1; i <= ACE_FD_SETSIZE; ++i)
    {
      ACE_TEST_ASSERT (reactor.register_handler (reinterpret_cast<ACE_HANDLE> (i), &handler,
                                                 ACE_Event_Handler::WRITE_MASK) == 0);
    }

  ACE_TEST_ASSERT (reactor.register_handler (subject, &handler, rw) == -1);
  ACE_TEST_ASSERT (reactor.find_handler (subject) == nullptr);
  ACE_TEST_ASSERT (reactor.register_handler (subject, &handler, ACE_Event_Handler::EXCEPT_MASK) == 0);
  ACE_TEST_ASSERT (reactor.register_handler (subject, &handler, rw) == -1);
  ACE_TEST_ASSERT (reactor.mask_ops (subject, 0, ACE_Reactor::GET_MASK) == ACE_Event_Handler::EXCEPT_MASK);

  for (std::uintptr_t i = 1; i <= ACE_FD_SETSIZE; ++i)
    {
      ACE_TEST_ASSERT (reactor.suspend_handler (reinterpret_cast<ACE_HANDLE> (i)) == 0);
    }
  ACE_TEST_ASSERT (reactor.mask_ops (subject, rw, ACE_Reactor::SET_MASK) == ACE_Event_Handler::EXCEPT_MASK);
  ACE_TEST_ASSERT (reactor.suspend_handler (subject) == -1);
  ACE_TEST_ASSERT (reactor.mask_ops (subject, 0, ACE_Reactor::GET_MASK) == static_cast<int> (rw));

  ACE_HANDLE const first = reinterpret_cast<ACE_HANDLE> (static_cast<std::uintptr_t> (1));
  ACE_TEST_ASSERT (reactor.resume_handler (first) == 0);
  ACE_TEST_ASSERT (reactor.suspend_handler (subject) == 0);
  for (std::uintptr_t i = 2; i <= ACE_FD_SETSIZE; ++i)
    {
      ACE_TEST_ASSERT (reactor.resume_handler (reinterpret_cast<ACE_HANDLE> (i)) == 0);
    }
  ACE_TEST_ASSERT (reactor.resume_handler (subject) == -1);
  ACE_TEST_ASSERT (reactor.mask_ops (subject, 0, ACE_Reactor::GET_MASK) == static_cast<int> (rw));
  ACE_TEST_ASSERT (reactor.suspend_handler (first) == 0);
  ACE_TEST_ASSERT (reactor.resume_handler (subject) == 0);
}
#endif /* ACE_WIN32 */

int
run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Reactor_Registration_Test"));

  test_registered_masks ();

#if defined (ACE_WIN32)
  test_mask_capacity ();
#endif

  iteration = 1;
  ACE_Select_Reactor select_reactor;
  test (select_reactor, "ACE_Select_Reactor");

  iteration = 1;
  ACE_TP_Reactor tp_reactor;
  test (tp_reactor, "ACE_TP_Reactor");

  // The ACE_WFMO_Reactor stuff needs Winsock2
#if defined (ACE_WIN32) && \
    (defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0))
  iteration = 1;
  ACE_WFMO_Reactor wfmo_reactor;
  test (wfmo_reactor, "ACE_WFMO_Reactor");
#endif /* ACE_WIN32 && ACE_HAS_WINSOCK2 */

  ACE_END_TEST;

  return 0;
}
