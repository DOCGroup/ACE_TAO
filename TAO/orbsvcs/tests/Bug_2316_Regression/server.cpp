#include "Test_impl.h"
#include <memory>
#include "ace/OS_NS_stdio.h"
#include "ace/Get_Opt.h"

const ACE_TCHAR *ior_output_file = ACE_TEXT ("server.ior");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("o:"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'o':
        ior_output_file = get_opts.opt_arg ();
        break;

      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-o <iorfile>"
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
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

        if (parse_args (argc, argv) != 0)
        {
          return 1;
        }

        CORBA::Object_var const poa_object = orb->resolve_initial_references ("RootPOA");
        PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (poa_object.in ());
        PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();
      poa_manager->activate ();

        Server_impl* server_obj = new Server_impl(orb.in());
        PortableServer::ServantBase_var owner (server_obj);
        server_var const server = server_obj->_this ();
        CORBA::String_var const ior = orb->object_to_string (server.in ());

        {
          std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file (
            ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_output_file), "w"), &ACE_OS::fclose);
          if (!output_file)
            {
              ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("%p\n"), ACE_TEXT ("fopen")), 1);
            }
          ACE_OS::fprintf (output_file.get (), "%s", ior.in ());
        }

      orb->run ();
      orb->destroy ();
    }
  catch (...)
    {
      return 1;
    }

  return 0;
}
