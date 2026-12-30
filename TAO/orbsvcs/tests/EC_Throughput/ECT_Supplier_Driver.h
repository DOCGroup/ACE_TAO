/**
 * @file ECT_Supplier_Driver.h
 * @brief Driver for the remote Event Channel throughput supplier.
 */

#ifndef ECT_SUPPLIER_DRIVER_H
#define ECT_SUPPLIER_DRIVER_H

#include "ace/Task.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/High_Res_Timer.h"
#include "orbsvcs/Channel_Clients_T.h"
#include "ECT_Driver.h"
#include "ECT_Supplier.h"

/// Connects suppliers to a remote event channel and generates events.
class ECT_Supplier_Driver : public ECT_Driver
{
public:
  ECT_Supplier_Driver ();
  ~ECT_Supplier_Driver () override;
  ECT_Supplier_Driver (ECT_Supplier_Driver const&) = delete;
  ECT_Supplier_Driver (ECT_Supplier_Driver&&) = delete;
  ECT_Supplier_Driver& operator= (ECT_Supplier_Driver const&) = delete;
  ECT_Supplier_Driver& operator= (ECT_Supplier_Driver&&) = delete;

  void shutdown_consumer (void* consumer_cookie) override;
  // Not used....

  // Maximum number of suppliers.
  static constexpr int MAX_SUPPLIERS {16};

  /// Connect suppliers, generate events, and report throughput.
  int run (int argc, ACE_TCHAR* argv[]);

private:
  /// Parse test-specific command-line options.
  int parse_args (int argc, ACE_TCHAR* argv[]);

  /// Connect and disconnect all configured suppliers.
  void connect_suppliers (RtecScheduler::Scheduler_ptr scheduler,
                          RtecEventChannelAdmin::EventChannel_ptr local_ec);
  void disconnect_suppliers ();

  /// Start all supplier tasks.
  void activate_suppliers ();

  /// Print per-supplier and aggregate throughput results.
  void dump_results ();
  // Dump the results for each supplier.

private:
  Test_Supplier* suppliers_[ECT_Supplier_Driver::MAX_SUPPLIERS];
  // The suppliers array.

  int n_suppliers_;
  // The number of suppliers.

  int burst_count_;
  // How many bursts we will send from each supplier.

  int burst_size_;
  // The number of events

  int event_size_;
  // The size of the payload on each event.

  int burst_pause_;
  // The time between each event burst, in microseconds.

  int type_start_;
  int type_count_;
  // We send two types of events, with different contents.

  ACE_TCHAR const* pid_file_name_;
  // The name of a file where the process stores its pid
};

#endif /* ECT_SUPPLIER_DRIVER_H */
