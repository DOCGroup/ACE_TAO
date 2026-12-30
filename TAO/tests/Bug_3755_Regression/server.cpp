#include "ace/Get_Opt.h"
#include "ace/ARGV.h"
#include "tao/RTCORBA/RTCORBA.h"
#include "tao/RTCORBA/Priority_Mapping_Manager.h"

struct Server_Options
{
  ACE_TCHAR const *orb1_args {ACE_TEXT ("AAA -ORBGestalt LOCAL -ORBSvcConf MY_TEST_ORB_1.conf")};
  ACE_TCHAR const *orb2_args {ACE_TEXT ("BBB -ORBGestalt LOCAL -ORBSvcConf MY_TEST_ORB_2.conf")};
  ACE_TCHAR const *mapping_file1 {ACE_TEXT ("TAO_PRIORITY_MAPPING1.dat")};
  ACE_TCHAR const *mapping_file2 {ACE_TEXT ("TAO_PRIORITY_MAPPING2.dat")};
};

int
parse_args (int argc, ACE_TCHAR *argv[], Server_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("a:b:y:z:"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'a':
        options.orb1_args = get_opts.opt_arg ();
        break;
      case 'b':
        options.orb2_args = get_opts.opt_arg ();
        break;
      case 'y':
        options.mapping_file1 = get_opts.opt_arg ();
        break;
      case 'z':
        options.mapping_file2 = get_opts.opt_arg ();
        break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           ACE_TEXT ("usage:  %s ")
                           ACE_TEXT ("-a <orb1_args> ")
                           ACE_TEXT ("-b <orb2_args> ")
                           ACE_TEXT ("-y <mapping_file_for_orb1> ")
                           ACE_TEXT ("-z <mapping_file_for_orb2>\n"),
                           argv [0]),
                          -1);
      }
  // Indicates successful parsing of the command line
  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Server_Options options {};
  try
    {
      if (parse_args (argc, argv, options) != 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Cannot process args\n")),
                            1);
        }

      ACE_ARGV orb1_argv (options.orb1_args);
      int orb1_argc = orb1_argv.argc ();

      ACE_ARGV orb2_argv (options.orb2_args);
      int orb2_argc = orb2_argv.argc ();

      ACE_DEBUG ((LM_DEBUG,
                  "Initialize ORB instances...\n"));

      CORBA::ORB_var const orb1 = CORBA::ORB_init (orb1_argc, orb1_argv.argv (), options.mapping_file1);

      CORBA::ORB_var const orb2 = CORBA::ORB_init (orb2_argc, orb2_argv.argv (), options.mapping_file2);

      ACE_DEBUG ((LM_DEBUG,
                  "After ORB_init...\n"));


      // Demonstrate the priority mapping  ====================================

      CORBA::Object_var pmMgrObj1 =
        orb1->resolve_initial_references ("PriorityMappingManager");

      RTCORBA::PriorityMappingManager_var mappingMgr1 =
        RTCORBA::PriorityMappingManager::_narrow (pmMgrObj1.in ());

      RTCORBA::PriorityMapping *priorityMapping1 = mappingMgr1->mapping ();

      ACE_DEBUG ((LM_DEBUG,
                  "Priority Manager & mapping interfaces resolved.\n"));

      // Write the mapping to a file
      FILE *output_file = nullptr;
      if (options.mapping_file1 != nullptr)
        {
          output_file = ACE_OS::fopen (options.mapping_file1, "w");

          if (output_file == nullptr)
            {
              ACE_ERROR ((LM_ERROR,
                          "Cannot open output file for mapping 1\n"));
              return -1;
            }
        }

      short rtCorbaPriority1 {RTCORBA::minPriority - 1};
      short nativePriority1 {};
      bool status1 {};

      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Sending mapped priorities to %s...\n"),
                  options.mapping_file1));

      while (rtCorbaPriority1 < RTCORBA::maxPriority)
        {
          ++rtCorbaPriority1;

          status1 = priorityMapping1->to_native (rtCorbaPriority1,
                                                 nativePriority1);

          if (!status1)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("Could not map rtCorba priority %d ")
                          "to a native priority.\n",
                          rtCorbaPriority1));
            }
          else
            {
              ACE_OS::fprintf (output_file, "%d %d\n",
                               rtCorbaPriority1,
                               nativePriority1);
            }
        }

      ACE_OS::fclose (output_file);

      CORBA::Object_var pmMgrObj2 =
        orb2->resolve_initial_references ("PriorityMappingManager");

      RTCORBA::PriorityMappingManager_var mappingMgr2 =
        RTCORBA::PriorityMappingManager::_narrow (pmMgrObj2.in ());

      RTCORBA::PriorityMapping *priorityMapping2 = mappingMgr2->mapping ();

      ACE_DEBUG ((LM_DEBUG,
                  "Priority Manager & mapping interfaces resolved.\n"));

      // Write the mapping to a file
      output_file = nullptr;
      if (options.mapping_file2 != nullptr)
        {
          output_file = ACE_OS::fopen (options.mapping_file2, "w");

          if (output_file == nullptr)
            {
              ACE_ERROR ((LM_ERROR,
                          "Cannot open output file for mapping 1\n"));
              return -1;
            }
        }

      short rtCorbaPriority2 {RTCORBA::minPriority - 1};
      short nativePriority2 {};
      bool status2 {};

      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Sending mapped priorities to %s...\n"),
                  options.mapping_file2));

      while (rtCorbaPriority2 < RTCORBA::maxPriority)
        {
          ++rtCorbaPriority2;

          status2 = priorityMapping2->to_native (rtCorbaPriority2,
                                                 nativePriority2);

          if (!status2)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("Could not map rtCorba priority %d ")
                          "to a native priority.\n",
                          rtCorbaPriority2));
            }
          else
            {
              ACE_OS::fprintf (output_file, "%d %d\n",
                               rtCorbaPriority2,
                               nativePriority2);
            }
        }

      ACE_OS::fclose (output_file);

      // END priority mapping demonstration
    }
  catch (CORBA::SystemException const &sysEx)
    {
      sysEx._tao_print_exception ("Caught SystemException in main:\n");
      return 1;
    }

  return 0;
}
