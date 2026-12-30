#include "status_i.h"
#include "tao/PortableServer/PortableServer.h"
#include "orbsvcs/CosNamingC.h"
#include <memory>

int ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      // First initialize the ORB, that will remove some arguments...
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (argc < 2)
        {
          ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\nUsage:\n  %s [NAME to insert in Naming Service]\n"), argv[0]));
          return -1;
        }
      // Get a reference to the RootPOA
      CORBA::Object_var const poa_object = orb->resolve_initial_references ("RootPOA");

      // narrow down to the correct reference
      PortableServer::POA_var const poa = PortableServer::POA::_narrow (poa_object.in ());

      // Set a POA Manager
      PortableServer::POAManager_var const poa_manager = poa->the_POAManager ();

      // Activate the POA Manager
      poa_manager->activate ();

      // Create the servant
      corbaloc_Status_i status_i;
      status_i.set_name (ACE_TEXT_ALWAYS_CHAR (argv[1]));
      // Activate it to obtain the reference
      PortableServer::ObjectId_var const id = poa->activate_object (std::addressof (status_i));

      CORBA::Object_var const object = poa->id_to_reference (id.in ());

      corbaloc::Status_var const status = corbaloc::Status::_narrow (object.in ());

      // Get a reference to Naming Context
      CORBA::Object_var const naming_context_object = orb->resolve_initial_references ("NameService");

      // Narrow down the reference
      CosNaming::NamingContext_var const naming_context =
        CosNaming::NamingContext::_narrow (naming_context_object.in ());

      // Bind Iterator_Factory to the Naming Context
      CosNaming::Name name (1);
      name.length (1);
      name[0].id = CORBA::string_dup (ACE_TEXT_ALWAYS_CHAR (argv[1]));

      naming_context->rebind (name, status.in ());

      // Run the orb
      orb->run ();

      // Destroy the POA, waiting until the destruction terminates
      poa->destroy (true, true);
      orb->destroy ();
    }
  catch (CORBA::SystemException const& ex){
    ex._tao_print_exception ("CORBA exception raised! ");
  }
  catch (CORBA::Exception const& ex){
    ex._tao_print_exception ("Exception caught in server");
  }

  return 0;
}
