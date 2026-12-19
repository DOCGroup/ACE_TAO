#include "TestC.h"
#include "ace/Get_Opt.h"

ACE_TCHAR const *ior = ACE_TEXT("file://test.ior");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("k:"));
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

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  bool received_expected_exception {};
  try
    {
      CORBA::ORB_var orb =
        CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv) != 0)
      {
        return 1;
      }

      CORBA::Object_var object =
        orb->string_to_object (ior);

      Test::Roundtrip_var roundtrip =
        Test::Roundtrip::_narrow (object.in ());

      if (CORBA::is_nil (roundtrip.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "Nil Test::Roundtrip reference <%s>\n",
                             ior),
                            1);
        }

      bool received_no_response = false;
      try
        {
          roundtrip->test_method (0);
        }
      catch (CORBA::NO_RESPONSE const &)
        {
          received_no_response = true;
        }

      if (!received_no_response)
        {
          roundtrip->shutdown ();
          orb->destroy ();
          ACE_ERROR_RETURN ((LM_ERROR, "ERROR, expecting NO_RESPONSE\n"), 1);
        }

      try
        {
          Test::Timestamp const time = 10;
          roundtrip->test_method (time);
        }
      catch (Test::ServerOverload const &)
        {
          ACE_DEBUG ((LM_DEBUG, "Received expected exception\n"));
          received_expected_exception = true;
        }

      roundtrip->shutdown ();
      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("");
      return 1;
    }

  if (!received_expected_exception)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         "ERROR, expecting a ServerOverload exception!!\n"),
                        1);
    }

  return 0;
}
