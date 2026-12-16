#include "Kokyu.h"
#include "ace/Task.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_strings.h"
#include <memory>

int parse_args (int argc, ACE_TCHAR *argv[], int &sched_policy);

class MyCommand : public Kokyu::Dispatch_Command
{
public:
  explicit MyCommand (int i)
    : Kokyu::Dispatch_Command (true), id_ (i)
  {
  }
  MyCommand (MyCommand const &) = delete;
  MyCommand (MyCommand &&) = delete;
  MyCommand &operator= (MyCommand const &) = delete;
  MyCommand &operator= (MyCommand &&) = delete;

  int execute () override;
  int executions () const { return this->executions_; }

private:
  int const id_;
  int executions_ {};
};

int MyCommand::execute ()
{
  ++this->executions_;
  ACE_hthread_t thr_handle {};
  ACE_Thread::self (thr_handle);
  int prio {};

  if (ACE_Thread::getprio (thr_handle, prio) == -1)
    {
      if (errno == ENOTSUP)
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("(%t) | command %d executed (priority unavailable)\n"), id_));
          return 0;
        }
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("%p\n"),
                         ACE_TEXT ("getprio failed")),
                        -1);
    }

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("(%t|prio=%d) | command %d executed\n"),
              prio, id_));
  return 0;
}

namespace
{
  class Shutdown_Test_Allocator : public ACE_New_Allocator
  {
  public:
    void *malloc (size_t bytes) override
    {
      if (this->exhausted_)
        {
          return nullptr;
        }
      return ACE_New_Allocator::malloc (bytes);
    }

    bool exhausted_ {};
  };

  class Pending_Command : public Kokyu::Dispatch_Command
  {
  public:
    explicit Pending_Command (bool &destroyed) : destroyed_ (destroyed) {}
    ~Pending_Command () override { this->destroyed_ = true; }
    int execute () override { return 0; }

  private:
    bool &destroyed_;
  };

  bool test_shutdown_allocation_failure (bool start_worker)
  {
    bool destroyed {};
    Shutdown_Test_Allocator allocator;
    Kokyu::Dispatcher_Attributes attrs;
    attrs.sched_policy (ACE_SCHED_OTHER);
    attrs.config_info_set_.size (1);
    attrs.config_info_set_[0].allocator_ = &allocator;
    std::unique_ptr<Kokyu::Dispatcher> dispatcher (Kokyu::Dispatcher_Factory::create_dispatcher (attrs));
    if (!dispatcher)
      {
        return false;
      }

    if (start_worker && dispatcher->activate () == -1)
      {
        return false;
      }

    if (!start_worker)
      {
        std::unique_ptr<Pending_Command> pending = std::make_unique<Pending_Command> (destroyed);
        if (dispatcher->dispatch (pending.get (), Kokyu::QoSDescriptor {}) == -1)
          {
            return false;
          }
        pending.release ();
      }

    allocator.exhausted_ = true;
    return dispatcher->shutdown () == -1 && (start_worker || destroyed);
  }
}

int ACE_TMAIN (int argc, ACE_TCHAR **argv)
{
  Kokyu::ConfigInfoSet config_info (3);

  int sched_policy {ACE_SCHED_FIFO};

  Kokyu::Dispatcher_Attributes attrs;

  if (parse_args (argc, argv, sched_policy) == -1)
    {
      return 1;
    }

  if (!test_shutdown_allocation_failure (false) || !test_shutdown_allocation_failure (true))
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Shutdown did not report queue allocation failure\n")), 1);
    }

  attrs.sched_policy (sched_policy);

  int const hi_prio = ACE_Sched_Params::priority_max (sched_policy);
  int const me_prio = ACE_Sched_Params::previous_priority (sched_policy,
                                                           hi_prio);
  int const lo_prio = ACE_Sched_Params::previous_priority (sched_policy,
                                                           me_prio);

  config_info[0].preemption_priority_ = 1;
  config_info[0].thread_priority_ = hi_prio;
  config_info[0].dispatching_type_ = Kokyu::FIFO_DISPATCHING;

  config_info[1].preemption_priority_ = 2;
  config_info[1].thread_priority_ = me_prio;
  config_info[1].dispatching_type_ = Kokyu::FIFO_DISPATCHING;

  config_info[2].preemption_priority_ = 3;
  config_info[2].thread_priority_ = lo_prio;
  config_info[2].dispatching_type_ = Kokyu::FIFO_DISPATCHING;

  attrs.config_info_set_ = config_info;

  ACE_DEBUG ((LM_DEBUG, "before create_dispatcher\n"));
  std::unique_ptr<Kokyu::Dispatcher> disp (
    Kokyu::Dispatcher_Factory::create_dispatcher (attrs));
  if (!disp)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Unable to create dispatcher\n"), 1);
    }

  MyCommand cmd1 {1}, cmd2 {2}, cmd3 {3};

  Kokyu::QoSDescriptor qos1 {}, qos2 {}, qos3 {};

  qos1.preemption_priority_ = 2;
  ACE_DEBUG ((LM_DEBUG, "Priority of command1 is %Ld\n",
              qos1.preemption_priority_));

  qos2.preemption_priority_ = 3;
  ACE_DEBUG ((LM_DEBUG, "Priority of command2 is %Ld\n",
              qos2.preemption_priority_));

  qos3.preemption_priority_ = 1;
  ACE_DEBUG ((LM_DEBUG, "Priority of command3 is %Ld\n",
              qos3.preemption_priority_));

  if (disp->dispatch (&cmd1, qos1) == -1 ||
      disp->dispatch (&cmd2, qos2) == -1 ||
      disp->dispatch (&cmd3, qos3) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Error in dispatching command object\n"), -1);
    }

  if (disp->activate () == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("Error activating dispatcher. ")
                         ACE_TEXT ("You might not have superuser privileges ")
                         ACE_TEXT ("to run FIFO class. Try \"-p other\"\n")), -1);
    }

  if (disp->shutdown () == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Error shutting down dispatcher\n"), -1);
    }

  if (cmd1.executions () != 1 || cmd2.executions () != 1 || cmd3.executions () != 1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Expected each queued command to execute once\n")), 1);
    }

  ACE_DEBUG ((LM_DEBUG, "after shutdown\n"));
  return 0;
}

int parse_args (int argc, ACE_TCHAR *argv[], int &sched_policy)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("p:"));

  for (int c = get_opts (); c != -1; c = get_opts ())
    {
      switch (c)
        {
        case 'p':
          if (ACE_OS::strcasecmp (get_opts.opt_arg (), ACE_TEXT ("fifo")) == 0)
            {
              sched_policy = ACE_SCHED_FIFO;
            }
          else if (ACE_OS::strcasecmp (get_opts.opt_arg (), ACE_TEXT ("rr")) == 0)
            {
              sched_policy = ACE_SCHED_RR;
            }
          else if (ACE_OS::strcasecmp (get_opts.opt_arg (), ACE_TEXT ("other")) == 0)
            {
              sched_policy = ACE_SCHED_OTHER;
            }
          else
            {
              ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Unknown scheduling policy: %s\n"), get_opts.opt_arg ()), -1);
            }
          break;

        case '?':
        default:
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("usage: %s -p <fifo|rr|other>\n"), argv[0]),
                            -1);
        }
    }
  return 0;
}
