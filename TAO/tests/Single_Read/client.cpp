#include "ace/Get_Opt.h"
#include "ace/Read_Buffer.h"
#include "testC.h"

// Name of file contains ior.
struct Client_Options
{
  ACE_TCHAR const *ior {ACE_TEXT ("file://ior")};
  u_long iterations {20};
  CORBA::ULong data_bytes {1000};
  bool shutdown_server {};
};

// Default iterations.

// Default number of bytes to send as data.

// Flag indicates whether to shutdown remote server or not upon client
// shutdown.

static int
parse_args (int argc, ACE_TCHAR **argv, Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT ("k:i:d:x"));
  int c {};

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'k':
        options.ior = get_opts.opt_arg ();
        break;
      case 'i':
        options.iterations = ACE_OS::atoi (get_opts.opt_arg ());
        break;
      case 'd':
        options.data_bytes = ACE_OS::atoi (get_opts.opt_arg ());
        break;
      case 'x':
        options.shutdown_server = true;
        break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s "
                           "-k IOR "
                           "-i iterations "
                           "-d data bytes "
                           "-x shutdown server "
                           "\n",
                           argv[0]),
                          -1);
      }

  if (options.ior == 0)
    ACE_ERROR_RETURN ((LM_ERROR,
                       ACE_TEXT ("Please specify the IOR for the servant\n")), -1);

  if (options.data_bytes < 10)
    ACE_ERROR_RETURN ((LM_ERROR,
                       "Please specify a value of more than 10 bytes\n"),
                      -1);

  // Indicates successful parsing of command line.
  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  try
    {
      // Initialize the ORB.
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      // Initialize options based on command-line arguments.
      int parse_args_result = parse_args (argc, argv, options);
      if (parse_args_result != 0)
        return parse_args_result;

      // Get an object reference from the argument string.
      CORBA::Object_var const object = orb->string_to_object (options.ior);

      // Try to narrow the object reference to a <test> reference.
      test_var const test_object = test::_narrow (object.in ());

      test::data the_data0 (options.data_bytes);
      the_data0.length (options.data_bytes);

      options.data_bytes *= 10;
      test::data the_data1 (options.data_bytes);
      the_data1.length (options.data_bytes);

      options.data_bytes /= 100;
      test::data the_data2 (options.data_bytes);
      the_data2.length (options.data_bytes);

      for (CORBA::ULong i = 1; i <= options.iterations; ++i)
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("client: Iteration %u @ %T\n"),
                      i));

          // Invoke the oneway method.
          test_object->method (i,
                               the_data0);

          // Invoke the oneway method.
          test_object->method (i,
                               the_data1);

          // Invoke the oneway method.
          test_object->method (i,
                               the_data2);
        }

      // Shutdown server.
      if (options.shutdown_server)
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("(%P|%t) Sending a shutdown call..\n")));
          test_object->shutdown ();
        }

      // Destroy the ORB.  On some platforms, e.g., Win32, the socket
      // library is closed at the end of main().  This means that any
      // socket calls made after main() fail. Hence if we wait for
      // static destructors to flush the queues, it will be too late.
      // Therefore, we use explicit destruction here and flush the
      // queues before main() ends.
      orb->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught:");
      return -1;
    }
  return 0;
}
