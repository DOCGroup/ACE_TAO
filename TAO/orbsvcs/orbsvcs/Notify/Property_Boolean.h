/**
 *  @file Property_Boolean.h
 *  @author Pradeep Gore <pradeep@oomworks.com>
 */

#ifndef TAO_Notify_PROPERTY_BOOLEAN_H
#define TAO_Notify_PROPERTY_BOOLEAN_H

#include /**/ "ace/pre.h"

#include "orbsvcs/Notify/notify_serv_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/CosNotificationC.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Notify_PropertySeq;

/**
 * @class TAO_Notify_Property_Boolean
 *
 * @brief Boolean Property.
 */
class TAO_Notify_Serv_Export TAO_Notify_Property_Boolean
{
public:
  /// Constructor
  TAO_Notify_Property_Boolean (char const *name, CORBA::Boolean initial);

  /// Constructor
  explicit TAO_Notify_Property_Boolean (const char* name);

  /// Assignment from TAO_Notify_Property_Boolean
  TAO_Notify_Property_Boolean& operator= (TAO_Notify_Property_Boolean const& rhs);

  /// Assignment from CORBA::Boolean
  TAO_Notify_Property_Boolean& operator= (CORBA::Boolean const& rhs);

  /// Equality comparison operator.
  bool operator== (CORBA::Boolean const &rhs) const;

  /// Inequality comparison operator.
  bool operator!= (CORBA::Boolean const &rhs) const;

  int set (TAO_Notify_PropertySeq const& property_seq);

  void get (CosNotification::PropertySeq& prop_seq);

  /// Return the name
  char const *name () const;

  /// Return the value.
  CORBA::Boolean value () const;

  /// Is the current value valid
  CORBA::Boolean is_valid () const;

protected:
  /// The Property name.
  char const *name_;

  /// The value
  CORBA::Boolean value_ = false;

  /// Is the value valid
  CORBA::Boolean valid_ = false;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "orbsvcs/Notify/Property_Boolean.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_Notify_PROPERTY_BOOLEAN_H */
