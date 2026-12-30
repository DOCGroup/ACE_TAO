#ifndef CLIENT_TASK_H
#define CLIENT_TASK_H
#include /**/ "ace/pre.h"

#include "TestC.h"
#include "ace/Task.h"
#include "ace/Basic_Stats.h"
#include "ace/High_Res_Timer.h"

/// Implement the Test::Client_Task interface
class Client_Task : public ACE_Task_Base
{
public:
  Client_Task (ACE_TCHAR const *data_type,
               int size,
               Test::Roundtrip_ptr roundtrip,
               int niterations);
  Client_Task (Client_Task const &) = delete;
  Client_Task (Client_Task &&) = delete;
  Client_Task &operator= (Client_Task const &) = delete;
  Client_Task &operator= (Client_Task &&) = delete;

  /// Add this thread results to the global numbers and print the
  /// per-thread results.
  void accumulate_and_dump (ACE_Basic_Stats &totals,
                            ACE_TCHAR const *msg,
                            ACE_High_Res_Timer::global_scale_factor_type gsf);

  /// The service method
  int svc () override;

private:
  /// Make sure that the current thread has a connection available.
  void validate_connection ();

  /// Some performance test methods
  void test_octet_seq ();
  void test_long_seq ();
  void test_short_seq ();
  void test_char_seq ();
  void test_longlong_seq ();
  void test_double_seq ();

private:
  /// The data type of the sequence load to be tested
  ACE_TCHAR const *data_type_;

  /// The size of the sequence data
  int const size_;

  /// The object reference used for this test
  Test::Roundtrip_var roundtrip_;

  /// The number of iterations
  int const niterations_;

  /// Keep track of the latency (minimum, average, maximum and jitter)
  ACE_Basic_Stats latency_;
};

#include /**/ "ace/post.h"
#endif /* CLIENT_TASK_H */
