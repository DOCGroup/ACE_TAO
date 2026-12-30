#ifndef _OPTIONS
#define _OPTIONS

#include "ace/os_include/os_stddef.h"
#include "ace/os_include/os_limits.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

/// Options singleton.
class Options
{
public:
  Options (Options const &) = delete;
  Options (Options &&) = delete;
  Options &operator= (Options const &) = delete;
  Options &operator= (Options &&) = delete;
  /// Returns the singleton.
  static Options *instance ();

  /// Parses the command-line arguments.
  void parse_args (int argc, ACE_TCHAR *argv[]);
  // Parse the arguments.

  // = Accessor methods.
  char const *program_name () const;
  char const *slave_name () const;
  bool debug () const;
  bool exec_slave () const;
  size_t iteration_count () const;
  bool use_sbrk () const;
  bool use_shmem () const;
  size_t max_msg_size () const;
  size_t spawn_count () const;
  bool spawn_threads () const;
  bool use_mmap () const;
  bool child () const;

private:
  Options ();
  // Ensure Singleton.

  static Options *instance_;
  // Singleton.

  /// Prints usage information and exits.
  void print_usage_and_die ();

  char program_name_[MAXPATHLEN];
  // Name of the program.

  char slave_name_[MAXPATHLEN];
  // Name of slave process.

  int debug_;
  // Flag to indicate if we are debugging.

  int exec_slave_;
  // Flag to indicate if we should exec after forking.

  size_t iteration_count_;
  // Number of iterations to call malloc_recurse().

  int use_sbrk_;
  // Should we use sbrk(2)?

  int use_shmem_;
  // Should we use Shared Memory?

  size_t max_msg_size_;
  // Maximum number of bytes to malloc.

  size_t spawn_count_;
  // Number of threads.

  int spawn_threads_;
  // Spawn threads vs. processes.

  int use_mmap_;
  // Use mmap() as the backing store.

  int child_;
  // We're a child process.
};

#endif /* _OPTIONS */
