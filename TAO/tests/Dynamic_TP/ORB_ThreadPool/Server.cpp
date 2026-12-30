#include "Test_i.h"
#include <memory>
#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/Thread_Manager.h"

#include "tao/ORB_Core_TSS_Resources.h"
#include "tao/ORB_Core.h"
#include "tao/Dynamic_TP/DTP_Thread_Pool.h"

ACE_TCHAR const *ior_output_file = ACE_TEXT ("server.ior");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("o:s:p:"));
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
      CORBA::ORB_var const orb =
        CORBA::ORB_init (argc, argv);

      CORBA::Object_var const poa_object = orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (poa_object.in ());

      if (CORBA::is_nil (root_poa.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT (" (%P|%t) Server panic: nil RootPOA\n")),
                            1);
        }

      PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();

      if (parse_args (argc, argv) != 0)
        return 1;

      Sleeper_i *test_impl;
      ACE_NEW_RETURN (test_impl, Sleeper_i (orb.in ()), 1);
      PortableServer::ServantBase_var owner_transfer(test_impl);
      PortableServer::ObjectId_var const id = root_poa->activate_object (test_impl);
      CORBA::Object_var const object = root_poa->id_to_reference (id.in ());
      Test::Sleeper_var const sleeper = Test::Sleeper::_narrow (object.in ());
      CORBA::String_var const ior = orb->object_to_string (sleeper.in ());

      ACE_DEBUG ((LM_DEBUG,ACE_TEXT ("Server calling poa_manager::activate()\n")));
      poa_manager->activate ();

      // Output the IOR to the <ior_output_file>
      {
        std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file (
          ACE_OS::fopen (ior_output_file, "w"), &ACE_OS::fclose);
        if (!output_file)
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Cannot open output file %s for writing IOR: %C"),
                             ior_output_file,
                             ior.in ()),
                                1);
        ACE_OS::fprintf (output_file.get (), "%s", ior.in ());
      }

      TAO_ORB_Core_TSS_Resources const &tss = *orb->orb_core ()->get_tss_resources ();

      // The API calls it a lane but DTP Thread Pools
      // are always a single lane.
      TAO_DTP_Thread_Pool * const pool = static_cast<TAO_DTP_Thread_Pool *> (tss.lane_);

      if (pool == nullptr)
        {
          ACE_DEBUG ((LM_DEBUG,ACE_TEXT ("Server calling orb->run()\n")));
          orb->run ();
        }
      else
        {
          ACE_OS::sleep (1);
          ACE_DEBUG ((LM_DEBUG,ACE_TEXT ("Server calling pool->wait()\n")));
          pool->wait ();
        }

      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("(%P|%t) Server - event loop finished\n")));
      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Server Exception caught:");
      return 1;
    }

  return 0;
}
