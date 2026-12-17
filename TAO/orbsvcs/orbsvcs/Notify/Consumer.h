/**
 *  @file Consumer.h
 *  @author Pradeep Gore <pradeep@oomworks.com>
 */

#ifndef TAO_NOTIFY_CONSUMER_H
#define TAO_NOTIFY_CONSUMER_H

#include /**/ "ace/pre.h"

#include "orbsvcs/Notify/notify_serv_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/CosNotifyCommC.h"
#include "orbsvcs/CosNotificationC.h"

#include "orbsvcs/Notify/Peer.h"
#include "orbsvcs/Notify/Event.h"
#include "orbsvcs/Notify/Timer.h"
#include "ace/Event_Handler.h"
#include "ace/Unbounded_Queue.h"

#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Notify_ProxySupplier;
class TAO_Notify_Proxy;
class TAO_Notify_Method_Request_Event_Queueable;
class TAO_Notify_Method_Request_Event;
/**
 * @class TAO_Notify_Consumer
 *
 * @brief Astract Base class for wrapping consumer objects that connect to the EventChannel
 */
class TAO_Notify_Serv_Export TAO_Notify_Consumer
  : public TAO_Notify_Peer
  , public ACE_Event_Handler    // to support timer
{
public:
  /// Status returned from dispatch attempts
  enum DispatchStatus {
    DISPATCH_SUCCESS,
    DISPATCH_RETRY,   // retry this message
    DISPATCH_DISCARD, // discard this message
    DISPATCH_FAIL,    // discard all messages and disconnect consumer
    DISPATCH_FAIL_TIMEOUT // Same as DISPATCH_FAIL, but due to a timeout
  };

public:
using Ptr = TAO_Notify_Refcountable_Guard_T<TAO_Notify_Consumer>;

  explicit TAO_Notify_Consumer (TAO_Notify_ProxySupplier* proxy);
  ~TAO_Notify_Consumer () override;
  TAO_Notify_Consumer (TAO_Notify_Consumer const &) = delete;
  TAO_Notify_Consumer (TAO_Notify_Consumer &&) = delete;
  TAO_Notify_Consumer &operator= (TAO_Notify_Consumer const &) = delete;
  TAO_Notify_Consumer &operator= (TAO_Notify_Consumer &&) = delete;

  /// This method sigantures deliberately match the RefCounting methods required for ESF Proxy
  CORBA::ULong _incr_refcnt ();
  CORBA::ULong _decr_refcnt ();

  /// Access Specific Proxy.
  TAO_Notify_ProxySupplier* proxy_supplier ();

  /// Access Base Proxy.
  TAO_Notify_Proxy* proxy () override;

  /// Dispatch Event to consumer
  void deliver (TAO_Notify_Method_Request_Event * request);

  /// Push @a event to this consumer.
  virtual void push (CORBA::Any const& event) = 0;

  /// Push @a event to this consumer.
  virtual void push (CosNotification::StructuredEvent const& event) = 0;

  /// Push a batch of events to this consumer.
  virtual void push (CosNotification::EventBatch const& event) = 0;

  /// Dispatch the batch of events to the attached consumer
  DispatchStatus dispatch_batch (CosNotification::EventBatch const& batch);

  /// Dispatch the pending events
  void dispatch_pending ();

  /// Is the connection suspended?
  CORBA::Boolean is_suspended ();

  /// Suspend Connection
  void suspend ();

  /// Resume Connection
  void resume ();

  /// Shutdown the consumer
  void shutdown () override;

  /// On reconnect we need to move events from the old consumer
  /// to the new one
  virtual void reconnect_from_consumer (TAO_Notify_Consumer* old_consumer) = 0;

  /// Override, Peer::qos_changed
  void qos_changed (TAO_Notify_QoSProperties const &qos_properties) override;

  /// Take the pending queue from the rhs, cancel it's timer and
  /// schedule our timer.  The caller should have locked the proxy lock
  /// before calling this method.
  void assume_pending_events (TAO_Notify_Consumer& rhs);

  /// Is the connected consumer still around?
  bool is_alive (bool allow_nil_consumer);

  /// Estimate how many events are pending delivery for this consumer
  ///
  /// The estimate does not include events queued at the admin level which
  /// have not been passed to this consumer for delivery yet.
  size_t pending_count ();

protected:
  /// This method is called by the is_alive() method.  It should provide
  /// the connected consumer or nil if there is none.
  virtual CORBA::Object_ptr get_consumer () = 0;

  using Request_Queue = ACE_Unbounded_Queue<TAO_Notify_Method_Request_Event_Queueable *>;

  DispatchStatus dispatch_request (TAO_Notify_Method_Request_Event * request);

// FUZZ: disable check_for_ACE_Guard
  /**
   * \brief Attempt to dispatch event from a queue.
   *
   * Called by dispatch_pending.  Deliver one or more events to the Consumer.
   * If delivery fails, events are left in the queue (or discarded depending
   * on QoS parameters.)
   * Undelivered, undiscarded requests are left at the front of the queue.
   * Overridden in sequence consumer to dispatch as an EventBatch.
   * \return false if delivery failed and the request(s) cannot be discarded.
   */
  virtual bool dispatch_from_queue (
    Request_Queue & requests,
    ACE_Guard <TAO_SYNCH_MUTEX> & ace_mon);
// FUZZ: enable check_for_ACE_Guard

  void enqueue_request(TAO_Notify_Method_Request_Event * request);

  /// Add request to a queue if necessary.
  /// Overridden by sequence consumer to "always" put incoming events into the queue.
  /// @returns true the request has been enqueued; false the request should be handled now.
  virtual bool enqueue_if_necessary(
    TAO_Notify_Method_Request_Event * request);

  // Dispatch updates
  void dispatch_updates_i (CosNotification::EventTypeSeq const& added,
                           CosNotification::EventTypeSeq const& removed) override;

  /// Get the shared Proxy Lock
  TAO_SYNCH_MUTEX* proxy_lock ();

  /// Time of the last push or connection validation.
  ACE_Time_Value last_ping () const;

  /// Record the time of a push or connection validation.
  void last_ping (ACE_Time_Value const &tv);

protected:
  int handle_timeout (ACE_Time_Value const &current_time, void const *act = nullptr) override;

  /// Schedule timer
  void schedule_timer (bool is_error = false);

  /// Cancel timer
  void cancel_timer ();

protected:
  Request_Queue& pending_events();

  /// @name Protected data members
  /// @{
  /// The Proxy that we associate with.
  TAO_Notify_ProxySupplier* proxy_;

  /// Suspended Flag.
  CORBA::Boolean is_suspended_ {};

  /// Interface that accepts offer_changes
  CosNotifyComm::NotifyPublish_var publish_;
  bool have_not_yet_verified_publish_ = true;

  /// The Pacing Interval
  TAO_Notify_Property_Time const & pacing_;

  /// Max. batch size.
  TAO_Notify_Property_Long max_batch_size_;

  /// Timer Id.
  long timer_id_;

  /// The Timer Manager that we use.
  TAO_Notify_Timer::Ptr timer_;

  /// Last time either push an event or validate connection
  /// via _non_exist call. Guarded by last_ping_lock_.
  ACE_Time_Value last_ping_;

  /// Protects last_ping_.
  mutable TAO_SYNCH_MUTEX last_ping_lock_;
  /// @}

private:
  /// Events pending to be delivered.
  std::unique_ptr<Request_Queue> pending_events_;

  CORBA::Object_var rtt_obj_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "orbsvcs/Notify/Consumer.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_NOTIFY_CONSUMER_H */
