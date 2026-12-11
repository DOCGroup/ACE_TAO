// -*- C++ -*-

//=============================================================================
/**
 *  @file    DynEnum_i.h
 *
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */
//=============================================================================


#ifndef TAO_DYNENUM_I_H
#define TAO_DYNENUM_I_H
#include /**/ "ace/pre.h"

#include "tao/DynamicAny/DynamicAny.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/DynamicAny/DynCommon.h"
#include "tao/LocalObject.h"
#include "ace/Containers.h"

#if defined (_MSC_VER)
# pragma warning(push)
# pragma warning (disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_DynEnum_i
 *
 * Implementation of Dynamic Any type for enums
 */
class TAO_DynamicAny_Export TAO_DynEnum_i
  : public virtual DynamicAny::DynEnum,
    public virtual TAO_DynCommon,
    public virtual ::CORBA::LocalObject
{
public:
  /// Constructor.
  explicit TAO_DynEnum_i (CORBA::Boolean allow_truncation=true);

  /// Destructor.
  ~TAO_DynEnum_i () = default;

  /// Initialize using just a TypeCode.
  void init (CORBA::TypeCode_ptr tc);

  /// Initialize using an Any.
  void init (CORBA::Any const& any);

  /// @name LocalObject methods
  /// @{

  static TAO_DynEnum_i *_narrow (CORBA::Object_ptr obj);

  /// @}

  /// @name Functions specific to DynEnum
  /// @{

  char * get_as_string () override;

  void set_as_string (char const* value) override;

  CORBA::ULong get_as_ulong () override;

  void set_as_ulong (CORBA::ULong value) override;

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
  /// Called by both versions of init().
  void init_common ();

  // = Use copy() or assign() instead of these.
  TAO_DynEnum_i (TAO_DynEnum_i const &src) = delete;
  TAO_DynEnum_i &operator= (TAO_DynEnum_i const &src) = delete;
  TAO_DynEnum_i (TAO_DynEnum_i &&) = delete;
  TAO_DynEnum_i &operator= (TAO_DynEnum_i &&) = delete;

private:
  /// Current numeric value of the enum.
  CORBA::ULong value_ {};
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
# pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_DYNENUM_I_H */
