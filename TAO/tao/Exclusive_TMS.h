// -*- C++ -*-

//=============================================================================
/**
 *  @file    Exclusive_TMS.h
 *
 *  @author  Alexander Babu Arulanthu <alex@cs.wustl.edu>
 */
//=============================================================================


#ifndef TAO_EXCLUSIVE_TMS_H
#define TAO_EXCLUSIVE_TMS_H

#include /**/ "ace/pre.h"

#include "tao/Transport_Mux_Strategy.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/orbconf.h"
#include "ace/Synch_Traits.h"
#include "ace/Thread_Mutex.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Pluggable_Reply_Params;
class TAO_Reply_Dispatcher;

/**
 * @class TAO_Exclusive_TMS_Idle_State
 *
 * @brief Decide when an exclusive transport is returned to the cache.
 *
 * A request with a bound reply dispatcher finishes on two paths: the
 * sender calls idle_after_send() and the thread handling the reply,
 * or its timeout, calls idle_after_reply(). With asynchronous replies
 * these paths race, so the transport is returned only once both have
 * completed, in whichever order that happens. Without a bound
 * dispatcher, for example a oneway, an AMI request with a nil reply
 * handler or a request whose dispatcher has been unbound, each call
 * returns the transport. This class isn't
 * thread safe, TAO_Exclusive_TMS serializes the calls.
 */
class TAO_Exclusive_TMS_Idle_State
{
public:
  /// A reply dispatcher has been bound for a new request.
  void bind ()
  {
    this->bound_ = true;
    this->sent_ = false;
    this->replied_ = false;
  }

  /// The reply dispatcher has been unbound, no reply is expected.
  void unbind ()
  {
    this->bound_ = false;
  }

  /// The send finished, returns true when the transport has to be
  /// returned to the cache now.
  bool send_done ()
  {
    if (!this->bound_)
      {
        return true;
      }

    this->sent_ = true;
    return this->complete_if_done ();
  }

  /// The reply has been handled, returns true when the transport has
  /// to be returned to the cache now.
  bool reply_done ()
  {
    if (!this->bound_)
      {
        return true;
      }

    this->replied_ = true;
    return this->complete_if_done ();
  }

private:
  bool complete_if_done ()
  {
    if (this->sent_ && this->replied_)
      {
        this->bound_ = false;
        return true;
      }

    return false;
  }

  /// A reply dispatcher is bound for the current request.
  bool bound_ {};

  /// The current request has been sent.
  bool sent_ {};

  /// The reply of the current request has been handled.
  bool replied_ {};
};

/**
 * @class TAO_Exclusive_TMS
 *
 * Using this strategy only one request can be pending at a time
 * in a connection.  This improves performance because the client
 * does not have to demux the reply, and there is less need for
 * synchronization.
 * On the other hand, it does not scale well when you have
 * multiple client threads or asynchronous messaging.
 */
class TAO_Export TAO_Exclusive_TMS : public TAO_Transport_Mux_Strategy
{
public:
  /// Constructor.
  TAO_Exclusive_TMS (TAO_Transport *transport);

  /// Destructor.
  ~TAO_Exclusive_TMS () override;

  /**
   * @name The TAO_Transport_Mux_Strategy overrided methods
   *
   * Please read the documentation in the TAO_Transport_Mux_Strategy class
   * for details.
   */
  //@{
  CORBA::ULong request_id () override;
  int bind_dispatcher (CORBA::ULong request_id,
                       ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> rd) override;
  int unbind_dispatcher (CORBA::ULong request_id) override;

  int dispatch_reply (TAO_Pluggable_Reply_Params &params) override;
  int reply_timed_out (CORBA::ULong request_id) override;

  bool idle_after_send () override;
  bool idle_after_reply () override;
  void connection_closed () override;
  bool has_request () override;
  //@}

protected:
  /// Used to generate a different request_id on each call to
  /// request_id().
  CORBA::ULong request_id_generator_;

  /// Request id for the current request.
  CORBA::ULong request_id_;

  /// Reply Dispatcher corresponding to the request. If this is zero we don't
  /// have a reply, if it not zero we have one
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> rd_;

private:
  /// Return the transport to the cache.
  void make_idle ();

  /// Take the dispatcher bound for @a request_id, an empty pointer
  /// when another path already took it. @a caller is used for logging.
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> claim_dispatcher (
    CORBA::ULong request_id,
    char const *caller);

  /// Protect request_id_, rd_ and idle_state_, the send, reply and
  /// timeout paths run in different threads for asynchronous requests.
  TAO_SYNCH_MUTEX lock_;

  /// Make sure the transport is returned to the cache only once per
  /// request.
  TAO_Exclusive_TMS_Idle_State idle_state_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* EXCLUSIVE_TMS_H */
