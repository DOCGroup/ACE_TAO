#include "ace/Log_Msg.h"
#include "CB.h"
#include "TimerDispatcher.h"

// Listing 1 code/ch20
int CB::handle_timeout (ACE_Time_Value const &,
                        void const *arg)
{
  ACE_TRACE ("CB::handle_timeout");

  long const *val = static_cast<long const *> (arg);
  ACE_ASSERT ((*val) == timerID_);

  ACE_UNUSED_ARG (val);

  if (count_ == 5)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Resetting interval for timer %Ld\n"),
                  timerID_));

      // New interval is 10 ms.
      ACE_Time_Value const interval (0L, 1000L);
      int const status = Timer::instance ()->reset_interval
                                         (timerID_, interval);
#if defined (ACE_NDEBUG)
      ACE_UNUSED_ARG (status);
#else
      ACE_ASSERT (status != -1);
#endif
    }

  if (count_++ == 10)
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Canceling %Ld\n"),
                  timerID_));
      int const cancel_result = Timer::instance ()->cancel (this);
      ACE_TEST_ASSERT (cancel_result != 0);
    }

  return 0;
}
// Listing 1

void
CB::setID (long timerID)
{
  ACE_TRACE ("CB::setID");
  timerID_ = timerID;
}

long
CB::getID () const
{
  ACE_TRACE ("CB::getID");
  return timerID_;
}

int
CB::handle_close (ACE_HANDLE, ACE_Reactor_Mask)
{
  ACE_TRACE ("CB::handle_close");
  return 0;
}
