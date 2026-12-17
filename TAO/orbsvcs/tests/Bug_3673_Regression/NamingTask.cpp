#include "NamingTask.h"
#include "orbsvcs/Naming/Naming_Server.h"
#include "ace/OS_NS_unistd.h"
#include "ace/Argv_Type_Converter.h"

NamingTask::NamingTask (char const *orbname, int argc, ACE_TCHAR **argv, unsigned short port)
 : initialized_(false)
{
  ACE_TCHAR **my_argv = new ACE_TCHAR *[argc + 2];
  ACE_TCHAR buf[128];
  int my_argc {};
  for(; my_argc<argc ;++my_argc)
    {
      my_argv[my_argc] = argv[my_argc];
    }
  ACE_OS::sprintf (buf, ACE_TEXT ("iiop://localhost:%d"), port);
  ACE_TCHAR const *epopt = ACE_TEXT ("-ORBEndpoint");
  my_argv[my_argc++] = const_cast<ACE_TCHAR *> (epopt);
  my_argv[my_argc++] = buf;

  orb_ = CORBA::ORB_init (my_argc, my_argv, orbname);

  delete [] my_argv;
}

void NamingTask::waitInit ()
{
  // Wait for Naming Service initialized.
  while (! initialized_) {
    ACE_OS::sleep (ACE_Time_Value (0, 100 * 1000));
  }
}

void NamingTask::end ()
{
  orb_->shutdown(false);
  this->wait ();
}

char const *NamingTask::ior ()
{
  return ior_.in ();
}

int NamingTask::svc ()
{
  try {
    // Get reference to Root POA
    CORBA::Object_var obj = orb_->resolve_initial_references("RootPOA");
    PortableServer::POA_var poa = PortableServer::POA::_narrow(obj.in());

    // Activate POA Manager
    PortableServer::POAManager_var poaManager = poa->the_POAManager();
    poaManager->activate();

    // Initialize the naming service
    // We are not going to look for other naming servers
    TAO_Naming_Server naming;
    if (naming.init(orb_.in(),
                    poa.in(),
                    ACE_DEFAULT_MAP_SIZE,
                    0,
                    0,
                    0,
                    TAO_NAMING_BASE_ADDR,
                    0) == 0)
    {
      ACE_DEBUG ((LM_DEBUG, "The Naming Service Task is ready.\n"));
      ior_ = naming.naming_service_ior ();
      initialized_ = true;
      // Accept requests
      orb_->run();
      return 0;
    }
    else
    {
      CORBA::Object_var const obj = this->orb_->resolve_initial_references ("RootPOA");
      PortableServer::POA_var const poa = PortableServer::POA::_narrow (obj.in ());

      PortableServer::POAManager_var const poa_manager = poa->the_POAManager ();
      poa_manager->activate ();

      // We are not going to look for other naming servers.
      TAO_Naming_Server naming;
      if (naming.init (this->orb_.in (),
                       poa.in (),
                       ACE_DEFAULT_MAP_SIZE,
                       0,
                       false,
                       0,
                       TAO_NAMING_BASE_ADDR,
                       0) == 0)
        {
          ACE_DEBUG ((LM_DEBUG, "The Naming Service Task is ready.\n"));
          this->ior_ = naming.naming_service_ior ();
          this->initialized_.store (true);
          this->orb_->run ();
          return 0;
        }

      ACE_ERROR ((LM_ERROR, "Unable to initialize the Naming Service.\n"));
    }
  }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("NamingTask::svc() CORBA::Exception: ");
    }

  return -1;
}

