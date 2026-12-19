#include "testC.h"
#include "ace/Get_Opt.h"
#include "ace/Task.h"

struct Client_Options
{
  ACE_TCHAR const *ior {ACE_TEXT ("file://test.ior")};
  int iterations {10};
  int shutdown {};
};
int nthreads = 1;

int
parse_args (int argc, ACE_TCHAR *argv[], Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("xk:i:"));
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

      case 'i':
        options.iterations = ACE_OS::atoi (get_opts.opt_arg ());
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k <ior> "
                           "-i <niterations> "
                           "\n",
                           argv [0]),
                          -1);
      }
  // Indicates successful parsing of the command line
  return 0;
}

class Worker : public ACE_Task_Base
{
public:
  Worker (CORBA::ORB_ptr orb, Client_Options const &options);
  Worker (Worker const &) = delete;
  Worker (Worker &&) = delete;
  Worker &operator= (Worker const &) = delete;
  Worker &operator= (Worker &&) = delete;

  virtual void run_test ();
  // The actual implementation of the test

  // = The Task_Base methods
  int svc () override;

private:
  CORBA::ORB_var orb_;
  // The ORB reference
  Client_Options const options_;
};

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  try
    {
      CORBA::ORB_var orb =
        CORBA::ORB_init (argc, argv);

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

      ACE_Time_Value tv (5, 0);

      orb->run (tv);

      // Now run a test in the main thread, just to confuse matters a
      // little more.
      worker.run_test ();

      worker.thr_mgr ()->wait ();

      if (options.shutdown)
        {
          CORBA::Object_var object =
            orb->string_to_object (options.ior);

          Simple_Server_var const server = Simple_Server::_narrow (object.in ());

          server->shutdown ();
        }

      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught in main:");
      return 1;
    }

  return 0;
}

Worker::Worker (CORBA::ORB_ptr orb, Client_Options const &options)
  :  orb_ (CORBA::ORB::_duplicate (orb)),
    options_ (options)
{
}

int
Worker::svc ()
{
  try
    {
      this->run_test ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught in thread (%t)\n");
    }

  return 0;
}

void
Worker::run_test ()
{
  for (int j = 0; j != this->options_.iterations; ++j)
    {
      CORBA::Object_var object =
        this->orb_->string_to_object (this->options_.ior);

      CORBA::Boolean is_simple_server =
        object->_is_a ("IDL:Simple_Server:1.0");
      if (!is_simple_server)
        {
          ACE_DEBUG ((LM_DEBUG,
                      "(%P|%t) unexpected result from _is_a()\n"));
        }
    }

  CORBA::Object_var object =
    this->orb_->string_to_object (this->options_.ior);

  Simple_Server_var const server = Simple_Server::_narrow (object.in ());

  if (CORBA::is_nil (server.in ()))
    {
      ACE_ERROR ((LM_ERROR,
                  "Object reference <%s> is nil.\n",
                  this->options_.ior));
      return;
    }

  for (int i = 0; i != this->options_.iterations; ++i)
    {
      CORBA::Boolean r =
        server->test_is_a ("IDL:Foo:1.0");

      if (r != 0)
        {
          ACE_DEBUG ((LM_DEBUG,
                      "(%P|%t) unexpected result = %d\n",
                      r));
        }
    }
}
