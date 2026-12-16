/**
 *  @file Pipe_Test.cpp
 *  @brief Tests the construction of multiple pipes in a process.
 *  @author Irfan Pyarali <irfan@cs.wustl.edu>
 */

#include "test_config.h"
#include "ace/Pipe.h"
#include "ace/Process.h"
#include "ace/Get_Opt.h"
#include "ace/ACE.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_unistd.h"
#if defined (ACE_HAS_ALLOC_HOOKS)
# include "ace/Malloc_Allocator.h"
#endif
#include <cstring>
#include <limits>

// Indicates whether we should close the pipe or not.
static int close_pipe = 1;

// Indicates whether we're running as the child or the parent.
static int child_process = 0;

// Number of iterations to run the test.
static int iterations = ACE_MAX_ITERATIONS;

// Explain usage and exit.
static void
print_usage_and_die ()
{
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("usage: %n [-d (don't close pipes)] ")
              ACE_TEXT ("[-c (child process)] [-i (iterations)]\n")));
  ACE_OS::exit (1);
}

// Parse the command-line arguments and set options.

static void
parse_args (int argc, ACE_TCHAR *argv[])
{
  ACE_Get_Opt get_opt (argc, argv, ACE_TEXT("dci:"));

  int c;

  while ((c = get_opt ()) != -1)
    {
      switch (c)
        {
        case 'd':
          close_pipe = 0;
          break;
        case 'c':
          child_process = 1;
          break;
        case 'i':
          iterations = ACE_OS::atoi (get_opt.opt_arg ());
          break;
        default:
          print_usage_and_die ();
          break;
        }
    }
}

static void
test_constructors ()
{
  ACE_Pipe closed;
  ACE_TEST_ASSERT (closed.read_handle () == ACE_INVALID_HANDLE);
  ACE_TEST_ASSERT (closed.write_handle () == ACE_INVALID_HANDLE);
  ACE_HANDLE handles[2] {ACE_INVALID_HANDLE, ACE_INVALID_HANDLE};
  ACE_Pipe pipe (handles);
  ACE_TEST_ASSERT (handles[0] != ACE_INVALID_HANDLE && handles[1] != ACE_INVALID_HANDLE);
  ACE_Pipe const borrowed (handles[0], handles[1]);
  ACE_TEST_ASSERT (borrowed.read_handle () == pipe.read_handle ());
  ACE_TEST_ASSERT (borrowed.write_handle () == pipe.write_handle ());
  ACE_TEST_ASSERT (pipe.close () == 0);
}

#if !defined (ACE_LACKS_VA_FUNCTIONS)
#if defined (ACE_HAS_ALLOC_HOOKS)
class Pipe_Test_Allocator : public ACE_New_Allocator
{
public:
  void free (void *ptr) override
  {
    ACE_New_Allocator::free (ptr);
    ++this->frees;
    errno = 0;
  }

  unsigned frees {};
};
#endif

static void
test_variadic_send_failure ()
{
  ACE_Pipe closed;
  char byte {};
  iovec buffers[17] {};
  for (iovec &buffer : buffers)
    {
      buffer.iov_base = &byte;
      buffer.iov_len = 1;
    }
  ACE_TEST_ASSERT (closed.sendv (buffers, 17) == -1);
  int const expected_errno = errno;

#if defined (ACE_HAS_ALLOC_HOOKS)
  Pipe_Test_Allocator allocator;
  ACE_Allocator *const previous = ACE_Allocator::instance (&allocator);
#endif
  ssize_t const result = closed.send (34, &byte, 1, &byte, 1, &byte, 1, &byte, 1,
                                      &byte, 1, &byte, 1, &byte, 1, &byte, 1,
                                      &byte, 1, &byte, 1, &byte, 1, &byte, 1,
                                      &byte, 1, &byte, 1, &byte, 1, &byte, 1, &byte, 1);
  int const error = errno;
#if defined (ACE_HAS_ALLOC_HOOKS)
  ACE_Allocator::instance (previous);
  ACE_TEST_ASSERT (allocator.frees == 1);
#endif
  ACE_TEST_ASSERT (result == -1 && error == expected_errno);
}
#endif

