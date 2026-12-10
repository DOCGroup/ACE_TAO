
//=============================================================================
/**
 *  @file    Reactor_Handler_Range_Test.cpp
 *
 *  This test verifies that a handler bound without any mask bits (for
 *  example registered with NULL_MASK) stays reachable after the highest
 *  registered handle is removed. The select-based handler repository used
 *  to recompute its range from the handle sets only, which dropped such a
 *  handler: find() and the close() iteration no longer saw it.
 *
 *  @author Johnny Willemsen
 */
//=============================================================================

#include "test_config.h"
#include "ace/ACE.h"
#include "ace/Reactor.h"
#include "ace/Select_Reactor.h"
#include "ace/TP_Reactor.h"
#include "ace/INET_Addr.h"
#include "ace/SOCK_Dgram.h"

// Records whether handle_close() was called.
class Range_Handler : public ACE_Event_Handler
{
public:
  explicit Range_Handler (ACE_HANDLE handle) : handle_ (handle) {}

  ACE_HANDLE get_handle () const override { return this->handle_; }

  int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override
  {
    this->closed_ = true;
    return 0;
  }

  ACE_HANDLE const handle_;
  bool closed_ {false};
};

static int
test_handler_range (ACE_Reactor_Impl &reactor_impl,
                    const char *reactor_type)
{
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Testing handler range with %C\n"),
              reactor_type));

  ACE_Reactor reactor (&reactor_impl, false);

  // Open the sockets after the reactor so both are above its
  // notification handles.
  ACE_INET_Addr const address (u_short {}, static_cast<ACE_UINT32> (INADDR_LOOPBACK));
  ACE_SOCK_Dgram first;
  if (first.open (address) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("No loopback UDP socket (%p), skipping %C\n"),
                  ACE_TEXT ("open"),
                  reactor_type));
      return 0;
    }
  ACE_SOCK_Dgram second;
  if (second.open (address) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("No second loopback UDP socket (%p), skipping %C\n"),
                  ACE_TEXT ("open"),
                  reactor_type));
      first.close ();
      return 0;
    }
  bool const first_is_lower = first.get_handle () < second.get_handle ();
  Range_Handler idle (first_is_lower ? first.get_handle () : second.get_handle ());
  Range_Handler active (first_is_lower ? second.get_handle () : first.get_handle ());

  int errors {};
  if (reactor.register_handler (&idle, ACE_Event_Handler::NULL_MASK) != 0
      || reactor.register_handler (&active, ACE_Event_Handler::READ_MASK) != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("%C: %p\n"), reactor_type,
                  ACE_TEXT ("register_handler")));
      ++errors;
    }
  else
    {
      // Removing the highest handle shrinks the repository range.
      if (reactor.remove_handler (&active,
                                  ACE_Event_Handler::READ_MASK
                                  | ACE_Event_Handler::DONT_CALL) != 0)
        {
          ACE_ERROR ((LM_ERROR, ACE_TEXT ("%C: %p\n"), reactor_type,
                      ACE_TEXT ("remove_handler (active)")));
          ++errors;
        }

      // The idle handler is in no handle set but must still be found.
      ACE_Event_Handler *found = nullptr;
      if (reactor.handler (idle.get_handle (), ACE_Event_Handler::NULL_MASK, &found) != 0
          || found != &idle)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%C: idle handler not found after removing a higher handle\n"),
                      reactor_type));
          ++errors;
        }
      if (found != nullptr)
        {
          found->remove_reference ();
        }

      // ... and still be removable, with its handle_close() called.
      if (reactor.remove_handler (&idle, ACE_Event_Handler::ALL_EVENTS_MASK) != 0
          || !idle.closed_)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%C: idle handler could not be removed\n"),
                      reactor_type));
          ++errors;
        }
    }

  if (errors == 0)
    {
      ACE_TEST_ASSERT (reactor.register_handler (&active, ACE_Event_Handler::READ_MASK) == 0);
      ACE_TEST_ASSERT (reactor.schedule_wakeup (idle.get_handle (), ACE_Event_Handler::WRITE_MASK) == 0);
      ACE_TEST_ASSERT (reactor.remove_handler (&active, ACE_Event_Handler::ALL_EVENTS_MASK) == 0);
      // check_handles() must still be able to clear a handlerless wakeup
      // after the highest registered handler has been removed.
      ACE_TEST_ASSERT (reactor.mask_ops (idle.get_handle (), 0, ACE_Reactor::GET_MASK)
                       == ACE_Event_Handler::WRITE_MASK);
      ACE_TEST_ASSERT (reactor.remove_handler (idle.get_handle (), ACE_Event_Handler::ALL_EVENTS_MASK) == -1);
      ACE_Time_Value zero;
      ACE_TEST_ASSERT (reactor.work_pending (zero) == 0);
    }

  // Close the reactor while the stack handlers still exist, so a handler
  // left registered on an error path is not touched after destruction.
  reactor.close ();
  first.close ();
  second.close ();
  return errors;
}

int
run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Reactor_Handler_Range_Test"));

  int errors {};
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  if (ACE::max_handles () > ACE_Handle_Set::MAXSIZE)
    {
      // The repository has room for this handle, but the bitmap does not.
      Range_Handler handler (ACE_Handle_Set::MAXSIZE);
      ACE_Select_Reactor reactor (ACE_Handle_Set::MAXSIZE + 1);
      ACE_TEST_ASSERT (reactor.initialized ());
      errno = 0;
      ACE_TEST_ASSERT (reactor.register_handler (&handler, ACE_Event_Handler::READ_MASK) == -1);
      ACE_TEST_ASSERT (errno == EINVAL);
      ACE_TEST_ASSERT (reactor.find_handler (handler.get_handle ()) == nullptr);
      ACE_TEST_ASSERT (reactor.schedule_wakeup (handler.get_handle (), ACE_Event_Handler::NULL_MASK) == -1);
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Descriptor limit too low for the oversized reactor test\n")));
    }
#endif
  {
    ACE_Select_Reactor select_reactor;
    errors += test_handler_range (select_reactor, "ACE_Select_Reactor");
  }
  {
    ACE_TP_Reactor tp_reactor;
    errors += test_handler_range (tp_reactor, "ACE_TP_Reactor");
  }

  ACE_END_TEST;
  return errors;
}
