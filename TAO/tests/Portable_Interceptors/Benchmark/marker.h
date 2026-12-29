#include "ace/High_Res_Timer.h"
#include "ace/Sched_Params.h"
#include "ace/Stats.h"
#include "ace/Throughput_Stats.h"

class Marker
{
 public:
  Marker &operator= (Marker const &) = delete;
  Marker &operator= (Marker &&) = delete;
  void accumulate_into (ACE_Throughput_Stats &throughput,
                        int which_method) const;
  // Accumulate the throughput statistics into <throughput>

  void dump_stats (ACE_TCHAR const *msg, ACE_High_Res_Timer::global_scale_factor_type gsf, int which_method);
  // Print stats

  /// Get a sample.
  void sample (ACE_hrtime_t throughput_diff,
               ACE_hrtime_t latency_diff,
               int which_method);
  // get the sample.

 private:
  /// Per-thread throughput statistics for the ready method.
  ACE_Throughput_Stats throughput_method_ready_;
  /// Per-thread throughput statistics for the authenticate method.
  ACE_Throughput_Stats throughput_method_authenticate_;
  /// Per-thread throughput statistics for the update_records method.
  ACE_Throughput_Stats throughput_method_update_records_;
};
