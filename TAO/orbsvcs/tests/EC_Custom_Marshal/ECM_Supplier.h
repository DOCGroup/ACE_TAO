/**
 * @file ECM_Supplier.h
 * @brief Supplier driver for the custom marshaling event-channel test.
 */

#ifndef ECM_SUPPLIER_H
#define ECM_SUPPLIER_H

#include "ace/Task.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/Channel_Clients_T.h"

class ECMS_Driver;

/// Sends custom-marshaled event payloads through the event channel.
class Test_Supplier : public ACE_Task<ACE_SYNCH>
{
public:
  Test_Supplier (ECMS_Driver *driver);
  Test_Supplier (Test_Supplier const&) = delete;
  Test_Supplier (Test_Supplier&&) = delete;
  Test_Supplier& operator= (Test_Supplier const&) = delete;
  Test_Supplier& operator= (Test_Supplier&&) = delete;

  /// Run the supplier task in its worker thread.
  int svc () override;

  /// Connect the supplier servant to the event channel.
  void connect (char const* name,
                int event_a,
                int event_b,
                RtecEventChannelAdmin::EventChannel_ptr ec);
  /// Disconnect the supplier from the event channel.
  void disconnect ();

  /// Handle disconnection forwarded by the supplier adapter.
  void disconnect_push_supplier ();

  /// Return this supplier's event source ID.
  RtecEventComm::EventSourceID supplier_id () const;

  /// Return the proxy used to send events to the event channel.
  RtecEventChannelAdmin::ProxyPushConsumer_ptr consumer_proxy ();
  // We talk to the EC (as a supplier) using this proxy, no duplicates
  // are done here...

private:
  ECMS_Driver *driver_;
  // Class we forward to.

  void *cookie_;
  // The test provide us a cookie so we can give back our identity.

  RtecEventComm::EventSourceID supplier_id_ {};
  // We generate an id based on the name....

  RtecEventChannelAdmin::ProxyPushConsumer_var consumer_proxy_;
  // We talk to the EC (as a supplier) using this proxy.

  ACE_PushSupplier_Adapter<Test_Supplier> supplier_;
  // We also connect to the EC as a consumer so we can receive the
  // timeout events.
};

/// Coordinates supplier tasks and custom event payload construction.
class ECMS_Driver
{
public:
  ECMS_Driver ();
  ECMS_Driver (ECMS_Driver const&) = delete;
  ECMS_Driver (ECMS_Driver&&) = delete;
  ECMS_Driver& operator= (ECMS_Driver const&) = delete;
  ECMS_Driver& operator= (ECMS_Driver&&) = delete;

  // Maximum number of suppliers.
  static constexpr int MAX_SUPPLIERS = 16;

  /// Parse options and run the supplier test.
  int run (int argc, ACE_TCHAR* argv[]);
  // Execute the test.

  int supplier_task (Test_Supplier *supplier,
                     void *supplier_cookie);
  // This method is run by the supplier task.

  void push_supplier (void* supplier_cookie,
                      RtecEventChannelAdmin::ProxyPushConsumer_ptr consumer,
                      RtecEventComm::EventSet const &events);
  // Callback method for suppliers, we push for them to their
  // consumers and take statistics on the way.
  // It is possible that we ignore the <consumer> parameter when
  // testing the short-circuit case.

private:
  /// Parse supplier-specific command-line options.
  int parse_args (int argc, ACE_TCHAR* argv[]);
  /// Connect and disconnect all configured suppliers.
  void connect_suppliers (RtecEventChannelAdmin::EventChannel_ptr local_ec);
  void disconnect_suppliers ();
  /// Start event generation for all suppliers.
  void activate_suppliers ();
  // Activate the suppliers, i.e. they start generating events.

private:
  Test_Supplier* suppliers_[ECMS_Driver::MAX_SUPPLIERS];
  // The suppliers array.

  int n_suppliers_ {};
  // The number of suppliers.

  int event_count_ {};
  // How many messages we will send in each suppliers.

  int event_period_ {};
  // The time between each event generation, in microseconds.

  int event_size_ {};
  // The event size (number of elements in the payload).

  int event_a_ {};
  int event_b_ {};
  // We send two types of events, with different contents.

  ACE_TCHAR const* pid_file_name_ {};
  // The name of a file where the process stores its pid
};

#endif /* ECM_SUPPLIER_H */
