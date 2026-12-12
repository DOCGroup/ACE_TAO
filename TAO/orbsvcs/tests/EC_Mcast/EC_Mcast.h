// -*- C++ -*-

/// @file EC_Mcast.h
/// Test communication between UDP Event Channels using multicast.
///
/// The test reads a configuration file describing the events received by
/// each federation. Each process is given its local federations on the
/// command line and creates one supplier for each federation.
///
/// @par How it works
/// A UDP sender for each remote federation sends events by multicast as a
/// PushConsumer. A UDP receiver for each local federation joins the relevant
/// multicast groups and pushes received events as a PushSupplier. Multicast
/// avoids sending multiple copies when a federation has multiple processes.
///
/// Local subscription changes could be used to join or leave multicast
/// groups. Demonstrating this would require periodically reconfiguring the
/// subscription list.
///
/// @todo The test currently needs advance knowledge of remote consumer
/// interests. It could instead observe changes to remote Event Channel
/// subscriptions and update its local consumer subscriptions.

#ifndef EC_MCAST_H
#define EC_MCAST_H

#include "ace/SString.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/High_Res_Timer.h"
#include "orbsvcs/RtecEventChannelAdminC.h"
#include "orbsvcs/RtecEventCommS.h"
#include "orbsvcs/Channel_Clients_T.h"
#include "orbsvcs/Event/ECG_UDP_Sender.h"
#include "orbsvcs/Event/EC_UDP_Admin.h"
#include "orbsvcs/Event/ECG_Mcast_EH.h"
#include "orbsvcs/Event/ECG_UDP_Out_Endpoint.h"
#include "orbsvcs/Event/ECG_UDP_Receiver.h"
#include "orbsvcs/Event/ECG_UDP_Sender.h"

class ECM_Driver;

class ECM_Federation
{
  // = DESCRIPTION
  //   The test reads a configuration file where it obtains the data
  //   about each "federation". A federation is some application,
  //   distributed over several processes.  The potential set of
  //   publications and the potential set of subscriptions is known
  //   beforehand, but the actual publications (or subscriptions) may
  //   change dynamically.
  //   As stated above the federation may be present in more than one
  //   process, but also a process may participate in more than one
  //   federation.
  //
public:
  ECM_Federation (char* name,
                  CORBA::UShort mcast_port,
                  int supplier_types,
                  char** supplier_names,
                  int consumer_types,
                  char** consumer_names);
  // Constructor, it assumes ownership of the buffers, strings must be
  // allocated using CORBA::string_alloc(), buffers using operator new.

  ~ECM_Federation ();
  // Dtor

  const char* name () const;
  // The name of the federation....

  CORBA::UShort mcast_port () const;
  // The port used by this federation to receive mcast messages.

  int supplier_types () const;
  // The number of different event types published by this federation.

  const char* supplier_name (CORBA::ULong i) const;
  // The name (mcast addr in A.B.C.D format) of the event type <i>

  CORBA::ULong supplier_ipaddr (CORBA::ULong i) const;
  // The ipaddr (in host byte order) of the event type <i>

  int consumer_types () const;
  // The number of different event types consumed by this federation.

  const char* consumer_name (CORBA::ULong i) const;
  // The name (mcast addr in A.B.C.D format) of the event type <i>

  CORBA::ULong consumer_ipaddr (CORBA::ULong i) const;
  // The ipaddr (in host byte order) of the event type <i>

  void open (TAO_ECG_UDP_Out_Endpoint *endoint,
             RtecEventChannelAdmin::EventChannel_ptr ec);

  /// Closes the UDP sender and disconnects it from the Event Channel.
  void close ();
  // Close the UDP sender, disconnect from the EC

  int sender_local_addr (ACE_INET_Addr& addr);

