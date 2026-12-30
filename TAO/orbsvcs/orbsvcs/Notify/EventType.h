/**
 *  @file EventType.h
 *  @author Pradeep Gore <pradeep@oomworks.com>
 */

#ifndef TAO_Notify_EVENTTYPE_H
#define TAO_Notify_EVENTTYPE_H

#include /**/ "ace/pre.h"

#include "orbsvcs/Notify/notify_serv_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/CosNotificationC.h"
#include "orbsvcs/Notify/Topology_Object.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_Notify_EventType
 *
 * @brief
 *
 * This type is used to compare different event types.
 * It is used by the Event Manager as a key to find subscription lists.
 */
class TAO_Notify_Serv_Export TAO_Notify_EventType : public TAO_Notify::Topology_Savable
{
public:
  TAO_Notify_EventType ();
  TAO_Notify_EventType (TAO_Notify_EventType const &event_type);
  TAO_Notify_EventType (char const *domain_name, char const *type_name);
  explicit TAO_Notify_EventType (CosNotification::EventType const& event_type);
  TAO_Notify_EventType (TAO_Notify_EventType const& event_type);
  virtual ~TAO_Notify_EventType ();

  /// hash value
  u_long hash () const;

  /// Assignment from CosNotification::EventType
  TAO_Notify_EventType& operator=(CosNotification::EventType const& event_type);
  TAO_Notify_EventType& operator=(TAO_Notify_EventType const& event_type);

  /// @name Comparison operators
  /// @{
  bool operator==(TAO_Notify_EventType const& notify_event_type) const;

  /// != operator
  bool operator!=(TAO_Notify_EventType const& notify_event_type) const;
  /// @}

  /// Return the special event type.
  static TAO_Notify_EventType special ();

  /// Is this the special event (accept everything).
  CORBA::Boolean is_special () const;

  /// Get the type underneath us.
  CosNotification::EventType const& native () const;

  /// Helper to print contents.
  void dump () const;

  /// Initialize from an NVPList, return false on failure
  bool init(TAO_Notify::NVPList const& attrs);

  // TAO_Notify::Topology_Object

  void save_persistent (TAO_Notify::Topology_Saver& saver) override;

protected:
  friend class TAO_Notify_Constraint_Interpreter;

  /// Init this object.
  void init_i (char const *domain_name, char const *type_name);

  /// Recompute the hash value.
  void recompute_hash ();

  bool domain_is_wildcard (char const *domain) const;
  bool type_is_wildcard (char const *type) const;

  /// @name Data members
  /// @{
  /// The event_type that we're decorating.
  CosNotification::EventType event_type_;

  /// The hash value computed.
  u_long hash_value_;
  /// @}
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "orbsvcs/Notify/EventType.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_Notify_EVENTTYPE_H */
