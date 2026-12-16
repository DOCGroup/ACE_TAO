#include "simpleI.h"
#include <memory>

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

      CORBA::Object_var obj = orb->resolve_initial_references("RootPOA");

      PortableServer::POA_var poa = PortableServer::POA::_narrow(obj.in());

      PortableServer::POAManager_var man = poa->the_POAManager();

      man->activate ();

      // Keep the stack servant alive while the ORB is running.
      simple_i simp;

      PortableServer::ObjectId_var objId = poa->activate_object(std::addressof (simp));

      orb->run ();
    }
  catch (CORBA::Exception const&)
    {
      ACE_DEBUG ((LM_DEBUG, "server failed to start\n"));
      return 1;
    }

  return 0;
}
