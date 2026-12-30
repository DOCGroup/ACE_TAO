#include "ace/Get_Opt.h"
#include "testC.h"
#include "tao/RTCORBA/RTCORBA.h"
#include "tao/ORB_Core.h"
#include "ace/Task.h"
#include "ace/OS_NS_unistd.h"
 #include "../check_supported_priorities.cpp"
#include <memory>

struct Client_Options
{
  ACE_TCHAR const *ior {ACE_TEXT ("file://ior_1")};
  int iterations {6};
  bool shutdown_server {};
};
bool decreased = false;

int
parse_args (int argc, ACE_TCHAR *argv[], Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("xk:i:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'x':
        options.shutdown_server = true;
        break;

      case 'k':
        options.ior = get_opts.opt_arg ();
        break;

      case 'i':
        options.iterations = ACE_OS::atoi (get_opts.opt_arg ());
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k <ior> "
                           "-i <iterations> "
                           "-x [shutdown server] "
                           "\n",
                           argv [0]),
                          -1);
      }

  return 0;
}

class Task : public ACE_Task_Base
{
public:
  Task (ACE_Thread_Manager &thread_manager, CORBA::ORB_ptr orb, Client_Options const &options);
  Task (Task const &) = delete;
  Task (Task &&) = delete;
  Task &operator= (Task const &) = delete;
  Task &operator= (Task &&) = delete;

  int svc () override;

  CORBA::ORB_var orb_;
private:
  Client_Options const options_;
};

Task::Task (ACE_Thread_Manager &thread_manager,
            CORBA::ORB_ptr orb,
            Client_Options const &options)
  : ACE_Task_Base (std::addressof (thread_manager)),
    orb_ (CORBA::ORB::_duplicate (orb)), options_ (options)
{
}

int
Task::svc ()
{
  try
    {
      CORBA::Object_var object = this->orb_->string_to_object (this->options_.ior);
      test_var const test = test::_narrow (object.in ());
      pid_t const pid = ACE_OS::getpid ();

      object = this->orb_->resolve_initial_references ("RTCurrent");
      RTCORBA::Current_var const current = RTCORBA::Current::_narrow (object.in ());

      // We need to set the client thread CORBA priority
      current->the_priority (get_implicit_thread_CORBA_priority (this->orb_.in ()));

      CORBA::Long tc = 0;

      for (int i {}; i != this->options_.iterations; ++i)
        {
          CORBA::Long mtc = 0;
          CORBA::Long r =
            test->method (pid,
                          i,
                          mtc);

          // Each 2 iterations sleep 5 seconds
          if (i % 2 == 0)
          {
            ACE_OS::sleep (5);
          }

          ACE_ASSERT (r == i);
          // Assert disappears on with optimizations on.
          ACE_UNUSED_ARG (r);

          if (mtc > tc)
            {
              // Number of threads increased, so store this.
              ACE_DEBUG ((LM_DEBUG, "Thread count increased to %d\n", mtc));
              tc = mtc;
            }
          else if (mtc < tc)
            {
              // Number of threads decreased!
              ACE_DEBUG ((LM_DEBUG, "Thread count decreased to %d\n", mtc));
              decreased = true;
              tc = mtc;
            }
        }

      ACE_OS::sleep (20);

      CORBA::Long end = 0;
      CORBA::Long re =
        test->method (pid,
                      0,
                      end);

      ACE_ASSERT (re == 0);
      // Assert disappears on with optimizations on.
      ACE_UNUSED_ARG (re);

      if (end != 0)
        {
          ACE_ERROR ((LM_ERROR, "Dynamic thread count should be 0, not %d\n", end));
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return -1;
    }

  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      int result =
        parse_args (argc, argv, options);
      if (result != 0)
      {
        return result;
      }

      if (options.shutdown_server)
        {
          CORBA::Object_var const object = orb->string_to_object (options.ior);
          test_var const test = test::_narrow (object.in ());
          test->shutdown ();
        }
      else
      {
        // Thread Manager for managing task.
        ACE_Thread_Manager thread_manager;

        // Create task.
        Task task (thread_manager, orb.in (), options);

        // Task activation flags.
        long const flags = THR_NEW_LWP | THR_JOINABLE | orb->orb_core ()->orb_params ()->thread_creation_flags ();

        // Activate task.
        result =
          task.activate (flags);
        if (result == -1)
          {
            if (errno == EPERM)
              {
                ACE_ERROR_RETURN ((LM_ERROR,
                                     "Cannot create thread with scheduling policy %C\n"
                                     "because the user does not have the appropriate privileges, "
                                     "terminating program....\n"
                                     "Check svc.conf options and/or run as root\n",
                                     sched_policy_name (orb->orb_core ()->orb_params ()->ace_sched_policy ())),
                                    2);
              }
            else
              // Unexpected error.
              ACE_ASSERT (0);
          }

        // Wait for task to exit.
        result =
          thread_manager.wait ();
        ACE_ASSERT (result != -1);

        if (decreased == false)
          {
            ACE_ERROR_RETURN ((LM_ERROR, "ERROR: Number of threads didn't decrease\n"), -1);
          }
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught");
      return -1;
    }

  return 0;
}
