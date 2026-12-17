#ifndef ACE_BASELINE_TEST_H
#define ACE_BASELINE_TEST_H

#include "Synch_Lib/Benchmark_Base.h"

#if defined (ACE_HAS_THREADS)

#include "ace/Profile_Timer.h"
#include "ace/svc_export.h"
#include "ace/Barrier.h"

const unsigned long DEFAULT_ITERATIONS = 1000000;

/// Base class for baseline performance tests.
class ACE_Svc_Export Baseline_Test_Base : public Benchmark_Base
{
public:
  Baseline_Test_Base (Baseline_Test_Base const &) = delete;
  Baseline_Test_Base (Baseline_Test_Base &&) = delete;
  Baseline_Test_Base &operator= (Baseline_Test_Base const &) = delete;
  Baseline_Test_Base &operator= (Baseline_Test_Base &&) = delete;
  enum {
    TEST_LOCK,
    TEST_READLOCK,
    TEST_WRITELOCK
  };

  /// Initializes the baseline test.
  int init (int argc, ACE_TCHAR *argv[]) override;
  // Standard initializing method for Baseline Test.

  /// Parses arguments from the service configuration.
  int parse_args (int argc, ACE_TCHAR *argv[]);

  /// Acquires the lock type selected for the test.
  virtual int acquire () = 0;
  /// Releases the lock type selected for the test.
  virtual int release () = 0;
  // These two method are used to test try_acquire performance.

  /// Runs the acquire/release performance test.
  virtual int test_acquire_release () = 0;
  /// Runs the try-lock performance test.
  virtual int test_try_lock () = 0;

  virtual int yield_method ();
  // Query the yield method used.

  virtual void yield ();
  // Yield to other thread.

  size_t iteration ();
  // Access methods.

protected:
  Baseline_Test_Base ();

  int yield_method_;
  // Should we your thr_yield or sleep (0).

  size_t iteration_;
  // Total number of operations.  <iterations_>

  int what_;
  // What test should be performed?
};

/// Holds global settings for the baseline test.
class ACE_Svc_Export Baseline_Test_Options
{
public:
  friend class Baseline_Test;

  enum
  {
    USE_SLEEP_ZERO,
    USE_THR_YIELD
  };

  Baseline_Test_Options ();
  Baseline_Test_Options (Baseline_Test_Options const &) = delete;
  Baseline_Test_Options (Baseline_Test_Options &&) = delete;
  Baseline_Test_Options &operator= (Baseline_Test_Options const &) = delete;
  Baseline_Test_Options &operator= (Baseline_Test_Options &&) = delete;
  // ctor.

  int parse_args (int argc, ACE_TCHAR *argv[]);
  // Parse and set the Baseline_Test options and flags.

  int reset_params (size_t iteration, int yield);
  // Reset test parameters for next round.

  int test_try_lock ();
  // Return test configuration.

  /// Starts and stops timing each increment operation.
  void start_inc_timer ();
  void stop_inc_timer ();

  int inc_loop_counter ();
  // Returns

  size_t current_iteration ();
  // Return <iteration_>.

  /// Prints the measured results.
  void print_result ();

private:
  int test_try_lock_;
  // A flag indicates whether we are testing try_lock or lock and
  // release.

  int verbose_;
  // Print out the result in verbose mode.

  int current_yield_method_;
  // yield or sleep.

  /// Number of iterations completed in the current round.
  size_t current_iteration_ {};
  // Number of iteration.

  size_t total_iteration_;
  // Total number of target iteration.

  /// Measures elapsed time for the current run.
  ACE_High_Res_Timer timer;
};

extern Baseline_Test_Options baseline_options;

class ACE_Svc_Export Baseline_Test : public Benchmark_Method_Base
{
public:
  Baseline_Test ();
  Baseline_Test (Baseline_Test const &) = delete;
  Baseline_Test (Baseline_Test &&) = delete;
  Baseline_Test &operator= (Baseline_Test const &) = delete;
  Baseline_Test &operator= (Baseline_Test &&) = delete;
  int init (int argc, ACE_TCHAR *argv[]) override;
  int pre_run_test (Benchmark_Base *bp) override;
  int run_test () override;
  int post_run_test () override;
  int valid_test_object (Benchmark_Base *) override;

  static void *hold_lock (void * arg);
  // This method runs in a separate thread, and is used to hold the lock while
  // we test the performance of try lock.

private:
  /// The service repository owns the test object; this pointer is non-owning.
  Baseline_Test_Base *current_test_ {};
  ACE_Barrier get_lock_;
  ACE_Barrier let_go_lock_;
};

ACE_SVC_FACTORY_DECLARE (Baseline_Test)

#if defined (__ACE_INLINE__)
#include "Baseline_Test.inl"
#endif /* __ACE_INLINE__ */

#endif  /* ACE_HAS_THREADS */

#endif /* ACE_BASELINE_TEST_H */
