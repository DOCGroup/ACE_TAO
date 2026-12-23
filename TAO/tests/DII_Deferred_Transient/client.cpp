#include "tao/DynamicInterface/Request.h"
#include "tao/DynamicInterface/DII_CORBA_methods.h"
#include "TestC.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_unistd.h"

struct Client_Options
{
  ACE_TCHAR const *ior {ACE_TEXT ("file://test.ior")};
};

int
parse_args (int argc, ACE_TCHAR *argv[], Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("k:"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'k':
        options.ior = get_opts.opt_arg ();
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k <ior> "
                           "\n",
                           argv[0]),
                          -1);
      }
  // Indicates successful parsing of the command line
  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  int test_result {};
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv, options) != 0)
      {
        return 1;
      }

      CORBA::Object_var const obj = orb->string_to_object(options.ior);

      char const *the_string {};

      ACE_DEBUG ((LM_INFO, "(%P|%t) - #### Deferred twoway DII (using get_response())\n"));

      CORBA::Request_var req = obj->_request ("get_string");
      req->set_return_type (CORBA::_tc_string);

      req->send_deferred ();
      ACE_DEBUG ((LM_INFO, "(%P|%t) - Get response...\n"));
      req->get_response ();
      req->return_value () >>= the_string;

      ACE_DEBUG ((LM_DEBUG, "(%P|%t) - string returned <%C>\n",
                  the_string));

      ACE_DEBUG ((LM_INFO, "(%P|%t) - #### Oneway DII to initiate crash\n"));

      req = obj->_request ("crash");

      req->send_oneway ();

      ACE_OS::sleep(1); // give it some time

      ACE_DEBUG ((LM_INFO,
                  "(%P|%t) - #### Deferred twoway DII after server termination\n"));

      // Depending on the platform and timing the failure is either
      // detected while sending the request or reported through the
      // deferred reply dispatcher. When the send succeeded,
      // get_response() has to raise the COMM_FAILURE instead of
      // waiting forever.
      bool sent {};
      bool expected_failure {};
      try
        {
          req = obj->_request ("get_string");
          req->set_return_type (CORBA::_tc_string);
          req->send_deferred ();
          sent = true;
          req->get_response ();
        }
      catch (CORBA::COMM_FAILURE const &ex)
        {
          expected_failure =
            !sent ||
            (req->response_received () &&
             ex.completed () == CORBA::COMPLETED_MAYBE);
        }
      catch (CORBA::TRANSIENT const &)
        {
          expected_failure = !sent;
        }

      if (!expected_failure)
        {
          ACE_DEBUG ((LM_ERROR,
                      "(%P|%t) - Expected COMM_FAILURE or TRANSIENT "
                      "from deferred request\n"));
          test_result = 1;
        }
      else
        {
          ACE_DEBUG ((LM_INFO,
                      "(%P|%t) - Deferred request failed as expected while %C\n",
                      sent ? "waiting for the response" : "sending"));
        }

      ACE_DEBUG ((LM_INFO, "(%P|%t) - #### Multiple deferred twoway DII (with discarded replies)\n"));

      int iterations = 10;
      int exceptions = 0;
      for (int i=0; i<iterations ;++i)
      {
        try
        {
          ACE_DEBUG ((LM_INFO, "(%P|%t) - get_string iteration #%d\n", i));

          req = obj->_request ("get_string");
          req->set_return_type (CORBA::_tc_string);
          req->send_deferred ();
              // Discard reply.

          ACE_DEBUG ((LM_INFO, "(%P|%t) - sent deferred\n"));
        }
        catch (const CORBA::Exception&)
        {
          ++exceptions;
        }
      }

      if (exceptions == 0)
      {
        ACE_DEBUG ((LM_ERROR, "(%P|%t) - All requests unexpectedly succeeded\n"));
        test_result = 1;
      }
      else
        {
          ACE_DEBUG ((LM_INFO, "(%P|%t) - Caught exceptions from requests as expected (%d)\n", exceptions));
        }

      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }

  return test_result;
}
