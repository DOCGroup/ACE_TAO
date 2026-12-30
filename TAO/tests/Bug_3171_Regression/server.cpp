#include "ace/Get_Opt.h"
#include "ace/Task.h"
#include "tao/corba.h"
#include "tao/Utils/ORB_Manager.h"
#include "tao/AnyTypeCode/Any.h"
#include "tao/Messaging/Messaging.h"
#include "tao/ORBInitializer_Registry.h"
#include "tao/PI/PI.h"
#include "tao/LocalObject.h"
#include <atomic>

struct Test_Options
{
  int n_threads {1};
  bool register_orb_initializer {true};
  bool init_in_main {};
};
bool g_setTimeout = true;
int g_argc;
ACE_TCHAR ** g_argv;

int initORB (int threadID, Test_Options const &options);

int
parse_args (int argc, ACE_TCHAR *argv[], Test_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("min:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'm':
        options.init_in_main = true;
        break;

      case 'i':
        options.register_orb_initializer = false;
        break;

      case 'n':
        options.n_threads = ACE_OS::atoi (get_opts.opt_arg ());
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-m (Initialize an ORB from the main thread first) "
                           "-i (Do not register ORB initializer) "
                           "-n <numberOfThreads>"
                           "\n",
                           argv [0]),
                          -1);
      }
  return 0;
}

class Worker : public ACE_Task_Base
{
public:
  Worker (Test_Options const &options);
  Worker (Worker const &) = delete;
  Worker &operator= (Worker const &) = delete;
  Worker (Worker &&) = delete;
  Worker &operator= (Worker &&) = delete;

  int svc () override;

private:
  Test_Options const options_;
  std::atomic<int> thread_id_ {};
};

class MyORBinitializer
  : public virtual PortableInterceptor::ORBInitializer
  , public virtual CORBA::LocalObject
{
public:
  MyORBinitializer (ACE_CString orbID)
    : orbID_ (orbID)
  {
  }
  MyORBinitializer (MyORBinitializer const &) = delete;
  MyORBinitializer &operator= (MyORBinitializer const &) = delete;
  MyORBinitializer (MyORBinitializer &&) = delete;
  MyORBinitializer &operator= (MyORBinitializer &&) = delete;

  void pre_init (PortableInterceptor::ORBInitInfo_ptr) override
  {
    ACE_DEBUG ((LM_DEBUG,
                "MyORBinitializer::pre_init() called for ORB \"%C\"\n",
                orbID_.c_str ()));
  }

  void post_init (PortableInterceptor::ORBInitInfo_ptr) override
  {
    ACE_DEBUG ((LM_DEBUG,
                "MyORBinitializer::post_init() called for ORB \"%C\"\n",
                orbID_.c_str ()));
  }

private:
  ACE_CString orbID_;
};

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Test_Options options {};
  g_argc = argc;
  g_argv = argv;

  try
    {
      if (parse_args (argc, argv, options) != 0)
      {
        return 1;
      }

    if (options.init_in_main)
    {
      initORB (0, options);
    }
//  Run in both main and background thread
//    else
    {
      Worker worker (options);
      if (worker.activate (THR_NEW_LWP | THR_JOINABLE,
                           options.n_threads) != 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "Cannot activate ORB thread(s)\n"),
                            1);
        }

      worker.thr_mgr ()->wait ();
    }
    ACE_DEBUG ((LM_DEBUG, "Event loop finished\n"));
  }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }

  return 0;
}

Worker::Worker (Test_Options const &options)
  : options_ (options)
{
}

int
Worker::svc ()
{
  initORB (++this->thread_id_, this->options_);

  return 0;
}

int
initORB (int threadID, Test_Options const &options)
{
  try
  {
    char ORBid[10];
    ACE_OS::sprintf (ORBid, "ORB_%d", threadID);

    ACE_DEBUG ((LM_DEBUG, "Initializing ORB \"%C\"\n", ORBid));

    if (options.register_orb_initializer)
    {
      ACE_DEBUG ((LM_DEBUG, "Creating ORB initializer\n"));
      PortableInterceptor::ORBInitializer_var rCOI (
        new MyORBinitializer (ORBid));
      PortableInterceptor::register_orb_initializer (rCOI.in ());
    }

    ACE_DEBUG ((LM_DEBUG, "Creating TAO_ORB_Manager\n"));
    TAO_ORB_Manager *pORBmgr = new TAO_ORB_Manager;

    if (-1 == pORBmgr->init (g_argc, g_argv, ORBid))
    {
      ACE_DEBUG ((LM_DEBUG, "Failed to initialize ORB \"%C\"\n", ORBid));
      throw CORBA::INTERNAL ();
    }

    ACE_DEBUG ((LM_DEBUG, "ORB \"%C\" initialized\n", ORBid));

    if (g_setTimeout)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "Setting connection timeout policy for ORB \"%C\"\n",
                  ORBid));

      CORBA::PolicyList policyList;

      CORBA::ORB_var orb = pORBmgr->orb ();

      TimeBase::TimeT const connectionTimeout = 100 * 10000;
      CORBA::Any any;
      any <<= connectionTimeout;

      CORBA::ULong const l (policyList.length ());
      policyList.length (l + 1);

      policyList[l] = orb->create_policy (TAO::CONNECTION_TIMEOUT_POLICY_TYPE, any);

      ACE_DEBUG ((LM_DEBUG, "Connection timeout policy set for ORB \"%C\"\n",
                  ORBid));
    }

    pORBmgr->fini ();

    delete pORBmgr;
  }
  catch (CORBA::Exception const &ex)
    {
      ACE_ERROR ((LM_ERROR, "Caught exception: %C\n", ex._info ().c_str ()));
      return 1;
    }

  return 0;
}

