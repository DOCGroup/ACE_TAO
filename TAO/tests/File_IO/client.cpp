/**
 *  @file client.cpp
 *    @brief A client program for the File IDL module
 *  @author  Irfan Pyarali
 */

#include "FileC.h"
#include "tao/debug.h"
#include "ace/Get_Opt.h"
#include "ace/Read_Buffer.h"
#include "ace/SString.h"
#include "ace/Thread_Manager.h"
#include "ace/OS_NS_fcntl.h"
#include "ace/OS_NS_unistd.h"

struct Client_Options
{
  ACE_TCHAR const *ior_file {ACE_TEXT ("ior")};
  ACE_TCHAR const *file_name {ACE_TEXT ("big.txt")};
  int thread_count {4};
  int iterations {100};
};


struct Client_Context
{
  ACE_CString const &ior;
  Client_Options const &options;
};

static CORBA::ORB_var orb;

static int
parse_args (int argc, ACE_TCHAR **argv, Client_Options &options)
{
  ACE_Get_Opt get_opts (argc, argv, ACE_TEXT("t:dk:f:i:"));
  int c;

  while ((c = get_opts ()) != -1)
    switch (c)
      {
      case 'd':
        TAO_debug_level++;
        break;
      case 'k':
        options.ior_file = get_opts.opt_arg ();
        break;
      case 'f':
        options.file_name = get_opts.opt_arg ();
        break;
      case 't':
        options.thread_count = ACE_OS::atoi (get_opts.opt_arg ());
        break;
      case 'i':
        options.iterations = ACE_OS::atoi (get_opts.opt_arg ());
        break;
      case '?':
      default:
        ACE_ERROR_RETURN ((LM_ERROR,
                           "usage:  %s"
                           "[-k <iorfile>]"
                           "[-f <filename>]"
                           "[-m <message>]"
                           "[-t <threads>]"
                           "[-i <iterations>]"
                           "\n",
                           argv [0]),
                          -1);
      }

  if (options.ior_file == 0)
    ACE_ERROR_RETURN ((LM_ERROR,
                       "Please specify the IOR for the servant"), -1);

  // Indicates successful parsing of command line.
  return 0;
}

void
validate_connection (CORBA::Object_ptr object)
{
  // Try to validate the connection several times, ignoring transient
  // exceptions.  If the connection can still not be setup, return
  // failure.
  for (int i = 0; i < 100; ++i)
    {
      try
        {
          object->_non_existent ();
        }
      catch (CORBA::TRANSIENT const &)
        {
          // Ignore...
        }
      catch (const CORBA::Exception&)
        {
          // Rethrow any other exceptions.
          throw;
        }
    }
}

static ACE_THR_FUNC_RETURN
MTTEST (void *args)
{
  Client_Context const &context = *static_cast<Client_Context const *> (args);
  Client_Options const &options = context.options;
  try
    {
      CORBA::Object_var const object = orb->string_to_object (context.ior.c_str ());

      validate_connection (object.in ());

      // Narrow the object reference to a File::System
      File::System_var const file_system = File::System::_narrow (object.in ());

      // Create the file filename i.e "test"
      File::Descriptor_var const fd = file_system->open (ACE_TEXT_ALWAYS_CHAR(options.file_name),
                                                   O_RDONLY);

      for( int i = 0; i < options.iterations; ++i)
        {
          //seek to the beginning of the file
#if 0
          ACE_DEBUG((LM_DEBUG,"Making request number %d\n",i));
#endif /*if 0*/

          fd->lseek (0, SEEK_SET);

          // Read back the written message
          // Twice the size of the socket buffer
          File::Descriptor::DataBuffer_var const data_received = fd->read (128*1024);
        }

      // close the file
      fd->destroy ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught in main");
      return ACE_THR_FUNC_RETURN_NULL;
    }

  return ACE_THR_FUNC_RETURN_NULL;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Client_Options options {};
  try
    {
      // Initialize the ORB
      orb = CORBA::ORB_init (argc, argv);

      // Parse the command-line arguments to get the IOR
      parse_args (argc, argv, options);

      // parse args should catch this, but just in case...
      if (options.ior_file == 0)
        return 0;

      // Read the file, and get the IOR
      ACE_HANDLE const input_file = ACE_OS::open (options.ior_file, 0);
      if (input_file == ACE_INVALID_HANDLE)
      {
        ACE_ERROR_RETURN ((LM_ERROR,
                           "Cannot open input file for reading IOR: %s\n",
                           options.ior_file),
                          -1);
      }
      ACE_Read_Buffer ior_buffer (input_file);
      char *data = ior_buffer.read ();
      if (data == 0)
      {
        ACE_ERROR_RETURN ((LM_ERROR,
                           "Unable to read ior\n"),
                          -1);
      }

      ACE_CString ior = data;
      ior_buffer.alloc ()->free (data);
      ACE_OS::close (input_file);

      Client_Context context {ior, options};
      ACE_Thread_Manager *const thread_manager = ACE_Thread_Manager::instance ();
      if (thread_manager->spawn_n (options.thread_count, MTTEST, &context, THR_NEW_LWP | THR_DETACHED) == -1)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%p\n%a"),
                      ACE_TEXT ("thread create failed")));
          thread_manager->wait ();
          return -1;
        }
      thread_manager->wait ();
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception caught in main");
      return -1;
    }

  return 0;
}
