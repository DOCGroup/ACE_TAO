// Listing 1 code/ch20
#include "ace/Timer_Queue.h"
#include "ace/Timer_Heap.h"
#include "ace/Timer_Wheel.h"
#include "ace/Timer_Hash.h"
#include "ace/Timer_List.h"

#include "CB.h"
#include "TimerDispatcher.h"

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  CB cb[10] {};
  long args[10] {};

#if defined (HEAP)
  ACE_Timer_Heap timer_queue;
#elif defined (HASH)
  ACE_Timer_Hash timer_queue;
#elif defined (WHEEL)
  ACE_Timer_Wheel timer_queue;
#else
  ACE_Timer_List timer_queue;
#endif
  Timer::instance ()->set (&timer_queue);

  for (long i = 0; i < 10; ++i)
    {
      ACE_Time_Value const timeout (i);
      args[i] = Timer::instance ()->schedule (&cb[i], &args[i], timer_queue.gettimeofday () + ACE_Time_Value (5),
                                              timeout);
      if (args[i] == -1)
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot schedule timer\n")), 1);
        }
      cb[i].setID (args[i]);
    }

  // "run" the timer.
  Timer::instance ()->wait_for_event ();

  return 0;
}
// Listing 1
