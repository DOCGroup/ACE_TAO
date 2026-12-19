/**
 *  @file ORB_destroy.cpp
 *   @brief Simple ORB destruction test.
 *  @author  Irfan Pyarali <irfan@cs.wustl.edu>
 */


#include "tao/ORB.h"
#include "tao/PortableServer/PortableServer.h"
#include "tao/Utils/ORB_Manager.h"
#include "tao/Utils/Server_Main.h"

#include "ace/Log_Msg.h"

struct Destroy_Options
{
  char const *orb_name;
  bool destroy_orb;
  bool destroy_poa;
};

int
test_with_regular_poa_manager (int argc,
                               ACE_TCHAR **argv,
                               Destroy_Options const &options)
{
  try
    {
      CORBA::ORB_var orb =
        CORBA::ORB_init (argc, argv, options.orb_name);

      CORBA::Object_var obj =
        orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var root_poa =
        PortableServer::POA::_narrow (obj.in ());

      PortableServer::POAManager_var poa_manager =
        root_poa->the_POAManager ();

      poa_manager->activate ();

      if (options.destroy_poa)
        {
          root_poa->destroy (true, true);
        }

      if (options.destroy_orb)
        {
          orb->destroy ();
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception raised");
      return 1;
    }

  return 0;
}

int
test_without_poa_manager (int argc,
                          ACE_TCHAR **argv,
                          Destroy_Options const &options)
{
  try
    {
      CORBA::ORB_var orb =
        CORBA::ORB_init (argc, argv, options.orb_name);

      CORBA::Object_var obj =
        orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var root_poa =
        PortableServer::POA::_narrow (obj.in ());

      if (options.destroy_poa)
        {
          root_poa->destroy (true, true);
        }

      if (options.destroy_orb)
        {
          orb->destroy ();
        }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception raised");
      return 1;
    }

  return 0;
}

int
ACE_TMAIN(int argc, ACE_TCHAR *argv[])
{
  int result = 0;

  result = test_with_regular_poa_manager (argc, argv,
                                          {"destroy_nothing_with_poa_manager", false, false});
  ACE_TEST_ASSERT (result == 0);

  result = test_with_regular_poa_manager (argc, argv,
                                          {"destroy_poa_with_poa_manager", false, true});
  ACE_TEST_ASSERT (result == 0);

  result = test_with_regular_poa_manager (argc, argv,
                                          {"destroy_orb_with_poa_manager", true, false});
  ACE_TEST_ASSERT (result == 0);

  result = test_with_regular_poa_manager (argc, argv,
                                          {"destroy_poa_and_orb_with_poa_manager", true, true});
  ACE_TEST_ASSERT (result == 0);

  result = test_without_poa_manager (argc, argv,
                                     {"destroy_nothing_without_poa_manager", false, false});
  ACE_TEST_ASSERT (result == 0);

  result = test_without_poa_manager (argc, argv,
                                     {"destroy_poa_without_poa_manager", false, true});
  ACE_TEST_ASSERT (result == 0);

  result = test_without_poa_manager (argc, argv,
                                     {"destroy_orb_without_poa_manager", true, false});
  ACE_TEST_ASSERT (result == 0);

  result = test_without_poa_manager (argc, argv,
                                     {"destroy_poa_and_orb_without_poa_manager", true, true});
  ACE_TEST_ASSERT (result == 0);

  TAO_ORB_Manager orb_manager;
  if (orb_manager.fini () != 0 || orb_manager.fini () != 0)
    {
      return 1;
    }

  // Check that Server_Main can be constructed with a null name.
  TAO::Utils::Server_Main<PortableServer::ServantBase> const null_name_server (nullptr);

  ACE_TCHAR orb_name[] = ACE_TEXT ("ORB_Manager_fini");
  ACE_TCHAR *manager_argv[] = {orb_name, nullptr};
  int manager_argc = 1;
  try
    {
      if (orb_manager.init (manager_argc, manager_argv,
                            "ORB_Manager_fini") != 0
          || orb_manager.fini () != 0
          || orb_manager.fini () != 0)
      {
        return 1;
      }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception raised");
      return 1;
    }

  return 0;
}
