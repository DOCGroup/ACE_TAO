#include "ace/ACE.h"
#include "ace/Task.h"
#include "ace/Sched_Params.h"
#include "ace/High_Res_Timer.h"
#include "ace/Barrier.h"
#include "ace/Lock_Adapter_T.h"
#include "ace/Malloc_Allocator.h"
#include "ace/Countdown_Time.h"
#include <atomic>
#include <memory>

#include "Kokyu_dsrt.h"

std::atomic<int> guid {};

struct mif_scheduler_traits
{
  using Guid_t = int;

  struct QoSDescriptor_t
  {
    using Importance_t = long;

    long importance_ {};
  };

  using QoSComparator_t = Kokyu::MIF_Comparator<QoSDescriptor_t>;

  struct Guid_Hash
  {
    u_long operator () (Guid_t guid) const
    {
      return guid;
    }
  };
};

namespace
{
  // Installed before starting any scheduler threads.
  class Queue_Test_Allocator : public ACE_New_Allocator
  {
  public:
    Queue_Test_Allocator ()
      : previous_ (ACE_Allocator::instance (this))
    {
    }

    ~Queue_Test_Allocator () override
    {
      ACE_Allocator::instance (this->previous_);
    }

    void *malloc (size_t bytes) override
    {
      if (this->allocations_left_ == 0)
        {
          return nullptr;
        }
      if (this->allocations_left_ > 0)
        {
          --this->allocations_left_;
        }
      return ACE_New_Allocator::malloc (bytes);
    }

    int allocations_left_ {-1};

  private:
    ACE_Allocator *const previous_;
  };

  bool test_queue_index_failure ()
  {
    using Comparator = Kokyu::Comparator_Adapter_Generator<mif_scheduler_traits>::MoreEligible;
    using Item = Kokyu::DSRT_Dispatch_Item<mif_scheduler_traits>;
    Queue_Test_Allocator allocator;
    Kokyu::Sched_Ready_Queue<mif_scheduler_traits, Comparator, ACE_Null_Mutex> queue;
    Kokyu::DSRT_Dispatch_Item_var<mif_scheduler_traits> found;

    // Allow the tree node allocation, then fail the GUID index allocation.
    allocator.allocations_left_ = 1;
    int const result = queue.insert (new Item (1, {10}));
    allocator.allocations_left_ = -1;
    if (result != -1 || queue.current_size () != 0
        || queue.find (1, found) != -1 || queue.most_eligible (found) != -1)
      {
        return false;
      }
    return queue.insert (new Item (1, {10})) == 0
      && queue.find (1, found) == 0 && found->guid () == 1
      && queue.remove (1) == 0 && queue.current_size () == 0;
  }
}

class MyTask : public ACE_Task_Base
{
public:
  MyTask (ACE_Barrier& bar,
          Kokyu::DSRT_Dispatcher<mif_scheduler_traits>* dispatcher,
          mif_scheduler_traits::QoSDescriptor_t const &qos,
          int exec_duration)
    : barrier_ (bar),
      dispatcher_ (dispatcher),
      qos_ (qos),
      guid_ (++guid),
      exec_duration_ (exec_duration)
  {}
  MyTask (MyTask const &) = delete;
  MyTask (MyTask &&) = delete;
  MyTask &operator= (MyTask const &) = delete;
  MyTask &operator= (MyTask &&) = delete;


  int svc () override;

 private:
  ACE_Barrier& barrier_;
  Kokyu::DSRT_Dispatcher<mif_scheduler_traits>* const dispatcher_; // Non-owning.
  mif_scheduler_traits::QoSDescriptor_t const qos_;
  mif_scheduler_traits::Guid_t const guid_;
  int const exec_duration_;
};

