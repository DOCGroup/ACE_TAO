// -*- C++ -*-

//=============================================================================
/**
 *  @file   Entries.h
 *
 *  @author Marina Spivak <marina@cs.wustl.edu>
 */
//=============================================================================

#ifndef TAO_ENTRIES_H
#define TAO_ENTRIES_H
#include /**/ "ace/pre.h"

#include "ace/Hash_Map_Manager.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/SString.h"

#include "orbsvcs/CosNamingC.h"
#include "orbsvcs/Naming/naming_serv_export.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_IntId
 *
 * @brief Helper class for TAO_Transient_Bindings_Map: unifies several
 * data items, so they can be stored together as a  @c value
 * for a @c key in a hash table holding the state of a Transient
 * Naming Context.
 *
 * This class holds CORBA Object pointer and a binding type, so
 * they can be stored together as a @c value for a @c key in a
 * hash table holding the state of a Transient Naming Context.
 */
class TAO_Naming_Serv_Export TAO_IntId
{
public:
  TAO_IntId ();

  TAO_IntId (CORBA::Object_ptr obj,
            CosNaming::BindingType type /* = CosNaming::nobject */);

  TAO_IntId (const TAO_IntId & rhs);

  ~TAO_IntId ();

  /// Assignment operator (does copy memory).
  void operator= (const TAO_IntId & rhs);

  /// Object reference to be stored in a Transient Naming Context.
  CORBA::Object_ptr ref_;

  /// Binding type for @c ref_.
  CosNaming::BindingType type_;
};

/**
 * @class TAO_ExtId
 *
 * @brief Helper class for TAO_Transient_Bindings_Map: unifies several
 * data items, so they can be stored together as a  @c key
 * for a @c value in a hash table holding the state of a Transient
 * Naming Context.
 *
 * This class holds id and kind strings, so
 * they can be stored together as a @c key for a @c value in a
 * hash table holding the state of a Transient Naming Context.
 */
class TAO_Naming_Serv_Export TAO_ExtId
{
public:
  TAO_ExtId ();

  TAO_ExtId (const char *id,
            const char *kind);

  TAO_ExtId (const TAO_ExtId & rhs);

  ~TAO_ExtId ();

  /// @name Assignment and comparison operators
  /// @{

  /// Assignment operator (does copy memory).
  void operator= (const TAO_ExtId & rhs);

  /// Equality comparison operator (must match both id_ and kind_).
  bool operator== (const TAO_ExtId &rhs) const;

  /// Inequality comparison operator.
  bool operator!= (const TAO_ExtId &rhs) const;

  /// @c hash function is required in order for this class to be usable by
  /// ACE_Hash_Map_Manager.
  u_long hash () const;

  /// @}

  /// @c kind portion of the name to be associated with some object
  /// reference in a Transient Naming Context.
  ACE_CString kind_;

  /// @c id portion of the name to be associated with some object
  /// reference in a Transient Naming Context.
  ACE_CString id_;

  /// @name Accessors
  /// @{

  /// Return id_ in a char const * format.
  const char * id ();

  /// Return kind_ in a char const * format.
  const char * kind ();
  /// @}
};

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* TAO_ENTRIES_H */