  /// Returns the address server that maps event headers (type, source) to
  /// UDP addresses (IP address, port).
  RtecUDPAdmin::AddrServer_ptr addr_server ();
  // This address server can be used to convert event headers
  // (type,source) to UDP addresses (ipaddr,port)

private:
  char* name_;
  CORBA::UShort mcast_port_;

  int supplier_types_;
  char** supplier_names_;
  CORBA::ULong* supplier_ipaddr_;

  int consumer_types_;
  char** consumer_names_;
  CORBA::ULong* consumer_ipaddr_;

  PortableServer::Servant_var<TAO_ECG_UDP_Sender> sender_;

  /// Resolves event headers (type, source) to UDP addresses (IP address,
  /// port).
  TAO_EC_Simple_AddrServer addr_server_;
  // Resolve event headers (type,source) to UDP addresses
  // (ipaddr,port)
};

class ECM_Local_Federation;

class ECM_Supplier : public POA_RtecEventComm::PushSupplier
{
  //
  // = TITLE
  //   Helper class to simulate an application acting as an event
  //   supplier.
  //
  // = DESCRIPTION
  //   This class connects as a consumer for timeouts in the EC. On
  //   every timeout it delegates on the ECM_Local_Federation class,
  //   usually this results in some reconfiguration and/or some events
  //   sent.
  //
public:
  ECM_Supplier (ECM_Local_Federation* federation);

  void open (const char* name,
             RtecEventChannelAdmin::EventChannel_ptr event_channel);

  /// Disconnects from the Event Channel.
  void close ();

  /// Connects as a consumer to start receiving events.
  void activate (RtecEventChannelAdmin::EventChannel_ptr event_channel,
                 RtecEventComm::Time interval);

  /// Returns the supplier ID.
  RtecEventComm::EventSourceID supplier_id () const;

  /// Handles callbacks for the consumer role.
  void push (const RtecEventComm::EventSet& events);
  void disconnect_push_consumer ();

  /// Receives disconnect callbacks for the supplier role.
  void disconnect_push_supplier () override;

private:
  ECM_Local_Federation* federation_;

  /// ID generated from the supplier name.
  RtecEventComm::EventSourceID supplier_id_;

  /// Proxy used to supply events to the Event Channel.
  RtecEventChannelAdmin::ProxyPushConsumer_var consumer_proxy_;

  /// Consumer adapter used to receive Event Channel timeout events.
  ACE_PushConsumer_Adapter<ECM_Supplier> consumer_;

  /// Proxy used to receive events from the Event Channel.
  RtecEventChannelAdmin::ProxyPushSupplier_var supplier_proxy_;
};

class ECM_Consumer : public POA_RtecEventComm::PushConsumer
{
  //
  // = TITLE
  //   Helper class to simulate an application acting as an event
  //   consumer.
  //
  // = DESCRIPTION
  //   This class connects as an event consumer to the EC.  The events
  //   are actually handled by the ECM_Local_Federation.
public:
  ECM_Consumer (ECM_Local_Federation* federation);

  void open (const char* name,
             RtecEventChannelAdmin::EventChannel_ptr event_channel,
             unsigned int *seed);

  /// Disconnects from the Event Channel.
  void close ();

  void connect (unsigned int *seed);
  /// Disconnects from the supplier without closing or forgetting it.
  void disconnect ();

  /// Receives callbacks for the PushConsumer role.
  void push (RtecEventComm::EventSet const &events) override;
  void disconnect_push_consumer () override;

private:
  ECM_Local_Federation* federation_;

  /// Proxy used to receive events from the Event Channel.
  RtecEventChannelAdmin::ProxyPushSupplier_var supplier_proxy_;

  /// Consumer admin used to connect to the Event Channel.
  RtecEventChannelAdmin::ConsumerAdmin_var consumer_admin_;
};

