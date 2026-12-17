/**
 *  @file Exclusive_TMS.h
 *  @author  Alexander Babu Arulanthu <alex@cs.wustl.edu>
 */


#ifndef TAO_EXCLUSIVE_TMS_H
#define TAO_EXCLUSIVE_TMS_H

#include /**/ "ace/pre.h"

#include "tao/Transport_Mux_Strategy.h"
#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Pluggable_Reply_Params;
class TAO_Reply_Dispatcher;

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
  TAO_Exclusive_TMS () = delete;
  explicit TAO_Exclusive_TMS (TAO_Transport *transport);
  ~TAO_Exclusive_TMS () override;

  /**
   * @name The TAO_Transport_Mux_Strategy overrided methods
   *
   * Please read the documentation in the TAO_Transport_Mux_Strategy class
   * for details.
   */
  /// @{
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
  /// @}

private:
  TAO_Exclusive_TMS () = delete;
  TAO_Exclusive_TMS (TAO_Exclusive_TMS const &) = delete;
  TAO_Exclusive_TMS (TAO_Exclusive_TMS &&) = delete;
  TAO_Exclusive_TMS &operator= (TAO_Exclusive_TMS const &) = delete;
  TAO_Exclusive_TMS &operator= (TAO_Exclusive_TMS &&) = delete;

protected:
  /// Lock protecting the request state.
  TAO_SYNCH_MUTEX lock_ {};

  /// Used to generate a different request_id on each call to
  /// request_id().
  CORBA::ULong request_id_generator_ {};

  /// Request id for the current request.
  CORBA::ULong request_id_ {};

  /// Reply Dispatcher corresponding to the request. If this is zero we don't
  /// have a reply, if it not zero we have one
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> rd_ {};

  /// True after sending the current request has completed.
  bool request_sent_ {};

  /// Prevent both completion paths from idling the transport.
  bool transport_idle_ {};
};

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* EXCLUSIVE_TMS_H */
