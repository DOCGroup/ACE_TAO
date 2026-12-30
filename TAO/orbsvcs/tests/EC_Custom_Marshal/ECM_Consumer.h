/**
 * @file ECM_Consumer.h
 * @brief Consumer driver for the custom marshaling event-channel test.
 */

#ifndef ECM_CONSUMER_H
#define ECM_CONSUMER_H

#include "ace/Task.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/Channel_Clients_T.h"
#include "orbsvcs/RtecEventChannelAdminC.h"
#include "ace/OS_NS_time.h"

class Driver;

/// Receives event payloads and forwards them to the test driver.
class Test_Consumer : public POA_RtecEventComm::PushConsumer
{
public:
  Test_Consumer (Driver* driver, void* cookie);
  Test_Consumer (Test_Consumer const&) = delete;
  Test_Consumer (Test_Consumer&&) = delete;
  Test_Consumer& operator= (Test_Consumer const&) = delete;
  Test_Consumer& operator= (Test_Consumer&&) = delete;

  /// Connect this consumer to the event channel.
  void connect (int event_a,
                int event_b,
                RtecEventChannelAdmin::EventChannel_ptr ec);
  /// Disconnect the consumer from the event channel and deactivate it.
  void disconnect ();

  /// Forward received event batches to the driver.
  void push (RtecEventComm::EventSet const& events) override;
  /// Handle disconnection by the event-channel proxy.
  void disconnect_push_consumer () override;

private:
  Driver* driver_;
  // The main driver for the test.

  void* cookie_;
  // A magic cookie passed by the driver that we pass back in our
  // callbacks.

  RtecEventChannelAdmin::ProxyPushSupplier_var supplier_proxy_;
  // We talk to the EC using this proxy.
};

/// Coordinates consumers and validates received custom-marshaled data.
class Driver
{
public:
  Driver ();
  Driver (Driver const&) = delete;
  Driver (Driver&&) = delete;
  Driver& operator= (Driver const&) = delete;
  Driver& operator= (Driver&&) = delete;

  // Maximum number of consumers.
  static constexpr int MAX_CONSUMERS = 16;

  /// Parse options and run the consumer test.
  int run (int argc, ACE_TCHAR* argv[]);

  void push_consumer (void* consumer_cookie,
                      ACE_hrtime_t arrival,
                      RtecEventComm::EventSet const& events);
  // Callback method for consumers, if any of our consumers has
  // received events it will invoke this method.

private:
  /// Parse consumer-specific command-line options.
  int parse_args (int argc, ACE_TCHAR* argv[]);
  /// Connect and disconnect all configured consumers.
  void connect_consumers (RtecEventChannelAdmin::EventChannel_ptr local_ec);
  void disconnect_consumers ();
  // Connect and disconnect the consumers.

private:
  Test_Consumer* consumers_[Driver::MAX_CONSUMERS];
  // The consumer array.

  int n_consumers_ {};
  // The number of consumers.

  int event_count_ {};
  // How many messages we will send in the suppliers

  int event_a_ {};
  int event_b_ {};
  // We send two types of events, with different contents.

  ACE_TCHAR const* pid_file_name_ {};
  // The name of a file where the process stores its pid

  TAO_SYNCH_MUTEX recv_count_mutex_;
  int recv_count_ {};
  // How many events we have received.
};

#endif /* ECM_CONSUMER_H */
