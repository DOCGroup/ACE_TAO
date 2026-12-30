// -*- C++ -*-
#include "Forward_Interceptor.h"
#include "TestC.h"
#include "tao/DynamicInterface/Request.h"
#include "tao/DynamicInterface/DII_CORBA_methods.h"
#include "tao/ORBInitializer_Registry.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_string.h"

const ACE_TCHAR *first_ior = ACE_TEXT ("file://first.ior");
const ACE_TCHAR *second_ior = ACE_TEXT ("file://second.ior");
bool shutdown_server = true;

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("f:s:n"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'f':
        first_ior = get_opts.opt_arg ();
        break;

      case 's':
        second_ior = get_opts.opt_arg ();
        break;

      case 'n':
        shutdown_server = false;
        break;

      case '?':
      default:
        ACE_ERROR ((LM_ERROR,
                    "usage:  %s -f <first ior> -s <second ior> [-n]\n",
                    argv [0]));
        return -1;
      }

  return 0;
}

/// Wait until only @a req itself still refers to the request, the
/// reply of the abandoned first attempt may still be dispatched.
bool
request_released (CORBA::ORB_ptr orb, CORBA::Request_ptr req)
{
  for (int i = 0; i < 50; ++i)
    {
      CORBA::ULong const refcount = req->_incr_refcount ();
      req->_decr_refcount ();
      if (refcount == 2)
        {
          return true;
        }

      ACE_Time_Value tv (0, 20000);
      orb->perform_work (tv);
    }

  return false;
}

/// A completion of an earlier attempt, f.i. an old reply still being
/// dispatched while the request is retried, mustn't change the outcome
/// of the current attempt.
int
test_outdated_attempt (CORBA::Object_ptr obj)
{
  CORBA::Request_var req = obj->_request ("name");

  CORBA::ULong const old_attempt = req->start_deferred_attempt ();
  CORBA::ULong const new_attempt = req->start_deferred_attempt ();

  req->handle_exception (CORBA::COMM_FAILURE (0, CORBA::COMPLETED_MAYBE),
                         old_attempt);
  if (req->response_received ())
    {
      ACE_ERROR ((LM_ERROR,
                  "(%P|%t) - ERROR: outdated attempt completed the request\n"));
      return 1;
    }

  req->handle_exception (CORBA::TIMEOUT (0, CORBA::COMPLETED_MAYBE),
                         new_attempt);
  try
    {
      req->get_response ();
    }
  catch (CORBA::TIMEOUT const &)
    {
      ACE_DEBUG ((LM_INFO,
                  "(%P|%t) - Outdated attempt ignored as expected\n"));
      return 0;
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Unexpected exception:");
    }

  ACE_ERROR ((LM_ERROR,
              "(%P|%t) - ERROR: expected the TIMEOUT of the current "
              "attempt\n"));
  return 1;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  int test_result {};
  try
    {
      PortableInterceptor::ORBInitializer_ptr initializer =
        PortableInterceptor::ORBInitializer::_nil ();
      ACE_NEW_RETURN (initializer,
                      Forward_ORBInitializer,
                      1);
      PortableInterceptor::ORBInitializer_var const owner = initializer;
      PortableInterceptor::register_orb_initializer (owner.in ());

      CORBA::ORB_var orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv) != 0)
        return 1;

      CORBA::Object_var first = orb->string_to_object (first_ior);
      CORBA::Object_var second = orb->string_to_object (second_ior);

      Forward_Interceptor::forward_to (second.in ());

      ACE_DEBUG ((LM_INFO,
                  "(%P|%t) - #### Deferred DII request forwarded after "
                  "it has been sent\n"));

      // The interceptor forwards the request after it was sent to the
      // first object, so the invocation retries it on the second
      // object while the first attempt still waits for its reply. Only
      // the reply of the retried request may complete it.
      CORBA::Request_var req = first->_request ("name");
      req->set_return_type (CORBA::_tc_string);
      req->send_deferred ();
      req->get_response ();

      char const *name = nullptr;
      req->return_value () >>= name;

      if (!Forward_Interceptor::forwarded ())
        {
          ACE_ERROR ((LM_ERROR,
                      "(%P|%t) - ERROR: request hasn't been forwarded\n"));
          test_result = 1;
        }
      else if (name == nullptr || ACE_OS::strcmp (name, "second") != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      "(%P|%t) - ERROR: expected the reply of <second>, "
                      "got <%C>\n",
                      name == nullptr ? "(null)" : name));
          test_result = 1;
        }
      else
        {
          ACE_DEBUG ((LM_INFO,
                      "(%P|%t) - Received the reply of the retried request\n"));
        }

      // The dispatcher of the abandoned first attempt has to release
      // the request once its reply arrives.
      if (!request_released (orb.in (), req.in ()))
        {
          ACE_ERROR ((LM_ERROR,
                      "(%P|%t) - ERROR: abandoned attempt still refers to "
                      "the request\n"));
          test_result = 1;
        }
      else
        {
          ACE_DEBUG ((LM_INFO,
                      "(%P|%t) - Abandoned attempt released the request\n"));
        }

      test_result += test_outdated_attempt (first.in ());

      if (shutdown_server)
        {
          Test::Target_var target = Test::Target::_narrow (first.in ());
          target->shutdown ();
        }

      orb->destroy ();
    }
  catch (const CORBA::Exception& ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }

  return test_result;
}
