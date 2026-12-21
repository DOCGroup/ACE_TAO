#include "tao/ORB.h"
#include <memory>
#include "tao/PortableServer/PortableServer.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"

struct Server_Options
{
  ACE_TCHAR const *ready_file {ACE_TEXT ("ready")};
};

int ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var orb = CORBA::ORB_init (argc, argv);
      Server_Options options {};
      ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("o:"));
      if (get_opts () == 'o')
        {
          options.ready_file = get_opts.opt_arg ();
        }
      CORBA::Object_var object = orb->resolve_initial_references ("RootPOA");
      PortableServer::POA_var poa = PortableServer::POA::_narrow (object.in ());
      PortableServer::POAManager_var manager = poa->the_POAManager ();
      manager->activate ();
      std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> file (
        ACE_OS::fopen (options.ready_file, ACE_TEXT ("w")), &ACE_OS::fclose);
      if (!file)
        {
          return 1;
        }
      ACE_OS::fputs ("ready\n", file.get ());
      file.reset ();
      ACE_Time_Value runtime (40);
      orb->run (runtime);
      poa->destroy (true, true);
      orb->destroy ();
      return 0;
    }
  catch (CORBA::Exception const &ex)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("(%P|%t) Transport_Idle_Scanner: %C\n"),
                  ex._name ()));
      return 1;
    }
}
