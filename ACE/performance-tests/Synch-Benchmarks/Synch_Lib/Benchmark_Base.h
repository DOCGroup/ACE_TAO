/* Defines the base class used to dynamically link in the benchmark tests */

#ifndef ACE_BENCHMARK_BASE_H
# define ACE_BENCHMARK_BASE_H

# include "ace/Service_Config.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

# include "ace/Service_Repository.h"
# include "ace/Service_Types.h"
# include "ace/Atomic_Op.h"
# include "export_mac.h"
# include "ace/TSS_T.h"

# if defined (ACE_HAS_THREADS)

#   if defined (ACE_HAS_PTHREADS) || defined (VXWORKS)

using MT_INT = ACE_Atomic_Op<ACE_Thread_Mutex, int>;

/// Provides a thread-specific value to compensate for POSIX Pthreads.
class Thr_ID
  // TITLE
  //   A simple class that provides a thread-specific value in order
  //   to compensate for POSIX Pthreads.
  //
  // DESCRIPTION
  //   Pthreads are too lame to have a sensible scalar values for the
  //   thread id.   Therefore, we have to
  //   emulate this ourselves with this class (gag).
{
public:
  Thr_ID ();
  Thr_ID (Thr_ID const &) = delete;
  Thr_ID (Thr_ID &&) = delete;
  Thr_ID &operator= (Thr_ID const &) = delete;
  Thr_ID &operator= (Thr_ID &&) = delete;
  int thr_id () const;
  void thr_id (int const);

private:
  int thr_id_;
  static MT_INT thread_id_;
};
#   endif /* ACE_HAS_PTHREADS || VXWORKS */

/**
 * Base class for benchmarking objects.
 *
 * Provides RTTI information and common operations supported by benchmark
 * classes.
 */
class SYNCHLIB_Export Benchmark_Base : public ACE_Service_Object
{
public:
  Benchmark_Base (Benchmark_Base const &) = delete;
  Benchmark_Base (Benchmark_Base &&) = delete;
  Benchmark_Base &operator= (Benchmark_Base const &) = delete;
  Benchmark_Base &operator= (Benchmark_Base &&) = delete;
  enum {
    BENCHMARK_BASE,
    METHOD,
    BASELINE,
    PERFORMANCE
  };

  int benchmark_type () const;
  // RTTI information of this module.

  int thr_id () const;
  // Returns our thread id;

protected:
  Benchmark_Base (int const type = BENCHMARK_BASE);
  // Default ctor.

  int benchmark_type_;
  // Store the RTTI info of this module.

#   if defined (ACE_HAS_PTHREADS) || defined (VXWORKS)
  /// Tracks this thread's virtual benchmark identifier.
  ACE_TSS<Thr_ID> id_;
  // Keeps track of our "virtual" thread id...
#   endif /* ACE_HAS_PTHREADS || VXWORKS */
};

/// Identifies and configures a benchmark method.
class SYNCHLIB_Export Benchmark_Method_Base : public Benchmark_Base
{
  // = TITLE
  //     This class identifies itself as Benmarking Method class.
  //     It defines a method as of how the test is setup and measured.
public:
  Benchmark_Method_Base (Benchmark_Method_Base const &) = delete;
  Benchmark_Method_Base (Benchmark_Method_Base &&) = delete;
  Benchmark_Method_Base &operator= (Benchmark_Method_Base const &) = delete;
  Benchmark_Method_Base &operator= (Benchmark_Method_Base &&) = delete;
  int exec (ACE_Service_Repository_Iterator *sri);

  /// Prepares a test before it runs.
  virtual int pre_run_test (Benchmark_Base *bp) = 0;

  /// Runs the test.
  virtual int run_test () = 0;

  /// Cleans up after the test runs.
  virtual int post_run_test () = 0;

  /// Checks whether a benchmark object is valid for this test.
  virtual int valid_test_object (Benchmark_Base *) = 0;

protected:
  Benchmark_Method_Base ();
};

# endif /* ACE_HAS_THREADS */
#endif /* ACE_BENCHMARK_BASE_H */
