#include "TestS.h"
#include <memory>

#include "tao/Strategies/advanced_resource.h"

#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"
#include "ace/SString.h"
#include "ace/Task.h"

struct Servant : virtual POA_Test::Hello
{
  explicit Servant (const CORBA::ORB_var &orb)
    : orb_ (orb)
  {}
  Servant (Servant const &) = delete;
  Servant &operator= (Servant const &) = delete;
  Servant (Servant &&) = delete;
  Servant &operator= (Servant &&) = delete;

  char *get_string () override
  {
    CORBA::String_var str ("hello");
    return str._retn ();
  }

  void shutdown () override
  {
    this->orb_->shutdown (false);
  }

  CORBA::ORB_var orb_;
};

struct ORBTask : ACE_Task_Base
{
  explicit ORBTask (const CORBA::ORB_var &orb)
    : orb_ (orb)
  {}

  int svc () override
  {
    try
      {
        this->orb_->run ();
        return 0;
      }
    catch (CORBA::Exception const &e)
      {
        e._tao_print_exception ("Exception caught from ORB::run:");
      }
    catch (...)
      {
        ACE_ERROR ((LM_ERROR, ACE_TEXT ("ERROR unknown exception caught ")
                              ACE_TEXT ("from ORB::run\n")));
      }
    return 1;
  }

  CORBA::ORB_var orb_;
};

struct Options
{
  ACE_TCHAR const *server_ior_file {};
  ACE_TCHAR const *client_ior_file {};
};

int ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      ACE_Get_Opt opts (argc, argv, ACE_TEXT ("s:c:"));
      Options options {};
      for (int o; (o = opts ()) != -1;)
        {
          switch (o)
            {
            case 's':
              options.server_ior_file = opts.opt_arg ();
              break;
            case 'c':
              options.client_ior_file = opts.opt_arg ();
              break;
            }
        }

      Servant srv (orb);
      ORBTask task (orb);

      if (options.server_ior_file)
        {
          CORBA::Object_var obj = orb->resolve_initial_references ("RootPOA");
          PortableServer::POA_var poa = PortableServer::POA::_narrow (obj);
          PortableServer::POAManager_var pm = poa->the_POAManager ();
          pm->activate ();
          Test::Hello_var srv_obj = srv._this ();
          CORBA::String_var srv_str = orb->object_to_string (srv_obj);
          {
            std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const ior_file (
              ACE_OS::fopen (options.server_ior_file, "w"), &ACE_OS::fclose);
            if (!ior_file)
              {
                ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("%p\n"), ACE_TEXT ("fopen")), 1);
              }
            ACE_OS::fputs (srv_str, ior_file.get ());
          }
          if (!options.client_ior_file)
            task.activate();
        }

      if (options.client_ior_file)
        {
          ACE_CString ior ("file://");
          ior += ACE_TEXT_ALWAYS_CHAR (options.client_ior_file);
          CORBA::Object_var obj = orb->string_to_object (ior.c_str ());
          Test::Hello_var const hello = Test::Hello::_narrow (obj);
          CORBA::String_var str = hello->get_string ();
          ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("(%P|%t) - returned <%C>\n"),
                      str.in ()));
          hello->shutdown ();
        }
      else if (options.server_ior_file)
        {
          task.wait ();
        }

      orb->destroy ();
      return 0;
    }
  catch (CORBA::Exception const &e)
    {
      e._tao_print_exception ("Exception caught:");
    }
  catch (...)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("ERROR unknown exception ")
                            ACE_TEXT ("caught in main\n")));
    }
  return 1;
}
