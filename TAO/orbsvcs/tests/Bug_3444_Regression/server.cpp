#include "Test_impl.h"
#include <memory>
#include "ace/OS_NS_stdio.h"
#include "ace/Get_Opt.h"
#include "orbsvcs/PortableGroup/GOA.h"


ACE_TCHAR const *uipmc_url = nullptr;
ACE_TCHAR const *ior_output_file = nullptr;

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("o:u:"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'u':
        uipmc_url = get_opts.opt_arg ();
        break;
      case 'o':
        ior_output_file = get_opts.opt_arg ();
        break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-o <iorfile>"
                           "-u <miop_url>"
                           "\n",
                           argv [0]),
                          -1);
      }
  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv) != 0)
        ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Wrong arguments\n")), -1);

      CORBA::Object_var const poa_object = orb->resolve_initial_references ("RootPOA");

      // ACE_NEW_RETURN needs a writable raw pointer; owner adopts the servant reference.
      Server_impl *server_obj {};
      ACE_NEW_RETURN (server_obj,
                      Server_impl (orb.in ()),
                      -1);
      PortableServer::ServantBase_var const owner (server_obj);

      CORBA::String_var ior;
      if (uipmc_url)
        {
          PortableGroup::GOA_var const root_poa =
            PortableGroup::GOA::_narrow (poa_object.in ());

          if (CORBA::is_nil (root_poa.in ()))
            {
              ACE_ERROR_RETURN ((LM_ERROR,
                                 ACE_TEXT (" (%P|%t) Panic: nil RootPOA\n")),
                                1);
            }

          PortableServer::POAManager_var const poa_manager =
            root_poa->the_POAManager ();

          // create UIPMC reference
          CORBA::Object_var ref =
            orb->string_to_object (uipmc_url);

          PortableServer::ObjectId_var const id = root_poa->create_id_for_reference (ref.in ());

          root_poa->activate_object_with_id (id.in (),
                                             server_obj);

          ior =
            orb->object_to_string (ref.in ());

          poa_manager->activate ();
        }
      else
        {
          PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (poa_object.in ());

          if (CORBA::is_nil (root_poa.in ()))
            {
              ACE_ERROR_RETURN ((LM_ERROR,
                                 ACE_TEXT (" (%P|%t) Panic: nil RootPOA\n")),
                                1);
            }

          PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();

          CORBA::Object_var const ref = server_obj->_this ();

          ior =
            orb->object_to_string (ref.in ());

          poa_manager->activate ();
        }

      if (ior_output_file != nullptr)
        {
          std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file (
            ACE_OS::fopen (ior_output_file, "w"), &ACE_OS::fclose);
          if (!output_file)
            {
              ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("%p\n"), ACE_TEXT ("fopen")), -1);
            }
          ACE_OS::fprintf (output_file.get (), "%s", ior.in ());
        }

      orb->run ();

      orb->destroy ();
    }
  catch (::CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception in server.cpp:\n");
      return -1;
    }

  return 0;
}
