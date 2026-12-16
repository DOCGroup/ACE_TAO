#include "ace/OS_NS_sys_time.h"
#include "ace/Log_Msg.h"
#include "Upcall.h"
#include "PTimerDispatcher.h"

// Listing 2 code/ch20
// The signature of this method changed at ACE 5.4. The 'recurring_timer'
// parameter was added.
int
UpcallHandler::timeout (PTimerQueue &,
                        PCB *handler,
                        void const *arg,
                        int /* recurring_timer */,
                        ACE_Time_Value const &)
{
  ACE_TRACE ("UpcallHandler::timeout");

  return (*handler).handleEvent (arg);
}

#if 0
// This method was removed at ACE 5.4. Replaced by cancel_type() and
// cancel_timer().
int
UpcallHandler::cancellation (PTimerQueue &,
                             PCB *handler)
{
  ACE_TRACE ("UpcallHandler::cancellation");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %Ld has been cancelled\n"),
              handler->getID ()));

  return handler->handleCancel ();
}
#endif /* 0 */

// This method is called when the timer is canceled
int
UpcallHandler::deletion (PTimerQueue &,
                         PCB *handler,
                         void const *)
{
  ACE_TRACE ("UpcallHandler::deletion");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %Ld has been deleted\n"),
              handler->getID ()));

  return handler->handleClose ();
}
// Listing 2

// *** The rest of the UpcallHandler methods were added for ACE 5.4 ***

// This method is called when a timer is registered.
int
UpcallHandler::registration (PTimerQueue &,
                             PCB *handler,
                             void const *)
{
  ACE_TRACE ("UpcallHandler::registration");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %@ has been registered.\n"),
              handler));
  return 0;
}

// This method is called at expiration time, before the actual upcall
// to the handler is made. ACE uses this to adjust reference counts
// when needed.
int
UpcallHandler::preinvoke (PTimerQueue &,
                          PCB *handler,
                          void const *,
                          int,
                          ACE_Time_Value const &,
                          void const *&)
{
  ACE_TRACE ("UpcallHandler::preinvoke");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %Ld is about to upcalled.\n"),
              handler->getID ()));
  return 0;
}

// This method is called at expiration time, after the actual upcall
// to the handler returns. ACE uses this to adjust reference counts
// when needed.
int
UpcallHandler::postinvoke (PTimerQueue &,
                           PCB *handler,
                           void const *,
                           int,
                           ACE_Time_Value const &,
                           void const *)
{
  ACE_TRACE ("UpcallHandler::postinvoke");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %Ld returned from upcall.\n"),
              handler->getID ()));
  return 0;
}

// This method is called when a handler is cancelled
int
UpcallHandler::cancel_type (PTimerQueue &,
                            PCB *handler,
                            int dont_call,
                            int &)
{
  ACE_TRACE ("UpcallHandler::cancel_type");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %Ld has been cancelled\n"),
              handler->getID ()));
  if (!dont_call)
  {
    return handler->handleCancel ();
  }
  return 0;
}

// This method is called when a timer is cancelled
int
UpcallHandler::cancel_timer (PTimerQueue &,
                             PCB *handler,
                             int dont_call,
                             int)
{
  ACE_TRACE ("UpcallHandler::cancel_timer");

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Handler %Ld has been cancelled\n"),
              handler->getID ()));
  if (!dont_call)
  {
    return handler->handleCancel ();
  }
  return 0;
}

// Listing 3 code/ch20
int ACE_TMAIN (int, ACE_TCHAR *[])
{
  PCB callbacks[2];
  long ids[2] {};
  PTimerHeap timer_queue;
  PTimer::instance ()->set (&timer_queue);

  ACE_Time_Value const tv = ACE_OS::gettimeofday () + ACE_Time_Value (20);

  // The callbacks receive the IDs assigned by the timer queue.
  for (int i = 0; i < 2; ++i)
    {
      ids[i] = PTimer::instance ()->schedule (&callbacks[i], &ids[i], tv, ACE_Time_Value (i + 1));
      if (ids[i] == -1)
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot schedule timer\n")), 1);
        }
      callbacks[i].setID (ids[i]);
    }

  // Run the timer event loop forever.
  PTimer::instance ()->wait_for_event ();

  return 0;
}
// Listing 3

