#include "Server_Task.h"
#include <memory>
#include "TestS.h"
#include "Hello.h"

#include "ace/Manual_Event.h"

Server_Task::Server_Task (ACE_TCHAR const *output,
                          CORBA::ORB_ptr sorb,
                          ACE_Manual_Event &me,
                          ACE_Thread_Manager *thr_mgr)
  : ACE_Task_Base (thr_mgr)
  , output_ (output)
  , me_ (me)
  , sorb_ (CORBA::ORB::_duplicate (sorb))
{
}

int
Server_Task::svc ()
{
 try
   {
     CORBA::Object_var const poa_object = this->sorb_->resolve_initial_references("RootPOA");

     PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (poa_object.in ());

     if (CORBA::is_nil (root_poa.in ()))
       {
         ACE_ERROR_RETURN ((LM_ERROR,
                            " (%P|%t) Panic: nil RootPOA\n"),
                           1);
       }

     PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();

     Hello *hello_impl {};
     ACE_NEW_RETURN (hello_impl,
                     Hello (this->sorb_.in (),
                            ACE_Thread::self ()),
                     1);

     PortableServer::ServantBase_var const owner_transfer(hello_impl);

     PortableServer::ObjectId_var const id = root_poa->activate_object (hello_impl);

     CORBA::Object_var const object = root_poa->id_to_reference (id.in ());

     Test::Hello_var const hello = Test::Hello::_narrow (object.in ());

     CORBA::String_var const ior = this->sorb_->object_to_string (hello.in ());

     // Output the IOR to the <this->output_>
     {
       std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file (
         ACE_OS::fopen (this->output_,
                                         "w"), &ACE_OS::fclose);
       if (!output_file)
         ACE_ERROR_RETURN ((LM_ERROR,
                            "Cannot open output file for writing IOR: %s",
                            this->output_),
                           1);

       ACE_OS::fprintf (output_file.get (), "%s", ior.in ());
     }

      poa_manager->activate ();

      // Signal the main thread before we call orb->run ();
     this->me_.signal ();

      this->sorb_->run ();

      ACE_DEBUG ((LM_DEBUG, "(%P|%t) server - event loop finished\n"));

      root_poa->destroy (true, true);

      this->sorb_->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }

  return 0;
}
