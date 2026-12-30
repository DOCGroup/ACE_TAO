// -*- C++ -*-
#include "Target.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"

const ACE_TCHAR *first_ior_file = ACE_TEXT ("first.ior");
const ACE_TCHAR *second_ior_file = ACE_TEXT ("second.ior");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("f:s:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'f':
        first_ior_file = get_opts.opt_arg ();
        break;

      case 's':
        second_ior_file = get_opts.opt_arg ();
        break;

      case '?':
      default:
        ACE_ERROR ((LM_ERROR,
                    "usage:  %s -f <first iorfile> -s <second iorfile>\n",
                    argv [0]));
        return -1;
      }

  return 0;
}

/// Activate a Target named @a name and write its IOR to @a ior_file.
int
activate (CORBA::ORB_ptr orb,
          PortableServer::POA_ptr poa,
          char const *name,
          ACE_TCHAR const *ior_file)
{
  Target *target_impl = nullptr;
  ACE_NEW_RETURN (target_impl,
                  Target (orb, name),
                  -1);
  PortableServer::ServantBase_var owner_transfer (target_impl);

  PortableServer::ObjectId_var id = poa->activate_object (target_impl);

  CORBA::Object_var object = poa->id_to_reference (id.in ());

  CORBA::String_var ior = orb->object_to_string (object.in ());

  FILE *output_file = ACE_OS::fopen (ior_file, "w");
  if (output_file == nullptr)
    {
      ACE_ERROR ((LM_ERROR,
                  "Cannot open output file for writing IOR: %s\n",
                  ior_file));
      return -1;
    }
  ACE_OS::fprintf (output_file, "%s", ior.in ());
  ACE_OS::fclose (output_file);

  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var orb = CORBA::ORB_init (argc, argv);

      CORBA::Object_var poa_object =
        orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var root_poa =
        PortableServer::POA::_narrow (poa_object.in ());

      if (CORBA::is_nil (root_poa.in ()))
        {
          ACE_ERROR ((LM_ERROR, "(%P|%t) Panic: nil RootPOA\n"));
          return 1;
        }

      PortableServer::POAManager_var poa_manager = root_poa->the_POAManager ();

      if (parse_args (argc, argv) != 0)
        return 1;

      // The second IOR is written last, the test script waits for it.
      if (activate (orb.in (), root_poa.in (), "first", first_ior_file) != 0 ||
          activate (orb.in (), root_poa.in (), "second", second_ior_file) != 0)
        return 1;

      poa_manager->activate ();

      orb->run ();

      ACE_DEBUG ((LM_DEBUG, "(%P|%t) server - event loop finished\n"));

      root_poa->destroy (true, true);

      orb->destroy ();
    }
  catch (const CORBA::Exception& ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }

  return 0;
}
