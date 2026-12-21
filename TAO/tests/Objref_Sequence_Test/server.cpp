#include "TestS.h"
#include <memory>
#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"

/// Implement the Server Interface
class ServerServant :
  public POA_Server
{
public:
  ServerServant (PortableServer::POA_ptr poa,
                 CORBA::ORB_ptr orb);
  ServerServant (ServerServant const &) = delete;
  ServerServant (ServerServant &&) = delete;
  ServerServant &operator= (ServerServant const &) = delete;
  ServerServant &operator= (ServerServant &&) = delete;

  void CreateExtra (CORBA::ULong length,
                    ServerSequence_out seq) override;
  void DeleteExtra (ServerSequence const &seq) override;

  //FUZZ: disable check_for_lack_ACE_OS
  void shutdown () override;
  //FUZZ: enable check_for_lack_ACE_OS

private:
  PortableServer::POA_var root_poa_;
  CORBA::ORB_var orb_;
};

ServerServant::ServerServant (PortableServer::POA_ptr poa,
                              CORBA::ORB_ptr orb)
  : root_poa_ (PortableServer::POA::_duplicate (poa))
  , orb_ (CORBA::ORB::_duplicate (orb))
{
}

void
ServerServant::CreateExtra (CORBA::ULong len,
                            ServerSequence_out seq)
{
  ACE_DEBUG ((LM_DEBUG,
              "(%P|%t) Create extra called with "
              " length [%d]\n", len));

  ACE_NEW_THROW_EX (seq,
                    ServerSequence (len),
                    CORBA::NO_MEMORY ());

  seq->length (len);

  for (CORBA::ULong cnt = 0 ;
       cnt < len ;
       cnt ++)
    {
      ServerServant *servant = 0;

      ACE_NEW_THROW_EX (servant,
                        ServerServant (this->root_poa_.in (),
                                       this->orb_.in ()),
                        CORBA::NO_MEMORY ());

      PortableServer::ObjectId_var const id = this->root_poa_->activate_object (servant);
      CORBA::Object_var const object = this->root_poa_->id_to_reference (id.in ());
      (*seq)[cnt] = Server::_narrow (object.in ());
    }

  ACE_DEBUG ((LM_DEBUG,
              "(%P|%t) Returned from CreateExtra ()\n"));
}

void
ServerServant::DeleteExtra (ServerSequence const &seq)
{
  ACE_DEBUG ((LM_DEBUG,
              "(%P|%t) Deleting %d sequences\n", seq.length ()));

  PortableServer::ObjectId_var oid;
  PortableServer::ServantBase *servant = 0;

  for (CORBA::ULong cnt = 0;
       cnt < seq.length ();
       cnt++)
    {
      oid =
        this->root_poa_->reference_to_id (seq [cnt]);
      servant =
        this->root_poa_->reference_to_servant (seq [cnt]);

      this->root_poa_->deactivate_object (oid.in ());
      servant->_remove_ref ();
      servant->_remove_ref ();
    }

  ACE_DEBUG ((LM_DEBUG,
              "(%P|%t) Returned after deleting sequences\n"));
}

void
ServerServant::shutdown ()
{
  this->orb_->shutdown (false);
}

struct Options
{
  ACE_TCHAR const *ior_output_file {ACE_TEXT ("test.ior")};
};

int
parse_args (int argc, ACE_TCHAR *argv[], Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("o:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'o':
        options.ior_output_file = get_opts.opt_arg ();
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
  Options options {};
  try
    {
      // Initialize the broker
      CORBA::ORB_var orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv, options) == -1)
      {
        return -1;
      }

      CORBA::Object_var vRootPOABase =
        orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var root_poa =
        PortableServer::POA::_narrow (vRootPOABase.in ());

      if (CORBA::is_nil (root_poa.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             " (%P|%t) Panic: nil RootPOA\n"),
                            1);
        }

      PortableServer::POAManager_ptr pRootPOAManager =
        root_poa->the_POAManager ();

      // Instantiate the server
      ServerServant *servant = 0;

      ACE_NEW_RETURN (servant,
                      ServerServant (root_poa.in (),
                                     orb.in ()),
                      1);

      PortableServer::ServantBase_var owner_transfer(servant);

      PortableServer::ObjectId_var id =
        root_poa->activate_object (servant);

      CORBA::Object_var object = root_poa->id_to_reference (id.in ());

      Server_var server =
        Server::_narrow (object.in ());

      // Announce the server
      CORBA::String_var obj_ref =
        orb->object_to_string (server.in ());

      // Output the IOR to the <ior_output_file>
      {
        std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file (
          ACE_OS::fopen (options.ior_output_file, "w"), &ACE_OS::fclose);
        if (!output_file)
          ACE_ERROR_RETURN ((LM_ERROR,
                             "Cannot open output file for writing IOR: %s",
                             options.ior_output_file),
                            1);
        ACE_OS::fprintf (output_file.get (), "%s", obj_ref.in ());
      }

      pRootPOAManager->activate ();

      orb->run ();
      ACE_DEBUG ((LM_DEBUG, "(%P|%t) server - event loop finished\n"));
      root_poa->destroy (true, true);
      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return 1;
    }
  return 0;
}
