// -*- C++ -*-

//=============================================================================
/**
 *  @file    DII_Reply_Dispatcher.h
 *
 *  @brief Dispatch the reply appropriately.
 *
 *  @author Alexander Babu Arulanthu <alex@cs.wustl.edu>
 */

#ifndef TAO_DII_REPLY_DISPATCHER_H
#define TAO_DII_REPLY_DISPATCHER_H

#include /**/ "ace/pre.h"

#include "tao/DynamicInterface/dynamicinterface_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/orbconf.h"
#include "tao/Asynch_Reply_Dispatcher_Base.h"
#include "tao/DynamicInterface/Request.h"

#if defined (TAO_HAS_AMI)
#include "tao/Messaging/Messaging.h"
#endif /* TAO_HAS_AMI */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_ORB_Core;
class TAO_Asynch_Timeout_Handler;

/**
 * @class TAO_DII_Deferred_Reply_Dispatcher
 *
 * @brief Reply dispatcher for DII deferred requests.
 */
class TAO_DynamicInterface_Export TAO_DII_Deferred_Reply_Dispatcher
  : public TAO_Asynch_Reply_Dispatcher_Base
{
public:
  /// @a attempt is the attempt of @a req this dispatcher reports to,
  /// see CORBA::Request::start_deferred_attempt().
  TAO_DII_Deferred_Reply_Dispatcher (CORBA::Request_ptr req,
                                     CORBA::ULong attempt,
                                     TAO_ORB_Core *orb_core);

  /// The Reply_Dispatcher methods
  int dispatch_reply (TAO_Pluggable_Reply_Params &param) override;

  void connection_closed () override;

  /// Report a CORBA::TIMEOUT to the request when no reply arrived in
  /// time.
  void reply_timed_out () override;

  /// Schedule a timer that reports a timeout for @a request_id when no
  /// reply arrived within @a max_wait_time. Has to be called after the
  /// dispatcher has been bound to the transport mux strategy.
  long schedule_timer (CORBA::ULong request_id,
                       ACE_Time_Value const &max_wait_time) override;

  /// Complete the request with @a ex when it is still pending, used
  /// when the invocation can't wait for the reply anymore. Releases
  /// the reference of the binding.
  void complete_locally (CORBA::SystemException const &ex);

  /// The invocation retries the request with another dispatcher, a
  /// later callback of this one mustn't complete the request anymore.
  void abandon ();

protected:
  /// Destructor.
  ~TAO_DII_Deferred_Reply_Dispatcher () override;

private:
  TAO_DII_Deferred_Reply_Dispatcher (TAO_DII_Deferred_Reply_Dispatcher const &) = delete;
  TAO_DII_Deferred_Reply_Dispatcher &operator= (TAO_DII_Deferred_Reply_Dispatcher const &) = delete;
  TAO_DII_Deferred_Reply_Dispatcher (TAO_DII_Deferred_Reply_Dispatcher &&) = delete;
  TAO_DII_Deferred_Reply_Dispatcher &operator= (TAO_DII_Deferred_Reply_Dispatcher &&) = delete;

  /// Take the reply timeout handler, when @a completed is true no
  /// timer is armed anymore afterwards.
  TAO_Asynch_Timeout_Handler *take_timer (bool completed);

  /// Cancel and release the reply timeout timer, if any.
  void cancel_timer (bool completed);

  /// Let the transport mux strategy know the reply has been handled.
  void idle_after_reply ();

  /// Where the reply needs to go.
  CORBA::Request_var req_;

  /// Attempt of req_ this dispatcher reports to.
  CORBA::ULong const attempt_;

  /// Protect timeout_handler_ and completed_.
  TAO_SYNCH_MUTEX timer_lock_;

  /// Timeout handler, only set when the request has a reply timeout.
  TAO_Asynch_Timeout_Handler *timeout_handler_ {};

  /// Set once the reply has been dispatched, a timer armed after this
  /// is cancelled right away.
  bool completed_ {};
};

#if defined (TAO_HAS_AMI)
/**
 * @class TAO_DII_Asynch_Reply_Dispatcher
 *
 * @brief Reply dispatcher for DII asynch requests.
 */
class TAO_DynamicInterface_Export TAO_DII_Asynch_Reply_Dispatcher
  : public TAO_Asynch_Reply_Dispatcher_Base
{
public:
  TAO_DII_Asynch_Reply_Dispatcher (Messaging::ReplyHandler_ptr const callback,
                                     TAO_ORB_Core *orb_core);
  ~TAO_DII_Asynch_Reply_Dispatcher () override;

  /// The Reply_Dispatcher methods
  int dispatch_reply (TAO_Pluggable_Reply_Params &param) override;

  void connection_closed () override;

private:
  TAO_DII_Asynch_Reply_Dispatcher (TAO_DII_Asynch_Reply_Dispatcher const &) = delete;
  TAO_DII_Asynch_Reply_Dispatcher &operator= (TAO_DII_Asynch_Reply_Dispatcher const &) = delete;
  TAO_DII_Asynch_Reply_Dispatcher (TAO_DII_Asynch_Reply_Dispatcher &&) = delete;
  TAO_DII_Asynch_Reply_Dispatcher &operator= (TAO_DII_Asynch_Reply_Dispatcher &&) = delete;

  /// The buffer that is used to initialise the data block
  char buf_[ACE_CDR::DEFAULT_BUFSIZE];

  /// Datablock that is created on the stack to initialise the CDR
  /// stream underneath.
  ACE_Data_Block db_;

  /// CDR stream for reading the input.
  TAO_InputCDR reply_cdr_;

  /// Where the reply needs to go.
  Messaging::ReplyHandler_ptr const callback_;
};
#endif /* TAO_HAS_AMI */

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"

#endif /* TAO_REPLY_DISPATCHER_H */
