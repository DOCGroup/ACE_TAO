#include "testC.h"
#include "ace/Get_Opt.h"
#include "ace/Task.h"
#include "ace/Guard_T.h"
#include "ace/Synch_Traits.h"
#include "ace/Thread_Mutex.h"
#include "ace/streams.h"
#include "tao/Invocation_Utils.h"
#include "tao/orbconf.h"
#include "ace/OS_NS_unistd.h"

struct Client_Options
{
  ACE_TCHAR const *ior {ACE_TEXT ("file://test.ior")};
  int shutdown {};
  int expected_exception_kind {TAO::FOE_NON};
  int num_requests {1};
  int expected_exceptions {1};
};
int nthreads = 1;
static const ACE_TCHAR corbaloc_prefix[] = ACE_TEXT("corbaloc:");

int
parse_args (int argc, ACE_TCHAR *argv[], Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("xk:e:i:n:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'x':
        options.shutdown = 1;
        break;

      case 'k':
        options.ior = get_opts.opt_arg ();
        break;

      case 'e':
        options.expected_exception_kind = ACE_OS::atoi (get_opts.opt_arg ());
        break;

      case 'i':
        options.num_requests = ACE_OS::atoi (get_opts.opt_arg ());
        break;

      case 'n':
        options.expected_exceptions = ACE_OS::atoi (get_opts.opt_arg ());
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k <ior> -x "
                           "-e <expected exception kind> "
                           "-i <num_requests> "
                           "-n <expected number of exceptions> "
                           "\n",
                           argv [0]),
                          -1);
      }

  if (ACE_OS::strncmp (options.ior,
                       corbaloc_prefix,
                       ACE_OS::strlen (corbaloc_prefix)) != 0)
  {
    return 1;
  }

  // Indicates successful parsing of the command line
  return 0;
}

class Worker : public ACE_Task_Base
{
public:
  Worker (CORBA::ORB_ptr orb, Client_Options const &options);

  // = The Task_Base methods
  int svc () override;

  /// Return the kind of exception caught by the worker.
  int received_ex_kind () const;

  /// Return the number of exceptions received.
  int num_received_ex () const;

  bool matches_expected (int kind, int count) const;

  /// Mark the test as done.
  void done ();

private:
  void record_exception (int kind);

  /// The ORB reference.
  CORBA::ORB_var orb_ {};
  // The exceptions caught.
  int received_ex_kind_ {TAO::FOE_NON};
  // The number of received exceptions.
  int num_received_ex_ {};
  // Flag for test completion. The result is
  // collected before done.
  bool done_ {};
  mutable TAO_SYNCH_MUTEX lock_;
  Client_Options const options_;
};

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv, options) != 0)
      {
        return 1;
      }

      Worker worker (orb.in (), options);

      if (worker.activate (THR_NEW_LWP | THR_JOINABLE,
                           nthreads) != 0)
        ACE_ERROR_RETURN ((LM_ERROR,
                           "(%P|%t) Cannot activate worker threads\n"),
                          1);

      constexpr int timeout = 30;
      int now {};
      while (now < timeout
             && (options.expected_exception_kind == TAO::FOE_NON
                 || !worker.matches_expected (options.expected_exception_kind, options.expected_exceptions)))
      {
        std::cout << ".";
        now += 1;
        ACE_Time_Value tv (1, 0);
        orb->run (tv);
      }
      std::cout << std::endl;

      worker.done ();

      if (options.shutdown)
        {
          CORBA::Object_var const object = orb->string_to_object (options.ior);

          Simple_Server_var const server = Simple_Server::_narrow (object.in ());

          server->shutdown ();
        }

      ACE_OS::sleep (1);

      orb->destroy ();

      worker.thr_mgr ()->wait ();

      if (worker.received_ex_kind () != options.expected_exception_kind
        || worker.num_received_ex () != options.expected_exceptions)
      {
        ACE_ERROR_RETURN ((LM_ERROR,
          ("(%P|%t)client: test failed - expected is different from received. "
          "expected %d/%d received %d/%d.\n"),
          options.expected_exception_kind, options.expected_exceptions,
          worker.received_ex_kind (), worker.num_received_ex()),
                          1);
      }

      ACE_DEBUG ((LM_DEBUG, "(%P|%t)client: test passed.\n"));
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught in main:");
      return 1;
    }

  return 0;
}

Worker::Worker (CORBA::ORB_ptr orb, Client_Options const &options)
  : orb_ (CORBA::ORB::_duplicate (orb)),
    options_ (options)
{
}

int
Worker::svc ()
{
  try
    {
      CORBA::Object_var const object = this->orb_->string_to_object (this->options_.ior);

      Simple_Server_var const server = Simple_Server::_narrow (object.in ());

      if (CORBA::is_nil (server.in ()))
        {
          ACE_ERROR ((LM_ERROR,
                      "Object reference <%s> is nil.\n",
                      this->options_.ior));
          return 0;
        }

      for (int i = 0; i < this->options_.num_requests; ++i)
      {
        try {
          CORBA::Boolean r =
            server->test_is_a ("IDL:Foo:1.0");

          if (r != 0)
            ACE_DEBUG ((LM_DEBUG,
                        "(%P|%t) unexpected result = %d\n",
                        r));
        }
        catch (CORBA::OBJECT_NOT_EXIST const &)
          {
            //ACE_DEBUG ((LM_DEBUG, "(%P|%t)received OBJECT_NOT_EXIST \n"));
            this->record_exception (TAO::FOE_OBJECT_NOT_EXIST);
          }
          catch (CORBA::COMM_FAILURE const &)
          {
            //ACE_DEBUG ((LM_DEBUG, "(%P|%t)received COMM_FAILURE \n"));
            this->record_exception (TAO::FOE_COMM_FAILURE);
          }
          catch (CORBA::TRANSIENT const &)
          {
            //ACE_DEBUG ((LM_DEBUG, "(%P|%t)received TRANSIENT \n"));
            this->record_exception (TAO::FOE_TRANSIENT);
          }
          catch (CORBA::INV_OBJREF const &)
          {
            //ACE_DEBUG ((LM_DEBUG, "(%P|%t)received INV_OBJREF \n"));
            this->record_exception (TAO::FOE_INV_OBJREF);
          }
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception (
        "Unexpected exception caught");
    }

  return 0;
}

int
Worker::received_ex_kind () const
{
  ACE_GUARD_RETURN_CONST (TAO_SYNCH_MUTEX, guard, this->lock_, -1);
  return this->received_ex_kind_;
}

int
Worker::num_received_ex () const
{
  ACE_GUARD_RETURN_CONST (TAO_SYNCH_MUTEX, guard, this->lock_, -1);
  return this->num_received_ex_;
}

bool
Worker::matches_expected (int kind, int count) const
{
  ACE_GUARD_RETURN_CONST (TAO_SYNCH_MUTEX, guard, this->lock_, false);
  return this->received_ex_kind_ == kind && this->num_received_ex_ == count;
}

void
Worker::record_exception (int kind)
{
  ACE_GUARD_CONST (TAO_SYNCH_MUTEX, guard, this->lock_);
  if (!this->done_)
    {
      ++this->num_received_ex_;
      this->received_ex_kind_ |= kind;
    }
}

void
Worker::done ()
{
  ACE_GUARD_CONST (TAO_SYNCH_MUTEX, guard, this->lock_);
  this->done_ = true;
}

