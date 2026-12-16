/**
 *  @file EventChannel.h
 *  @author Pradeep Gore <pradeep@oomworks.com>
 */

#ifndef TAO_Notify_EVENTCHANNEL_H
#define TAO_Notify_EVENTCHANNEL_H

#include /**/ "ace/pre.h"

#include "orbsvcs/Notify/notify_serv_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/CosNotifyChannelAdminS.h"
#include "orbsvcs/Notify/Topology_Object.h"
#include "orbsvcs/Notify/Object.h"
#include "orbsvcs/Notify/EventChannelFactory.h"
#include "orbsvcs/Notify/FilterFactory.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Notify_FilterFactory;
class TAO_Notify_ConsumerAdmin;
class TAO_Notify_SupplierAdmin;
class TAO_Notify_EventChannelFactory;
class TAO_Notify_ProxyConsumer;
class TAO_Notify_ProxySupplier;
template <class TYPE> class TAO_Notify_Container_T;

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

/**
 * @class TAO_Notify_EventChannel
 *
 * @brief Implementation of CosNotifyChannelAdmin::EventChannel
 */
class TAO_Notify_Serv_Export TAO_Notify_EventChannel
  : public virtual POA_CosNotifyChannelAdmin::EventChannel,
    public TAO_Notify::Topology_Parent
{
  friend class TAO_Notify_Builder;

public:
  using Ptr = TAO_Notify_Refcountable_Guard_T< TAO_Notify_EventChannel >;
  using SEQ = CosNotifyChannelAdmin::ChannelIDSeq;
  using SEQ_VAR = CosNotifyChannelAdmin::ChannelIDSeq_var;

  TAO_Notify_EventChannel ();

  /// Destructor
  ~TAO_Notify_EventChannel () override;

  TAO_Notify_EventChannel (TAO_Notify_EventChannel const &) = delete;
  TAO_Notify_EventChannel (TAO_Notify_EventChannel &&) = delete;
  TAO_Notify_EventChannel &operator= (TAO_Notify_EventChannel const &) = delete;
  TAO_Notify_EventChannel &operator= (TAO_Notify_EventChannel &&) = delete;

  /// Init
  void init (TAO_Notify_EventChannelFactory* ecf
             , CosNotification::QoSProperties const & initial_qos
             , CosNotification::AdminProperties const & initial_admin);

  /// Init (for reload)
  void init (TAO_Notify::Topology_Parent * parent);

  /// Remove ConsumerAdmin from its container.
  void remove (TAO_Notify_ConsumerAdmin* consumer_admin);

  /// Remove SupplierAdmin from its container.
  void remove (TAO_Notify_SupplierAdmin* supplier_admin);

  /// ServantBase refcount methods.
  void _add_ref () override;
  void _remove_ref () override;

  // TAO_Notify::Topology_Parent

  void save_persistent (TAO_Notify::Topology_Saver& saver) override;
  TAO_Notify::Topology_Object* load_child (ACE_CString const &type,
                                           CORBA::Long id,
                                           TAO_Notify::NVPList const& attrs) override;
  void reconnect () override;
  virtual void validate ();

  TAO_Notify_Object::ID get_id () const override {return id();}

  TAO_Notify_ProxyConsumer * find_proxy_consumer (TAO_Notify::IdVec & id_path, size_t position);
  TAO_Notify_ProxySupplier * find_proxy_supplier (TAO_Notify::IdVec & id_path, size_t position);

  /// Clean up proxy resources held by the event channel.
  virtual void cleanup_proxy (CosNotifyChannelAdmin::ProxyID id,
                              bool is_supplier,
                              bool experienced_timeout);

  /// Shutdown
  int shutdown () override;
  void load_attrs(TAO_Notify::NVPList const& attrs) override;

  /// TAO_Notify_Container_T requires a destroy method
  void destroy () override;

  /// This is public to allow TAO_MonitorConsumerAdmin access.
  CosNotifyChannelAdmin::ConsumerAdmin_ptr
    get_consumeradmin (CosNotifyChannelAdmin::AdminID id) override;

  /// This is public to allow TAO_MonitorSupplierAdmin access.
  CosNotifyChannelAdmin::SupplierAdmin_ptr
    get_supplieradmin (CosNotifyChannelAdmin::AdminID id) override;

  TAO_Notify_FilterFactory* default_filter_factory_servant () const;

private:
  using TAO_Notify_ConsumerAdmin_Container = TAO_Notify_Container_T <TAO_Notify_ConsumerAdmin>;
  using TAO_Notify_SupplierAdmin_Container = TAO_Notify_Container_T <TAO_Notify_SupplierAdmin>;

  void save_attrs(TAO_Notify::NVPList& attrs) override;

  /// @name Data members
  /// @{
  /// The parent object.
  TAO_Notify_EventChannelFactory::Ptr ecf_;

  TAO_SYNCH_MUTEX default_admin_mutex_;

  /// Default Consumer Admin
  CosNotifyChannelAdmin::ConsumerAdmin_var default_consumer_admin_;

  /// Default Supplier Admin
  CosNotifyChannelAdmin::SupplierAdmin_var default_supplier_admin_;
  /// @}

protected:
  /// =CosNotifyChannelAdmin::EventChannel methods

  ::CosNotifyChannelAdmin::EventChannelFactory_ptr MyFactory () override;

  ::CosNotifyChannelAdmin::ConsumerAdmin_ptr default_consumer_admin () override;

  ::CosNotifyChannelAdmin::SupplierAdmin_ptr default_supplier_admin () override;

  ::CosNotifyFilter::FilterFactory_ptr default_filter_factory () override;

  ::CosNotifyChannelAdmin::ConsumerAdmin_ptr new_for_consumers (CosNotifyChannelAdmin::InterFilterGroupOperator op,
                                                                CosNotifyChannelAdmin::AdminID_out id) override;

  ::CosNotifyChannelAdmin::SupplierAdmin_ptr new_for_suppliers (CosNotifyChannelAdmin::InterFilterGroupOperator op,
                                                                CosNotifyChannelAdmin::AdminID_out id) override;

  ::CosNotifyChannelAdmin::AdminIDSeq * get_all_consumeradmins () override;

  ::CosNotifyChannelAdmin::AdminIDSeq * get_all_supplieradmins () override;

  ::CosNotification::QoSProperties * get_qos () override;

  void set_qos (CosNotification::QoSProperties const & qos) override;

  void validate_qos (CosNotification::QoSProperties const & required_qos,
                     CosNotification::NamedPropertyRangeSeq_out available_qos) override;

  ::CosNotification::AdminProperties * get_admin () override;

  void set_admin (CosNotification::AdminProperties const & admin) override;

  ::CosEventChannelAdmin::ConsumerAdmin_ptr for_consumers () override;

  ::CosEventChannelAdmin::SupplierAdmin_ptr for_suppliers () override;

private:
  TAO_Notify_ConsumerAdmin_Container& ca_container();
  TAO_Notify_SupplierAdmin_Container& sa_container();

  /// ConsumerAdmin Container.
  std::unique_ptr<TAO_Notify_ConsumerAdmin_Container> ca_container_;

  /// SupplierAdmin Container.
  std::unique_ptr<TAO_Notify_SupplierAdmin_Container> sa_container_;

  /// The default filter factory.
  CosNotifyFilter::FilterFactory_var default_filter_factory_;
  TAO_Notify_FilterFactory * default_filter_factory_servant_ {};

  void release () override;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"

#endif /* TAO_Notify_EVENTCHANNEL_H */