int MyTask::svc ()
{
  ACE_DEBUG ((LM_DEBUG, "(%t|%T): task activated\n"));
  ACE_ASSERT (dispatcher_ != nullptr);

  (void) dispatcher_->schedule (guid_, qos_);

  barrier_.wait ();

  long const prime_number = 9619899;

  ACE_High_Res_Timer timer;
  ACE_Time_Value elapsed_time {};
  ACE_Time_Value seconds_tracker {0, 0};

  ACE_Time_Value const one_second {1, 0};
  ACE_Time_Value compute_count_down_time {exec_duration_, 0};
  ACE_Countdown_Time compute_count_down (std::addressof (compute_count_down_time));

  timer.start ();
  while (compute_count_down_time > ACE_Time_Value::zero)
    {
      ACE::is_prime (prime_number,
                     2,
                     prime_number / 2);

      compute_count_down.update ();
      timer.stop ();
      timer.elapsed_time (elapsed_time);
      seconds_tracker += elapsed_time;
      if (seconds_tracker >= one_second)
        {
          seconds_tracker.set (0, 0);
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("(%t) Currently running guid=%d")
                      ACE_TEXT (", qos_.importance=%Ld\n"),
                      guid_, qos_.importance_));
        }
      timer.reset ();
      timer.start ();
    }

  dispatcher_->cancel_schedule (this->guid_);
  return 0;
}

int ACE_TMAIN (int, ACE_TCHAR **)
{
  if (!test_queue_index_failure ())
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Ready queue index failure left an inconsistent queue\n")), 1);
    }

  Kokyu::DSRT_ConfigInfo config_info;

  //  config_info.scheduler_type_ = Kokyu::SCHED_MIF;
  config_info.impl_type_ = Kokyu::DSRT_OS_BASED;

  ACE_Barrier bar {3};

  ACE_DEBUG ((LM_DEBUG, "before create_dispatcher\n" ));

  config_info.sched_strategy_ = Kokyu::DSRT_MIF;

  using Factory = Kokyu::DSRT_Dispatcher_Factory<mif_scheduler_traits>;
  {
    Factory::DSRT_Dispatcher_Auto_Ptr idle (Factory::create_DSRT_dispatcher (config_info));
    if (!idle || idle->shutdown () == -1)
      {
        ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot stop an idle MIF dispatcher\n")), 1);
      }
  }

  Factory::DSRT_Dispatcher_Auto_Ptr disp (Factory::create_DSRT_dispatcher (config_info));

  ACE_DEBUG ((LM_DEBUG, "after create_dispatcher\n" ));

  if (!disp)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot create the MIF dispatcher\n")), 1);
    }

  mif_scheduler_traits::QoSDescriptor_t const qos1 {1};
  mif_scheduler_traits::QoSDescriptor_t const qos2 {2};
  mif_scheduler_traits::QoSDescriptor_t const qos3 {3};

  MyTask mytask1 (bar, disp.get (), qos1, 15);
  MyTask mytask2 (bar, disp.get (), qos2, 6);
  MyTask mytask3 (bar, disp.get (), qos3, 4);

  long flags = THR_BOUND | THR_SCHED_FIFO;

  if (mytask1.activate (flags) == -1)
    {
      flags = THR_BOUND;
      if (mytask1.activate (flags) == -1)
        {
          ACE_ERROR ((LM_ERROR,
                      "EC (%P|%t) cannot activate task\n"));
        }
    }

  if (mytask2.activate (flags) == -1)
    {
      flags = THR_BOUND;
      if (mytask2.activate (flags) == -1)
        {
          ACE_ERROR ((LM_ERROR,
                      "EC (%P|%t) cannot activate task\n"));
        }
    }

  if (mytask3.activate (flags) == -1)
    {
      flags = THR_BOUND;
      if (mytask3.activate (flags) == -1)
        {
          ACE_ERROR ((LM_ERROR,
                      "EC (%P|%t) cannot activate task\n"));
        }
    }

  mytask1.wait ();
  mytask2.wait ();
  mytask3.wait ();

  disp->shutdown ();

  ACE_DEBUG ((LM_DEBUG, "main thread exiting\n"));

  return 0;
}
