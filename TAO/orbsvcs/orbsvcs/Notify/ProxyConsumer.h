/**
 *  @file ProxyConsumer.h
 *  @author Pradeep Gore <pradeep@oomworks.com>
 */

#ifndef TAO_Notify_PROXYCONSUMER_H
#define TAO_Notify_PROXYCONSUMER_H

#include /**/ "ace/pre.h"

#include "orbsvcs/Notify/notify_serv_export.h"
#include "orbsvcs/Notify/Event.h"
#include "orbsvcs/Notify/Proxy.h"
#include "orbsvcs/Notify/SupplierAdmin.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/CosEventChannelAdminC.h"
#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Notify_Supplier;

/**
 * @class TAO_Notify_ProxyConsumer
 *
 * @brief Base class for all types of ProxyConsumer implementations.
 */
class TAO_Notify_Serv_Export TAO_Notify_ProxyConsumer
  : public virtual TAO_Notify_Proxy
{
public:
  using Ptr = TAO_Notify_Refcountable_Guard_T<TAO_Notify_ProxyConsumer>;
  TAO_Notify_ProxyConsumer ();
  ~TAO_Notify_ProxyConsumer () override;
  TAO_Notify_ProxyConsumer (TAO_Notify_ProxyConsumer const &) = delete;
  TAO_Notify_ProxyConsumer (TAO_Notify_ProxyConsumer &&) = delete;
  TAO_Notify_ProxyConsumer &operator= (TAO_Notify_ProxyConsumer const &) = delete;
  TAO_Notify_ProxyConsumer &operator= (TAO_Notify_ProxyConsumer &&) = delete;

  /// init: overrides Topology_Object method
  virtual void init (TAO_Notify::Topology_Parent * topology_parent);

  /// Connect
  void connect (TAO_Notify_Supplier* supplier);

  /// Disconnect
  void disconnect ();

  /// Shutdown  (TAO_Notify_Container_T method)
  int shutdown () override;

  /// Destroy this object.
  void destroy () override;

  /// Return true if connected
  bool is_connected () const;

  /// The SA parent.
  TAO_Notify_SupplierAdmin& supplier_admin ();

  ACE_Time_Value last_ping() const;
  void last_ping(ACE_Time_Value const& tv);

protected:
  /// Access the Supplier
  TAO_Notify_Supplier* supplier ();

  /// Accept an event from the Supplier
  void push_i (TAO_Notify_Event * event);

  /// Last time either push an event or validate connection
  /// via _non_exist call. Guarded by last_ping_lock_.
  ACE_Time_Value last_ping_;

  /// Protects last_ping_.
  mutable TAO_SYNCH_MUTEX last_ping_lock_;

private:
  /// Is this part of a reliable channel
  bool supports_reliable_events () const;

  /// @name Data members
  /// @{
  /// The SA parent.
  TAO_Notify_SupplierAdmin::Ptr supplier_admin_ {};

  /// The Supplier that we're connect to.
  std::unique_ptr<TAO_Notify_Supplier> supplier_;
  /// @}

  /// Access our Peer.
  TAO_Notify_Peer* peer () override;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "orbsvcs/Notify/ProxyConsumer.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif /* TAO_Notify_PROXYCONSUMER_H */
