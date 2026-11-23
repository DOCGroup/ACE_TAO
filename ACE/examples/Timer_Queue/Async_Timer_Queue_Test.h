
//=============================================================================
/**
 *  @file Async_Timer_Queue_Test.h
 *
 *    This test exercises the @c ACE_Asynch_Timer_Queue_Adapter
 *    using an @c ACE_Timer_Heap.
 *
 *  @author Douglas C. Schmidt and Sergio Flores-Gaitan
 */
//=============================================================================

#ifndef _ASYNC_TIMER_QUEUE_TEST_H_
#define _ASYNC_TIMER_QUEUE_TEST_H_

#include "ace/Signal.h"
#include "ace/svc_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Timer_Heap.h"
#include "ace/Timer_Queue_Adapters.h"

#include "Driver.h"

/**
 * @class Async_Timer_Handler
 *
 * @brief Target of the asynchronous timeout operation.
 */
class Async_Timer_Handler : public ACE_Event_Handler
{
public:
  Async_Timer_Handler () = default;

  Async_Timer_Handler (Async_Timer_Handler const &) = delete;
  Async_Timer_Handler (Async_Timer_Handler &&) = delete;
  Async_Timer_Handler &operator= (Async_Timer_Handler const &) = delete;
  Async_Timer_Handler &operator= (Async_Timer_Handler &&) = delete;

  /// Callback hook invoked by the @c Timer_Queue.
  int handle_timeout (ACE_Time_Value const &tv,
                      void const *arg) override;
};

/**
 * @class Async_Timer_Queue
 *
 * @brief Asynchronous Timer Queue Singleton.
 *
 * We use this class to avoid global variables and to
 * consolidate all the Timer Queue processing in one central
 * place.
 */
class Async_Timer_Queue
{
public:
  Async_Timer_Queue (Async_Timer_Queue const &) = delete;
  Async_Timer_Queue (Async_Timer_Queue &&) = delete;
  Async_Timer_Queue &operator= (Async_Timer_Queue const &) = delete;
  Async_Timer_Queue &operator= (Async_Timer_Queue &&) = delete;
  using ACTION = int (Async_Timer_Queue::*) (void *);

   /// Singleton access point.
  static Async_Timer_Queue *instance ();

  /// Schedule a timer to expire @a microsecs in the future.
  void schedule (u_int microsecs);

  /// Cancel a timer with @a timer_id.
  void cancel (long timer_id);

  /// Dump the contents of the queue.
  void dump ();

  /// hook method to schedule a timer.  Called from
  /// @c Timer_Queue_Test_Driver
  int schedule_timer (void *argument);

  /// hook method to cancel a timer.  Called from
  /// @c Timer_Queue_Test_Driver
  int cancel_timer (void *argument);

  /// hook method to list timers.  Called from
  /// @c Timer_Queue_Test_Driver
  int list_timer (void *argument);

  /// hook method to exit the timer queue.  Called from
  /// @c Timer_Queue_Test_Driver
  int shutdown_timer (void *argument);

private:
  /// Private constructor enforces the Singleton.
  Async_Timer_Queue (ACE_Sig_Set *);

  /// Pointer to the timer queue.
  static Async_Timer_Queue *instance_;

  /// The adapter is instantiated by an @c ACE_Timer_Heap.
  ACE_Async_Timer_Queue_Adapter<ACE_Timer_Heap> tq_;
};

/**
 * @class Async_Timer_Queue_Test_Driver
 *
 * @brief Async_Timer_Queue_Test_Driver
 *
 * This class implements a test driver for the
 * @c Async_Timer_Queue.  Implements a display_menu() method that
 * prints the options for a user. and init() which initializes
 * the driver.  The rest of the common functionality is in the
 * parent class @c Timer_Queue_Test_Driver.
 */
class ACE_Svc_Export Async_Timer_Queue_Test_Driver
  : public Timer_Queue_Test_Driver<Async_Timer_Queue *, Async_Timer_Queue, Async_Timer_Queue::ACTION>
{
public:
  Async_Timer_Queue_Test_Driver ();

  /// Print menu of options.
  int display_menu () override;

  /// Initializes the driver's internal variables inherited from the parent
  int init () override;
};

#endif /* _ASYNC_TIMER_QUEUE_TEST_H_ */
