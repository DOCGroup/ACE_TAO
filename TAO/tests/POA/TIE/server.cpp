/**
 *  @file server.cpp
 *  @brief In this example,
 *  @author Irfan Pyarali
 */
#include "ace/streams.h"
#include <memory>
#include "ace/SString.h"
#include "test_i.h"
#include "ace/OS_NS_stdio.h"
#include "ace/Get_Opt.h"

ACE_TCHAR const *ior_1 = ACE_TEXT ("ior_1");
ACE_TCHAR const *ior_2 = ACE_TEXT ("ior_2");
ACE_TCHAR const *ior_3 = ACE_TEXT ("ior_3");
ACE_TCHAR const *ior_4 = ACE_TEXT ("ior_4");
ACE_TCHAR const *ior_5 = ACE_TEXT ("ior_5");
ACE_TCHAR const *ior_6 = ACE_TEXT ("ior_6");

int
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("a:b:c:d:e:f:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'a':
          ior_1 = get_opts.opt_arg ();
          break;
      case 'b':
          ior_2 = get_opts.opt_arg ();
          break;
      case 'c':
          ior_3 = get_opts.opt_arg ();
          break;
      case 'd':
          ior_4 = get_opts.opt_arg ();
          break;
      case 'e':
          ior_5 = get_opts.opt_arg ();
          break;
      case 'f':
          ior_6 = get_opts.opt_arg ();
          break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-a <ior_1> "
                           "-b <ior_2> "
                           "-c <ior_3> "
                           "-d <ior_4> "
                           "-e <ior_5> "
                           "-f <ior_6> "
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
  char str[256];

  try
    {
      ACE_OS::strcpy (str, "CORBA::ORB_init");

      // Initialize the ORB first.
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (parse_args (argc, argv) != 0)
          return 1;
      // Obtain the RootPOA.
      CORBA::Object_var const obj = orb->resolve_initial_references ("RootPOA");

      ACE_OS::strcpy (str, "PortableServer::POA::_narrow");

      // Get the POA_var object from Object_var.
      PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (obj.in ());

      ACE_OS::strcpy (str, "PortableServer::POA::the_POAManager");
      // Get the POAManager of the RootPOA.
      PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();

      // Policies for the firstPOA to be created.
      CORBA::PolicyList policies (2);
      policies.length (2);

      ACE_OS::strcpy (str,"PortableServer::POA::create_lifespan_policy");
      // Lifespan policy
      policies[0] =
        root_poa->create_lifespan_policy (PortableServer::PERSISTENT);

      ACE_OS::strcpy (str, "PortableServer::POA::create_implicit_activation_policy");
      // Implicit activation policy
      policies[1] =
        root_poa->create_implicit_activation_policy (PortableServer::IMPLICIT_ACTIVATION);

      ACE_OS::strcpy (str, "PortableServer::POA::create_POA");
      // Create the firstPOA under the RootPOA.
      ACE_CString name = "firstPOA";
      PortableServer::POA_var const first_poa = root_poa->create_POA (name.c_str (), poa_manager.in (), policies);

      ACE_OS::strcpy (str,"PortableServer::POA::create_POA");

      // Creation of POAs is over. Destroy the Policy objects.
      for (CORBA::ULong i = 0;
           i < policies.length ();
           ++i)
        {
          CORBA::Policy_ptr const policy = policies[i];
          policy->destroy ();
        }

      // Create A_i
      A_i a_impl (27, first_poa.in ());

      // Create B_i
      Outer_i::B_i b_impl (28, first_poa.in ());

      // Create C_i
      Outer_i::Inner_i::C_i c_impl (29, first_poa.in ());

      // Create A tie
      Tie_i a_tie_i (30);
      POA_A_tie <Tie_i> a_tie_impl (a_tie_i, first_poa.in ());

      // Create B tie
      Tie_i b_tie_i (31);
      POA_Outer::B_tie <Tie_i> b_tie_impl (b_tie_i, first_poa.in ());

      // Create C tie
      Tie_i c_tie_i (32);
      POA_Outer::Inner::C_tie <Tie_i> c_tie_impl (c_tie_i, first_poa.in ());

      ACE_OS::strcpy (str, "POA_A::_this");
      // Get Object Reference for the a_impl object.
      A_var const a = a_impl._this ();

      ACE_OS::strcpy (str, "POA_Outer::B::_this");
      // Get Object Reference for the b_impl object.
      Outer::B_var const b = b_impl._this ();

      ACE_OS::strcpy (str, "POA_Outer::Inner::C::_this");
      // Get Object Reference for the c_impl object.
      Outer::Inner::C_var const c = c_impl._this ();

      ACE_OS::strcpy (str, "POA_A::_this");
      // Get Object Reference for the a_tie_impl object.
      A_var const a_tie = a_tie_impl._this ();

      ACE_OS::strcpy (str, "POA_Outer::B::_this");
      // Get Object Reference for the a_tie_impl object.
      Outer::B_var const b_tie = b_tie_impl._this ();

      ACE_OS::strcpy (str, "POA_Outer::C::_this");
      // Get Object Reference for the c_tie_impl object.
      Outer::Inner::C_var const c_tie = c_tie_impl._this ();

      ACE_OS::strcpy (str, "CORBA::ORB::object_to_string");
      // Stringyfy all the object references and print them out.
      CORBA::String_var const first_ior = orb->object_to_string (a.in ());

      // Stringyfy all the object references and print them out.
      CORBA::String_var const second_ior = orb->object_to_string (b.in ());

      CORBA::String_var const third_ior = orb->object_to_string (c.in ());

      // Stringyfy all the object references and print them out.
      CORBA::String_var const forth_ior = orb->object_to_string (a_tie.in ());

      std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> output_file_1 (
        ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_1), "w"), &ACE_OS::fclose);
      std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> output_file_2 (
        ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_2), "w"), &ACE_OS::fclose);
      std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> output_file_3 (
        ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_3), "w"), &ACE_OS::fclose);
      {
        std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file_4 (
          ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_4), "w"), &ACE_OS::fclose);

        if (output_file_1)
        {
          ACE_OS::fprintf (output_file_1.get (),
                           "%s",
                           first_ior.in ());
          output_file_1.reset ();
        }

        if (output_file_2)
        {
          ACE_OS::fprintf (output_file_2.get (),
                           "%s",
                           second_ior.in ());
          output_file_2.reset ();
        }

        if (output_file_3)
        {
          ACE_OS::fprintf (output_file_3.get (),
                           "%s",
                           third_ior.in ());
          output_file_3.reset ();
        }

        if (output_file_4)
        {
          ACE_OS::fprintf (output_file_4.get (),
                           "%s",
                           forth_ior.in ());
        }
      }

      // Stringyfy all the object references and print them out.
      CORBA::String_var const fifth_ior = orb->object_to_string (b_tie.in ());

      // Stringyfy all the object references and print them out.
      CORBA::String_var const sixth_ior = orb->object_to_string (c_tie.in ());

      std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> output_file_5 (
        ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_5), "w"), &ACE_OS::fclose);
      {
        std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const output_file_6 (
          ACE_OS::fopen (ACE_TEXT_ALWAYS_CHAR(ior_6), "w"), &ACE_OS::fclose);

        if (output_file_5)
        {
          ACE_OS::fprintf (output_file_5.get (),
                           "%s",
                           fifth_ior.in ());
          output_file_5.reset ();
        }

        if (output_file_6)
        {
          ACE_OS::fprintf (output_file_6.get (),
                           "%s",
                           sixth_ior.in ());
        }
      }

      poa_manager->activate ();

      orb->run ();

      ACE_DEBUG ((LM_DEBUG, "(%P|%t) server - event loop finished\n"));

      root_poa->destroy (true, true);

      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception (str);
      return -1;
    }

  return 0;
}