static void
test_recvv_n ()
{
  ACE_Pipe pipe;
  ACE_TEST_ASSERT (pipe.open () == 0);
#if !defined (ACE_LACKS_VA_FUNCTIONS)
  test_variadic_send_failure ();
  char left[] = "ab";
  char right[] = "cde";
  char word[5] {};
  ACE_TEST_ASSERT (pipe.send (4, left, 2, right, 3) == 5);
  ACE_TEST_ASSERT (pipe.recv (4, word, 1, word + 1, 4) == 5);
  ACE_TEST_ASSERT (std::memcmp (word, "abcde", 5) == 0);
  ACE_TEST_ASSERT (pipe.send ((std::numeric_limits<size_t>::max) ()) == -1 && errno == EINVAL);
#endif
  char first[2] {};
  char second[3] {};
  iovec buffers[2] {};
  buffers[0].iov_base = first;
  buffers[0].iov_len = sizeof first;
  buffers[1].iov_base = second;
  buffers[1].iov_len = sizeof second;
  ACE_TEST_ASSERT (pipe.send_n ("abcde", 5) == 5);
  ACE_TEST_ASSERT (pipe.recvv_n (buffers, 2) == 5);
  ACE_TEST_ASSERT (std::memcmp (first, "ab", 2) == 0);
  ACE_TEST_ASSERT (std::memcmp (second, "cde", 3) == 0);

#if !defined (ACE_LACKS_LISTEN) || !defined (ACE_LACKS_SOCKETPAIR) || defined (ACE_HAS_STREAM_PIPES)
  // Stream pipes report EOF when the writer closes partway through a read.
  iovec partial {};
  partial.iov_base = first;
  partial.iov_len = sizeof first;
  ACE_TEST_ASSERT (pipe.send_n ("x", 1) == 1);
  ACE_TEST_ASSERT (pipe.close_write () == 0);
  ACE_TEST_ASSERT (pipe.recvv_n (&partial, 1) == 0);
  ACE_TEST_ASSERT (first[0] == 'x');
#endif
  ACE_TEST_ASSERT (pipe.close () == 0);
}

#ifdef ACE_HAS_PROCESS_SPAWN
static void
open_pipe (ACE_Pipe &pipe,
      char const *name)
{
  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("opening %C\n"), name));
  int result = pipe.open ();

  ACE_TEST_ASSERT (result != -1);
  result = pipe.read_handle () != ACE_INVALID_HANDLE
    && pipe.write_handle () != ACE_INVALID_HANDLE;
  ACE_TEST_ASSERT (result == 1);

  if (close_pipe)
  {
    pipe.close ();
  }
}
#endif

int
run_main (int argc, ACE_TCHAR *argv[])
{
  parse_args (argc, argv);

#ifndef ACE_HAS_PROCESS_SPAWN
  ACE_START_TEST (ACE_TEXT ("Pipe_Test"));
  test_constructors ();
  test_recvv_n ();
  ACE_END_TEST;
#else

  if (child_process)
    {
      ACE_APPEND_LOG (ACE_TEXT("Pipe_Test-children"));
      ACE_Pipe a, b, c, d, e;

      open_pipe (a, "a");
      open_pipe (b, "b");
      open_pipe (c, "c");
      open_pipe (d, "d");
      open_pipe (e, "e");

      ACE_END_LOG;
    }
  else
    {
      ACE_START_TEST (ACE_TEXT("Pipe_Test"));
      test_constructors ();
      test_recvv_n ();
      ACE_INIT_LOG (ACE_TEXT("Pipe_Test-children"));

      ACE_Process_Options options;
      ACE_TCHAR const *const child_args[] = {
        argc > 0 ? argv[0] : ACE_TEXT ("Pipe_Test"), ACE_TEXT ("-c"),
        close_pipe ? nullptr : ACE_TEXT ("-d"), nullptr
      };
      if (options.command_line (child_args) != 0)
        {
          ACE_END_TEST;
          return 1;
        }

      for (int i = 0; i < ::iterations; ++i)
        {
          ACE_Process server;

          if (server.spawn (options) == -1)
            {
              ACE_ERROR_RETURN ((LM_ERROR,
                                 ACE_TEXT ("%p\n"),
                                 ACE_TEXT ("spawn failed")),
                                -1);
            }
          else
            {
              ACE_DEBUG ((LM_DEBUG,
                          ACE_TEXT ("Server forked with pid = %d.\n"),
                          server.getpid ()));
            }

          ACE_exitcode status {};
          pid_t waited;
          do
            {
              waited = server.wait (&status);
            }
          while (waited == -1 && errno == EINTR);

          if (waited == -1)
            {
              ACE_ERROR ((LM_ERROR, ACE_TEXT ("%p\n"), ACE_TEXT ("wait")));
              ACE_END_TEST;
              return 1;
            }

          if (!WIFEXITED (status))
            {
              ACE_ERROR ((LM_ERROR, ACE_TEXT ("Child %d terminated abnormally\n"), server.getpid ()));
              ACE_END_TEST;
              return 1;
            }

          if (WEXITSTATUS (status) != 0)
            {
              ACE_ERROR ((LM_ERROR, ACE_TEXT ("Child %d exited with status %d\n"),
                          server.getpid (), WEXITSTATUS (status)));
              ACE_END_TEST;
              return WEXITSTATUS (status);
            }

          ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Server %d finished\n"),
                      server.getpid ()));
        }
      ACE_END_TEST;
    }
#endif // ACE_HAS_PROCESS_SPAWN
  return 0;
}
