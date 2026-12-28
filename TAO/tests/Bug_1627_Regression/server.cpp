#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"
#include "Test_i.h"

#include "tao/IORTable/IORTable.h"
#include <memory>

ACE_TCHAR const *object_key = nullptr;
ACE_TCHAR const *ior_output_file = ACE_TEXT("server.ior");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("o:k:"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'k':
        object_key = get_opts.opt_arg ();
        break;
      case 'o':
        ior_output_file = get_opts.opt_arg ();
        break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "SERVER (%P): usage:  %s "
                           "-o <ior output file>"
                           "-k <object key>"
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

      CORBA::Object_var const poa_object = orb->resolve_initial_references ("RootPOA");

      if (CORBA::is_nil (poa_object.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "SERVER (%P): Unable to initialize the POA.\n"),
                            1);
        }

      PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (poa_object.in ());

      PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();

      if (parse_args (argc, argv) != 0)
      {
        return 1;
      }

      Test_i server_impl;

      PortableServer::ObjectId_var const id = root_poa->activate_object (std::addressof (server_impl));

      CORBA::Object_var const server = root_poa->id_to_reference (id.in ());

      CORBA::String_var const ior = orb->object_to_string (server.in ());

      CORBA::Object_var const table_object = orb->resolve_initial_references ("IORTable");

      IORTable::Table_var const adapter = IORTable::Table::_narrow (table_object.in ());

      adapter->bind ("Name-with-hyphens", ior.in ());


      {
        std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file (
          ACE_OS::fopen (ior_output_file, "w"), &ACE_OS::fclose);
        if (!output_file)
          {
            ACE_ERROR_RETURN ((LM_ERROR,
                                  "SERVER (%P): Cannot open output file "
                                  "for writing IOR: %s",
                                  ior_output_file),
                                 1);
          }
        ACE_OS::fprintf (output_file.get (), "%s", ior.in ());
      }

      ACE_DEBUG ((LM_DEBUG,
                  "SERVER (%P): Activated as file://%s\n",
                  ior_output_file));

      poa_manager->activate ();

      orb->run ();

      root_poa->destroy (true, true);
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("SERVER (%P): Caught exception:");
      return 1;
    }

  return 0;
}