/// Represents a federation running in this process.
class ECM_Local_Federation
{
  // = DESCRIPTION
  //   This class is used to represent a federation that is actually
  //   running in this process.
  //
public:
  ECM_Local_Federation (ECM_Federation *federation,
                        ECM_Driver *driver);
  // Constructor.
  ~ECM_Local_Federation ();
  // Destructor

  void open (int event_count,
             RtecEventChannelAdmin::EventChannel_ptr event_channel);

  /// Disconnects the supplier and consumer from the Event Channel.
  void close ();

  /// Activates the supplier.
  void activate (RtecEventChannelAdmin::EventChannel_ptr event_channel,
                 RtecEventComm::Time interval);

  /// Called when the supplier is ready to send another event.
  void supplier_timeout (RtecEventComm::PushConsumer_ptr consumer);

  /// Called when the consumer receives an event.
  void consumer_push (ACE_hrtime_t arrival,
                      const RtecEventComm::EventSet& event);

  /// Returns the federation description.
  const ECM_Federation *federation () const;

  /// Connects the UDP receiver to the Event Channel.
  void open_receiver (RtecEventChannelAdmin::EventChannel_ptr ec,
                      TAO_ECG_Refcounted_Endpoint ignore_from);

  /// Closes the UDP receiver and disconnects it from the Event Channel.
  void close_receiver ();

  /// Reports the results to the user.
  void dump_results () const;
  // Report the results back to the user...

  void subscribed_bit (int i, CORBA::Boolean x);
  CORBA::Boolean subscribed_bit (int i) const;
  // Set&Get the subscribed bit; this defines the subset of events
  // that we actually publish.

  // = Delegate on the federation description
  const char* name () const;
  CORBA::UShort mcast_port () const;
  int supplier_types () const;
  const char* supplier_name (CORBA::ULong i) const;
  CORBA::ULong supplier_ipaddr (CORBA::ULong i) const;
  int consumer_types () const;
  const char* consumer_name (CORBA::ULong i) const;
  CORBA::ULong consumer_ipaddr (CORBA::ULong i) const;

private:
  ECM_Federation *federation_;
  // The description of the events we send and receive.

  ECM_Driver *driver_;

  /// Supplier and consumer helpers that forward events to the federation.
  ECM_Consumer consumer_;
  ECM_Supplier supplier_;

  /// @name Collected statistics
  /// @{

  /// Number of messages received.
  CORBA::ULong recv_count_;

  /// Number of received messages that were not properly filtered.
  CORBA::ULong unfiltered_count_;

  /// Number of received messages not destined for this federation.
  CORBA::ULong invalid_count_;

  /// Number of messages sent.
  CORBA::ULong send_count_;
  /// @}

  /// Number of messages to send before stopping the simulation.
  int event_count_;
  // How many messages will we send before stop the simulation.

  ACE_Time_Value last_publication_change_;
  // The last time we changed our publication list, we don't change it
  // too often.

  ACE_Time_Value last_subscription_change_;
  // The last time we changed our publication, so we don't change too
  // often.

  PortableServer::Servant_var<TAO_ECG_UDP_Receiver> receiver_;
  // This object reads the events and pushes them into the EC. Notice
  // that it can receive events from multiple Event Handlers.

  TAO_ECG_Mcast_EH* mcast_eh_;
  // The event handler, it receives callbacks from the reactor
  // whenever an event is available in some of the multicast groups,
  // it then forwards to the <mcast_recv_> object for processing and
  // dispatching of the event.
  // @@ TODO Eventually we may need several of this objects to handle
  // OS limitations on the number of multicast groups per socket.

  unsigned int seed_;
  // The seed for a random number generator.

  CORBA::ULong subscription_change_period_;
  // The (average) period between subscription changes, in usecs

  CORBA::ULong publication_change_period_;
  // The (average) period between publication changes, in usecs

  CORBA::Boolean* subscription_subset_;
  // The events we are actually subscribed to.
};

