// -*- C++ -*-
//=============================================================================
/**
 *  @file    DynAny_i.h
 *
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */
//=============================================================================


#ifndef TAO_DYNANY_I_H
#define TAO_DYNANY_I_H
#include /**/ "ace/pre.h"

#include "tao/DynamicAny/DynamicAny.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/DynamicAny/DynCommon.h"
#include "tao/LocalObject.h"

#if defined (_MSC_VER)
# pragma warning(push)
# pragma warning (disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_DynAny_i
 *
 * @brief Implementation of the basic Dynamic Any datatype.
 */
class TAO_DynamicAny_Export TAO_DynAny_i
  : public virtual DynamicAny::DynAny,
    public virtual TAO_DynCommon,
    public virtual ::CORBA::LocalObject
{
public:
  /// Constructor.
  explicit TAO_DynAny_i (CORBA::Boolean allow_truncation=true);

  /// Destructor.
  ~TAO_DynAny_i ();

  /// Initialize using just a TypeCode
  void init (CORBA::TypeCode_ptr tc);

  /// Initialize using an Any.
  void init (CORBA::Any const& any);

  /// @name LocalObject methods
  /// @{

  static TAO_DynAny_i *_narrow (CORBA::Object_ptr obj);

  /// @}

  /// @name DynAny common functions not implemented in TAO_DynCommon
  /// @{

  void from_any (CORBA::Any const& value) override;

  CORBA::Any * to_any () override;

  CORBA::Boolean equal (DynamicAny::DynAny_ptr dyn_any) override;

  void destroy () override;

  DynamicAny::DynAny_ptr current_component () override;

  /// @}

private:
  /// Check if the typecode is acceptable.
  void check_typecode (CORBA::TypeCode_ptr tc);

  /// Used when we are created from a typecode.
  void set_to_default_value (CORBA::TypeCode_ptr tc);

  /// Called by both versions of init().
  void init_common ();

  // Use copy() or assign() instead of these.
  TAO_DynAny_i (TAO_DynAny_i const &src) = delete;
  TAO_DynAny_i &operator= (TAO_DynAny_i const &src) = delete;
  TAO_DynAny_i (TAO_DynAny_i &&) = delete;
  TAO_DynAny_i &operator= (TAO_DynAny_i &&) = delete;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
# pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_DYNANY_I_H */
