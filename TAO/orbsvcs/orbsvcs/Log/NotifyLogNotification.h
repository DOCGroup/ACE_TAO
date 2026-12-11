// -*- C++ -*-

//=============================================================================
/**
 *  @file   NotifyLogNotification.h
 *
 *  Methods to enable log-generated events.
 *
 *  @author D A Hanvey <d.hanvey@qub.ac.uk>
 */
//=============================================================================

#ifndef TAO_TLS_NOTIFY_LOG_NOTIFICATION_H
#define TAO_TLS_NOTIFY_LOG_NOTIFICATION_H

#include /**/ "ace/pre.h"

#include "orbsvcs/DsNotifyLogAdminS.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/CosEventCommS.h"
#include "orbsvcs/CosNotifyChannelAdminS.h"
#include "orbsvcs/CosNotifyCommC.h"
#include "orbsvcs/Log/LogNotification.h"
#include "orbsvcs/Log/notifylog_serv_export.h"

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_NotifyLogNotification
 *
 * @brief Used to forward log generated events to a logging server.
 */
class TAO_NotifyLog_Serv_Export TAO_NotifyLogNotification :
  public TAO_LogNotification,
  public POA_CosNotifyComm::PushSupplier
{
public:
  /// Constructor.
  TAO_NotifyLogNotification (CosNotifyChannelAdmin::EventChannel_ptr event_channel);

  /// Destructor.
  ~TAO_NotifyLogNotification () override;

protected:
  /// @name Data members
  /// @{
  /// The proxy that we are connected to.
  CosNotifyChannelAdmin::ProxyPushConsumer_var proxy_consumer_;

  /// This supplier's id.
  CosNotifyChannelAdmin::ProxyID proxy_consumer_id_;
  /// @}

  /// @name NotifySubscribe methods
  /// @{
  void subscription_change (
    CosNotification::EventTypeSeq const & added,
    CosNotification::EventTypeSeq const & removed) override;
  /// @}

  /// @name StructuredPushSupplier method
  /// @{
  void disconnect_push_supplier () override;
  /// @}

  /// Send the event on the event channel.
  void send_notification (CORBA::Any const & any) override;

private:
  TAO_NotifyLogNotification (TAO_NotifyLogNotification const &) = delete;
  TAO_NotifyLogNotification (TAO_NotifyLogNotification &&) = delete;
  TAO_NotifyLogNotification & operator= (TAO_NotifyLogNotification const &) = delete;
  TAO_NotifyLogNotification & operator= (TAO_NotifyLogNotification &&) = delete;

  /// A reference to the ORB.
  CORBA::ORB_var orb_;

  /// A pointer to the EventChannel that events are to be sent to.
  /// This channel is contained in the NotifyLogFactory.
  CosNotifyChannelAdmin::EventChannel_var event_channel_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_TLS_NOTIFY_LOG_NOTIFICATION_H */
