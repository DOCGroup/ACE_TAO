#include "PCB.h"
#include "ace/Log_Msg.h"
#include "PTimerDispatcher.h"

int PCB::handleEvent (void const *arg)
{
  ACE_TRACE ("PCB::handleEvent");

  long const *val = static_cast<long const *> (arg);
  ACE_ASSERT ((*val) == timerID_);

  ACE_UNUSED_ARG (val);

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT("Timer %Ld expiry handled by thread %t\n"),
              timerID_));
  if (count_ == 5)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Resetting interval for timer %Ld\n"),
                  timerID_));

      // New interval is 10 ms.
      ACE_Time_Value const interval (0, 10000);
      if (PTimer::instance ()->reset_interval (timerID_, interval) == -1)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Cannot reset interval for timer %Ld\n"), timerID_),
                            -1);
        }
    }

  if (count_++ == 10)
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Canceling %Ld\n"),
                  timerID_));
      PTimer::instance ()->cancel (this);
    }

  return 0;
}

void
PCB::setID (long timerID)
{
  ACE_TRACE ("PCB::setID");
  timerID_ = timerID;
}

long
PCB::getID () const
{
  ACE_TRACE ("PCB::getID");
  return timerID_;
}

int
PCB::handleClose ()
{
  ACE_TRACE ("PCB::handleClose");
  return 0;
}

int
PCB::handleCancel ()
{
  ACE_TRACE ("PCB::handleCancel");
  return 0;
}
