// Reused from: $TAO_ROOT/orbsvcs/examples/RtEC/MCast

#ifndef CONSUMER_H
#define CONSUMER_H

#include "orbsvcs/RtecEventCommS.h"
#include "orbsvcs/RtecEventChannelAdminC.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

/// Simple consumer object that subscribes to one event type.
class Consumer : public POA_RtecEventComm::PushConsumer
{
public:
  Consumer ();
  Consumer (Consumer const&) = delete;
  Consumer (Consumer&&) = delete;
  Consumer& operator= (Consumer const&) = delete;
  Consumer& operator= (Consumer&&) = delete;
  // Constructor

  /// Connects to the Event Channel.
  void connect (RtecEventChannelAdmin::ConsumerAdmin_ptr consumer_admin);

  /// Disconnects from the Event Channel.
  void disconnect ();
  // Disconnect from the event channel

  // = The RtecEventComm::PushConsumer methods

  /// Receives events and disconnect notifications from the Event Channel.
  void push (RtecEventComm::EventSet const& events) override;
  void disconnect_push_consumer () override;

private:
  CORBA::ULong event_count_;
  // Keep track of the number of events received.

  /// Proxy used to communicate with the Event Channel.
  RtecEventChannelAdmin::ProxyPushSupplier_var proxy_;
};

#endif /* CONSUMER_H */
