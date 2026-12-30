#include "tao/IORManipulation/IORManip_Loader.h"
#include "ace/SString.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_unistd.h"
#include "ace/OS_NS_stdio.h"
#include "ace/Time_Value.h"
#include "testC.h"

struct Client_Options
{
  ACE_TCHAR const *primary_ior {ACE_TEXT ("file://test.ior")};
  ACE_TCHAR const *secondary_ior {ACE_TEXT ("file://amba.ior")};
  ACE_TCHAR const *ready_file {};
  bool shutdown {};
};

int
parse_args (int argc, ACE_TCHAR *argv[], Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("k:m:r:x"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'k':
        options.primary_ior = get_opts.opt_arg ();
        break;

      case 'm':
        options.secondary_ior = get_opts.opt_arg ();
        break;

      case 'r':
        options.ready_file = get_opts.opt_arg ();
        break;

      case 'x':
        options.shutdown = true;
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k <ior> "
                           "-m <secondary ior> "
                           "[-r <ready file>] [-x] "
                           "\n",
                           argv[0]),
                          -1);
      }
  // Indicates successful parsing of the command line
  return 0;
}

void
run_test (Simple_Server_ptr const server);

int
run_automated_test (Simple_Server_ptr server, Simple_Server_ptr primary, ACE_TCHAR const *ready_file);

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

      // Primary server
      CORBA::Object_var const object_primary = orb->string_to_object (options.primary_ior);

      //Secondary server
      CORBA::Object_var const object_secondary = orb->string_to_object (options.secondary_ior);

      // Get an object reference for the ORBs IORManipultion object!
      CORBA::Object_ptr IORM =
        orb->resolve_initial_references (TAO_OBJID_IORMANIPULATION,
                                         0);

      TAO_IOP::TAO_IOR_Manipulation_ptr iorm =
        TAO_IOP::TAO_IOR_Manipulation::_narrow (IORM);

      TAO_IOP::TAO_IOR_Manipulation::IORList iors (2);
      iors.length (2);
      iors [0] = object_primary;
      iors [1] = object_secondary;

      CORBA::Object_var const merged = iorm->merge_iors (iors);

      // Combined IOR stuff
      Simple_Server_var const server = Simple_Server::_narrow (merged.in ());

      if (CORBA::is_nil (server.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Object reference <%s> is nil.\n"),
                             options.primary_ior),
                            1);
        }

      if (options.ready_file)
        {
          Simple_Server_var const primary = Simple_Server::_narrow (object_primary.in ());
          if (CORBA::is_nil (primary.in ())
              || run_automated_test (server.in (), primary.in (), options.ready_file) != 0)
            {
              return 1;
            }
        }
      else
        {
          run_test (server.in ());
        }

      if (options.shutdown)
        {
          server->shutdown ();
        }

      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Caught an exception\n");
      return -1;
    }
  return 0;
}

void run_test (Simple_Server_ptr const server)
{
  for (int loop {}; loop < 10; loop++)
    {
      try
        {
          // Make a remote call
          CORBA::Long ret =
            server->remote_call ();

          ACE_UNUSED_ARG (ret);

          ACE_OS::sleep (25);
        }
      catch (CORBA::TRANSIENT const &t)
        {
          if (t.completed () != CORBA::COMPLETED_NO)
            {
              t._tao_print_exception ("Unexpected kind of TRANSIENT");
            }
          else
            {
              ACE_DEBUG ((LM_DEBUG,
                          "The completed status %d\n", t.completed ()));
              ACE_DEBUG ((LM_DEBUG,
                          "Automagically re-issuing request on TRANSIENT\n"));
              ACE_OS::sleep (1);
            }
        }
      catch (CORBA::COMM_FAILURE const &f)
        {
          f._tao_print_exception ("A (sort of) expected COMM_FAILURE");
          ACE_DEBUG ((LM_DEBUG,
                      "Automagically re-issuing request on COMM_FAILURE\n"));
        }
      catch (CORBA::Exception const &ex)
        {
          ex._tao_print_exception ("Unexpected exception");
          throw;
        }
    }
}

int
run_automated_test (Simple_Server_ptr server, Simple_Server_ptr primary, ACE_TCHAR const *ready_file)
{
  // Prime the primary separately and verify that the merged reference uses it.
  if (primary->remote_call () != 1 || server->remote_call () != 2)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "The merged reference did not use the primary server\n"), 1);
    }

  FILE *file = ACE_OS::fopen (ready_file, ACE_TEXT ("w"));
  if (!file)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Cannot create ready file %s\n", ready_file), 1);
    }

  int const written = ACE_OS::fprintf (file, "ready\n");
  int const closed = ACE_OS::fclose (file);
  if (written < 0 || closed != 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Cannot write ready file %s\n", ready_file), 1);
    }

  // The driver removes the marker after stopping the primary.
  for (int attempt {}; attempt < 600 && ACE_OS::access (ready_file, F_OK) == 0; ++attempt)
    {
      ACE_OS::sleep (ACE_Time_Value (0, 100000));
    }
  if (ACE_OS::access (ready_file, F_OK) == 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Timed out waiting for the primary server to stop\n"), 1);
    }

  // A retry can be needed to discard the cached connection to the dead primary.
  // The secondary starts its counter at one, independent of the primary.
  bool failed_over {};
  for (int attempt {}; attempt < 10; ++attempt)
    {
      try
        {
          if (server->remote_call () != 1)
            {
              ACE_ERROR_RETURN ((LM_ERROR, "The merged reference did not fail over to the secondary server\n"), 1);
            }
          failed_over = true;
          break;
        }
      catch (CORBA::TRANSIENT const &ex)
        {
          if (ex.completed () != CORBA::COMPLETED_NO)
            {
              throw;
            }
        }
      catch (CORBA::COMM_FAILURE const &)
        {
          // A call on the dead primary's cached connection may report COMPLETED_MAYBE.
        }
      ACE_OS::sleep (ACE_Time_Value (0, 100000));
    }

  if (!failed_over || server->remote_call () != 2)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "No successful failover after primary server shutdown\n"), 1);
    }
  return 0;
}
