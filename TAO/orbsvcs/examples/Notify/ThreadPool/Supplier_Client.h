/**
 *  @file Supplier_Client.h
 *  @author Pradeep Gore <pradeep@oomworks.com>
 */

#ifndef TAO_Notify_SUPPLIER_CLIENT_H
#define TAO_Notify_SUPPLIER_CLIENT_H
#include /**/ "ace/pre.h"

#include "ORB_Objects.h"
#include "ace/Task.h"
#include "ace/SString.h"

class TAO_Notify_ThreadPool_Supplier;

/**
 * @class TAO_Notify_ThreadPool_Supplier_Client
 *
 * @brief Supplier Client
 */
class TAO_Notify_ThreadPool_Supplier_Client : public ACE_Task_Base
{
public:
  TAO_Notify_ThreadPool_Supplier_Client (TAO_Notify_ORB_Objects& orb_objects);
  ~TAO_Notify_ThreadPool_Supplier_Client () override;
  TAO_Notify_ThreadPool_Supplier_Client (TAO_Notify_ThreadPool_Supplier_Client const&) = delete;
  TAO_Notify_ThreadPool_Supplier_Client (TAO_Notify_ThreadPool_Supplier_Client&&) = delete;
  TAO_Notify_ThreadPool_Supplier_Client& operator= (TAO_Notify_ThreadPool_Supplier_Client const&) = delete;
  TAO_Notify_ThreadPool_Supplier_Client& operator= (TAO_Notify_ThreadPool_Supplier_Client&&) = delete;

  /// Init
  void _init ();

  /// Run
  void run ();

  /// Parse Args
  int parse_args (int argc, ACE_TCHAR *argv[]);

  /// The thread entry point.
  int svc () override;

protected:
  /// Create an EC
  CosNotifyChannelAdmin::EventChannel_ptr create_ec ();

  /// Write ior to file.
  void write_ior ();

  /// ORB Objects.
  TAO_Notify_ORB_Objects orb_objects_;

  /// The POA retains ownership of this servant after implicit activation.
  TAO_Notify_ThreadPool_Supplier* supplier_ {};

  /// The Number of consumers that we expect to send an event to.
  int consumer_count_;

  /// Name of the file to write the supplier ior to.
  ACE_TString ior_file_name_;

  /// Number of threads at the EC
  int ec_thread_count_;

  /// Number of Therads at the ProxyConsumer.
  int proxy_consumer_thread_count_;

  // Max events to send.
  int max_events_;
};

#include /**/ "ace/post.h"
#endif /* TAO_Notify_SUPPLIER_CLIENT_H */
