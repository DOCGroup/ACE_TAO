// -*- C++ -*-
#include "tao/DynamicInterface/Request.h"
#include "tao/DynamicInterface/DII_CORBA_methods.h"
#include "tao/DynamicInterface/ExceptionList.h"
#include "tao/DynamicInterface/Unknown_User_Exception.h"
#include "tao/Messaging/Messaging.h"
#include "tao/AnyTypeCode/Any.h"
#include "TestC.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_string.h"

const ACE_TCHAR *ior = ACE_TEXT("file://test.ior");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("k:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'k':
        ior = get_opts.opt_arg ();
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k <ior> "
                           "\n",
                           argv [0]),
                          -1);
      }
  // Indicates successful parsing of the command line
  return 0;
}

/// Deferred request raising a user exception that is listed in the
/// exception list of the request, get_response() has to raise
/// CORBA::UnknownUserException holding that exception.
int
test_listed_user_exception (CORBA::Object_ptr obj)
{
  ACE_DEBUG ((LM_INFO,
              "(%P|%t) - #### Deferred twoway DII raising a listed user exception\n"));

  CORBA::Request_var req = obj->_request ("raise_failure");
  req->exceptions ()->add (Test::_tc_Failure);

  try
    {
      req->send_deferred ();
      req->get_response ();
    }
  catch (CORBA::UnknownUserException &ex)
    {
      CORBA::TypeCode_var const tc = ex.exception ().type ();
      if (ACE_OS::strcmp (tc->id (), Test::_tc_Failure->id ()) == 0)
        {
          ACE_DEBUG ((LM_INFO,
                      "(%P|%t) - Received UnknownUserException as expected\n"));
          return 0;
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Unexpected exception from raise_failure:");
    }

  ACE_ERROR ((LM_ERROR,
              "(%P|%t) - Expected UnknownUserException from deferred request\n"));
  return 1;
}

/// Deferred request raising a user exception that isn't listed in the
/// exception list of the request, get_response() has to raise
/// CORBA::UNKNOWN.
int
test_unlisted_user_exception (CORBA::Object_ptr obj)
{
  ACE_DEBUG ((LM_INFO,
              "(%P|%t) - #### Deferred twoway DII raising an unlisted user exception\n"));

  CORBA::Request_var req = obj->_request ("raise_failure");

  try
    {
      req->send_deferred ();
      req->get_response ();
    }
  catch (CORBA::UNKNOWN const &ex)
    {
      if (ex.completed () == CORBA::COMPLETED_YES)
        {
          ACE_DEBUG ((LM_INFO,
                      "(%P|%t) - Received UNKNOWN as expected\n"));
          return 0;
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Unexpected exception from raise_failure:");
    }

  ACE_ERROR ((LM_ERROR,
              "(%P|%t) - Expected UNKNOWN from deferred request\n"));
  return 1;
}

/// Deferred request with a relative roundtrip timeout that expires
/// before the server replies, get_response() has to raise
/// CORBA::TIMEOUT.
int
test_timeout (CORBA::ORB_ptr orb, CORBA::Object_ptr obj)
{
  ACE_DEBUG ((LM_INFO,
              "(%P|%t) - #### Deferred twoway DII with an expiring timeout\n"));

  // 100 milliseconds in TimeT units of 100 nanoseconds.
  TimeBase::TimeT const timeout = 100 * 10000;
  CORBA::Any any;
  any <<= timeout;

  CORBA::PolicyList policies (1);
  policies.length (1);
  policies[0] = orb->create_policy (Messaging::RELATIVE_RT_TIMEOUT_POLICY_TYPE,
                                    any);

  CORBA::Object_var timeout_obj =
    obj->_set_policy_overrides (policies, CORBA::SET_OVERRIDE);

  policies[0]->destroy ();

  CORBA::Request_var req = timeout_obj->_request ("delay");
  req->add_in_arg () <<= static_cast<CORBA::ULong> (500);

  try
    {
      req->send_deferred ();
      req->get_response ();
    }
  catch (CORBA::TIMEOUT const &ex)
    {
      if (req->response_received () &&
          ex.completed () == CORBA::COMPLETED_MAYBE)
        {
          ACE_DEBUG ((LM_INFO,
                      "(%P|%t) - Received TIMEOUT as expected\n"));
          return 0;
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Unexpected exception from delay:");
    }

  ACE_ERROR ((LM_ERROR,
              "(%P|%t) - Expected TIMEOUT from deferred request\n"));
  return 1;
}

/// Deferred requests to an unreachable endpoint fail while sending,
/// the reply dispatcher created for them must not keep the request
/// alive.
int
test_unreachable (CORBA::ORB_ptr orb)
{
  ACE_DEBUG ((LM_INFO,
              "(%P|%t) - #### Deferred twoway DII to an unreachable endpoint\n"));

  CORBA::Object_var obj =
    orb->string_to_object ("corbaloc:iiop:127.0.0.1:1/Unreachable");

  int errors {};
  for (int i = 0; i < 10; ++i)
    {
      CORBA::Request_var req = obj->_request ("delay");
      req->add_in_arg () <<= static_cast<CORBA::ULong> (0);

      try
        {
          req->send_deferred ();
          req->get_response ();
          ACE_ERROR ((LM_ERROR,
                      "(%P|%t) - Request to unreachable endpoint succeeded\n"));
          ++errors;
        }
      catch (CORBA::SystemException const &)
        {
        }

      // Only req itself may still refer to the request.
      CORBA::ULong const refcount = req->_incr_refcount ();
      req->_decr_refcount ();
      if (refcount != 2)
        {
          ACE_ERROR ((LM_ERROR,
                      "(%P|%t) - Failed request is still referenced %u times\n",
                      refcount - 2));
          ++errors;
        }
    }

  if (errors == 0)
    {
      ACE_DEBUG ((LM_INFO,
                  "(%P|%t) - Failed requests released as expected\n"));
      return 0;
    }

  return 1;
}

int
ACE_TMAIN(int argc, ACE_TCHAR *argv[])
{
  int test_result {};
  try
    {
      CORBA::ORB_var orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv) != 0)
        return 1;

      CORBA::Object_var obj = orb->string_to_object (ior);

      test_result += test_listed_user_exception (obj.in ());
      test_result += test_unlisted_user_exception (obj.in ());
      test_result += test_timeout (orb.in (), obj.in ());
      test_result += test_unreachable (orb.in ());

      ACE_DEBUG ((LM_INFO, "(%P|%t) - #### Oneway DII to shutdown the server\n"));

      CORBA::Request_var req = obj->_request ("shutdown");
      req->send_oneway ();

      orb->destroy ();
    }
  catch (const CORBA::Exception& ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }

  return test_result;
}
