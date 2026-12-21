/**
 *  @file main.cpp
 *  @brief Implementation of the server.
 *  @author Alexander Babu Arulanthu <alex@cs.wustl.edu>
 *  @author Michael Kircher <Michael.Kircher@mchp.siemens.de>
 */

#include "test_i.h"
#include "tao/debug.h"
#include "ace/OS_NS_stdio.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_unistd.h"
#include <memory>

struct Options
{
  ACE_TCHAR const *ior_output_file {};
  ACE_TCHAR const *input_ior {};
  CORBA::ULong max_count {20};
  A::RunMode mode {A::RM_SLAVE};
};

int
parse_args (int argc, ACE_TCHAR *argv[], Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("o:k:c:dm"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'o':
        options.ior_output_file = get_opts.opt_arg ();
        break;
      case 'k':
        options.input_ior = get_opts.opt_arg ();
        break;
      case 'm':
        options.mode = A::RM_MASTER;
        if (options.ior_output_file == 0)
          options.ior_output_file = ACE_TEXT ("master.ior");
        break;
      case 'c':
        options.max_count = ACE_OS::atoi (get_opts.opt_arg ());
        break;
      case 'd':
        TAO_debug_level++;
        break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-o <iorfile>"
                           "\n",
                           argv [0]),
                          -1);
        break;
      }

  if (options.ior_output_file == 0)
    options.ior_output_file = ACE_TEXT ("slave.ior");

  if (options.input_ior == 0)
    options.input_ior = (options.mode == A::RM_SLAVE ? ACE_TEXT ("file://master.ior") : ACE_TEXT ("file://slave.ior"));

  // Indicates successful parsing of the command line
  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Options options {};
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      CORBA::Object_var const poa_object = orb->resolve_initial_references ("RootPOA");

      if (CORBA::is_nil (poa_object.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             " (%P|%t) Unable to initialize the POA.\n"),
                            1);
        }

      PortableServer::POA_var const root_poa = PortableServer::POA::_narrow (poa_object.in ());

      PortableServer::POAManager_var const poa_manager = root_poa->the_POAManager ();

      if (parse_args (argc, argv, options) != 0)
      {
        return 1;
      }

      // create, activate and initialize AMI reply handler
      Test_Reply_i test_i_rh_srv(orb.in (),
                                 options.max_count,
                                 options.mode);
      PortableServer::ObjectId_var id =
        root_poa->activate_object (std::addressof (test_i_rh_srv));

      CORBA::Object_var object = root_poa->id_to_reference (id.in ());

      A::AMI_TestHandler_var const rh = A::AMI_TestHandler::_narrow (object.in ());

      test_i_rh_srv.test_handler ().set_reply_handler (rh.in ());

      // create and activate test servant
      Test_i test_i_srv (orb.in (), rh.in (), options.mode);

      id = root_poa->activate_object (std::addressof (test_i_srv));

      object = root_poa->id_to_reference (id.in ());

      A::Test_var const test_var = A::Test::_narrow (object.in ());

      CORBA::String_var const ior = orb->object_to_string (test_var.in ());

      ACE_DEBUG ((LM_DEBUG, "Servant activated\n"));

      // If the ior_output_file exists, output the ior to it
      if (options.ior_output_file != 0)
        {
          std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> output_file (
            ACE_OS::fopen (options.ior_output_file, "w"), &ACE_OS::fclose);
          if (!output_file)
            ACE_ERROR_RETURN ((LM_ERROR,
                               "Cannot open output file for writing IOR: %s",
                               options.ior_output_file),
                              1);
          ACE_OS::fprintf (output_file.get (), "%s", ior.in ());
          output_file.reset ();
        }

      poa_manager->activate ();

      A::Test_var opponent;
      do {
        if (options.mode == A::RM_SLAVE)
        {
          ACE_OS::sleep (ACE_Time_Value (0, 100));
        }

        // get object reference for opponent
        object = orb->string_to_object (options.input_ior);
        opponent = A::Test::_narrow (object.in ());
      } while (options.mode == A::RM_SLAVE && CORBA::is_nil (opponent.in ()));

      if (CORBA::is_nil (opponent.in ()))
      {
        ACE_ERROR_RETURN ((LM_ERROR,
                           "Cannot resolve opponent IOR: %s",
                           options.input_ior),
                           1);
      }

      // register opponent
      test_i_srv.set_opponent (opponent.in ());
      test_i_rh_srv.test_handler ().set_opponent (opponent.in ());

      // start the show
      if (options.mode == A::RM_MASTER)
      {
        test_i_rh_srv.test_handler ().start ();
      }

      orb->run ();

      root_poa->destroy (true,  // ethernalize objects
                         false); // wait for completion

      orb->destroy ();

      ACE_DEBUG ((LM_DEBUG, "event loop finished\n"));
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Caught exception:");
      return 1;
    }

  return 0;
}
