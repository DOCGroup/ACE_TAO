#include "TestC.h"
#include "Global.h"
#include "ace/Get_Opt.h"
#include "ace/streams.h"

struct Client_Options
{
  ACE_TCHAR const *ior {ACE_TEXT ("file://server.ior")};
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
                           argv [0]),
                          -1);
      }
  // Indicates successful parsing of the command line
  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  int status {};
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv, options) != 0)
      {
        return 1;
      }

      CORBA::Object_var tmp =
        orb->string_to_object (options.ior);

      Test::LongDoubleTest_var longDoubleTest =
        Test::LongDoubleTest::_narrow (tmp.in ());

      if (CORBA::is_nil (longDoubleTest.in ()))
        {
          ACE_ERROR_RETURN ((LM_DEBUG,
                             ACE_TEXT ("Nil Test::LongDoubleTest reference <%s>\n"),
                             options.ior),
                            1);
        }

      CORBA::LongDouble const ld = longDoubleTest->get_long_double ();

      if (ld == Global::get_long_double ())
        {
          cout << "Received: " << ld << endl;
        }
      else
        {
          ACE_ERROR ((LM_DEBUG,
                      "Client did not receive "
                      "expected CORBA::LongDouble\n"));
          cerr << "Received: " << ld << " instead of "
               << Global::get_long_double () << endl;
          status = 1;
        }

      longDoubleTest->shutdown ();

      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      status = 1;
    }

  return status;
}