class ECM_Driver
{
  //
  // = TITLE
  //   Demonstrate the use of the UDP Gateways.
  //
  // = DESCRIPTION
  //   This class is design to exercise several features of the UDP
  //   Gateways and its companion classes.
  //   We create a set of processes, each running one EC, with
  //   multiple consumers and suppliers colocated with the EC.
  //   The ECs communicate among themselves using multicast.
  //   The test thus show how to use multicast, change the local
  //   ECG_UDP_Receiver and ECG_UDP_Sender QoS specifications
  //   dynamically, how to economically use the OS resources to
  //   receive and send multicast messages, etc.
  //
public:
  ECM_Driver ();

  enum {
    MAX_EVENTS = 1024,

    /// Maximum number of federations running on one process.
    MAX_LOCAL_FEDERATIONS = 16,

    /// Maximum number of federations in the simulation.
    MAX_FEDERATIONS = 128
  };

  /// Runs the test and reads its configuration files.
  int run (int argc, ACE_TCHAR* argv[]);

  /// Called when a federation completes; exits the test when all have
  /// finished.
  void federation_has_shutdown (ECM_Local_Federation *federation);

private:
  /// Connects the federations to the Event Channel.
  void open_federations (RtecEventChannelAdmin::EventChannel_ptr ec);

  /// Activates all federations.
  void activate_federations (RtecEventChannelAdmin::EventChannel_ptr ec);

  /// Disconnects federations from the Event Channel and deactivates them.
  void close_federations ();

  /// Connects all senders so they can start multicasting events.
  void open_senders (RtecEventChannelAdmin::EventChannel_ptr ec);

  /// Connects all receivers so they can accept multicast events.
  void open_receivers (RtecEventChannelAdmin::EventChannel_ptr ec);

  /// Closes all senders and cleans up their resources.
  void close_senders ();

  /// Closes all receivers and cleans up their resources.
  void close_receivers ();
  // Close all the receivers to cleanup resources.

  int shutdown ();
  // Called when the main thread.

  int parse_args (int argc, ACE_TCHAR* argv[]);
  // parse the command line arguments

  int parse_config_file ();
  // parse the command line arguments

  int parse_name_list (FILE* file, int n, char** names,
                       const char* error_msg);

  /// Skips blank characters in the file.
  int skip_blanks (FILE* file,
                   const char* error_msg);
  // skip the blanks in the file.

  void dump_results ();
  // Dump the results to the standard output.

private:
  int event_period_;
  // The events are generated using this interval, in microseconds.

  int event_count_;
  // How many events will the suppliers send

  ACE_TCHAR* config_filename_;
  // The name of the file where we read the configuration.

  const ACE_TCHAR* pid_filename_;
  // The name of a file where the process stores its pid

  int local_federations_count_;
  // How many federations are running in this process (or, if you
  // prefer, in how many federations does this process participate).

  ECM_Local_Federation* local_federations_[MAX_LOCAL_FEDERATIONS];
  // The local federations.

  char* local_names_[MAX_LOCAL_FEDERATIONS];
  // The names of the local federations.

  int all_federations_count_;
  // The total number of federations we belong to.

  ECM_Federation* all_federations_[MAX_FEDERATIONS];
  // All the federations.

  ACE_Atomic_Op<TAO_SYNCH_MUTEX,CORBA::ULong> federations_running_;
  // Keep track of how many federations are active so we can shutdown
  // once they are all destroyed.

  ACE_hrtime_t test_start_;
  ACE_hrtime_t test_stop_;
  // Measure the test elapsed time as well as mark the beginning of
  // the frames.

  CORBA::ORB_var orb_;
  // The ORB, so we can shut it down.

  TAO_ECG_UDP_Out_Endpoint endpoint_;
  // This socket is shared by all the federations to send the
  // multicast events.
};

#if defined (__ACE_INLINE__)
#include "EC_Mcast.inl"
#endif /* __ACE_INLINE__ */

#endif /* EC_MCAST_H */
