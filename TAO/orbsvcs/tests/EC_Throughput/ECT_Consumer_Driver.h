/**
 * @file ECT_Consumer_Driver.h
 * @brief Driver for the remote Event Channel throughput consumer.
 */

#ifndef ECT_CONSUMER_DRIVER_H
#define ECT_CONSUMER_DRIVER_H

#include "ECT_Driver.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ECT_Consumer.h"
#include "orbsvcs/Channel_Clients_T.h"
#include "orbsvcs/RtecEventChannelAdminC.h"
#include "ace/Task.h"
#include "ace/High_Res_Timer.h"

/// Connects consumers to a remote event channel and reports throughput.
class ECT_Consumer_Driver : public ECT_Driver
{
public:
  ECT_Consumer_Driver ();
  ~ECT_Consumer_Driver () override;
  ECT_Consumer_Driver (ECT_Consumer_Driver const&) = delete;
  ECT_Consumer_Driver (ECT_Consumer_Driver&&) = delete;
  ECT_Consumer_Driver& operator= (ECT_Consumer_Driver const&) = delete;
  ECT_Consumer_Driver& operator= (ECT_Consumer_Driver&&) = delete;

  // Maximum number of consumers.
  static constexpr int MAX_CONSUMERS {16};

  /// Connect to the named services, receive events, and print results.
  int run (int argc, ACE_TCHAR* argv[]);

  void shutdown_consumer (void* consumer_cookie) override;
  // Callback method for consumers, each consumer will call this
  // method once it receives all the shutdown events from the
  // suppliers.

private:
  /// Parse test-specific command-line options.
  int parse_args (int argc, ACE_TCHAR* argv[]);

  /// Connect and disconnect all configured consumers.
  void connect_consumers (RtecScheduler::Scheduler_ptr scheduler,
                          RtecEventChannelAdmin::EventChannel_ptr local_ec);
  void disconnect_consumers ();

  /// Print per-consumer and aggregate throughput results.
  void dump_results ();

private:
  Test_Consumer* consumers_[ECT_Consumer_Driver::MAX_CONSUMERS];
  // The consumer array.

  int n_consumers_;
  // The number of consumers.

  int n_suppliers_;
  // How many suppliers are sending events, used for shutdown, each
  // supplier sends a shutdown message after it finishes, the consumer
  // finishes when all the suppliers do.

  int type_start_;
  int type_count_;
  // We receive the events whose type is in the range
  // [type_start,type_start+type_count)

  int stall_length_;
  // How long (in seconds) the consumer will wait after receiving the first event.

  int shutdown_event_channel_;
  // If not zero it will shutdown the event channel upon exit.

  ACE_TCHAR const* pid_file_name_;
  // The name of a file where the process stores its pid

  CORBA::ORB_var orb_ {};
  // A reference to the ORB, to shut it down properly.

  TAO_SYNCH_MUTEX lock_;
  int active_count_ {};
  // How many consumers are still receiving events.
};

#endif /* ECT_CONSUMER_DRIVER_H */
