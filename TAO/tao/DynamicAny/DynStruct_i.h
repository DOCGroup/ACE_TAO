// -*- C++ -*-
//=============================================================================
/**
 *  @file    DynStruct_i.h
 *
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */
//=============================================================================


#ifndef TAO_DYNSTRUCT_I_H
#define TAO_DYNSTRUCT_I_H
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
 * @class TAO_DynStruct_i
 *
 * Implementation of Dynamic Any type for Structs
 */
class TAO_DynamicAny_Export TAO_DynStruct_i
  : public virtual DynamicAny::DynStruct,
    public virtual TAO_DynCommon,
    public virtual ::CORBA::LocalObject
{
public:
  /// Constructor.
  explicit TAO_DynStruct_i (CORBA::Boolean allow_truncation=true);

  /// Destructor.
  ~TAO_DynStruct_i () = default;

  /// Initialize using just a TypeCode.
  void init (CORBA::TypeCode_ptr tc);

  /// Initialize using an Any.
  void init (CORBA::Any const& any);

  /// @name LocalObject methods
  /// @{

  static TAO_DynStruct_i *_narrow (CORBA::Object_ptr obj);

  /// @}

  /// @name Functions specific to DynStruct
  /// @{

  DynamicAny::FieldName current_member_name () override;

  CORBA::TCKind current_member_kind () override;

  DynamicAny::NameValuePairSeq *get_members () override;

  void set_members (DynamicAny::NameValuePairSeq const& value) override;

  DynamicAny::NameDynAnyPairSeq * get_members_as_dyn_any () override;

  void set_members_as_dyn_any (
      DynamicAny::NameDynAnyPairSeq const& value) override;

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

  /// Code common to the constructor from an Any arg and the member
  /// function from_any().
  void set_from_any (CORBA::Any const& any);

  /// Called by both versions of init().
  void init_common ();

  // = Use copy() or assign() instead of these.
  TAO_DynStruct_i (TAO_DynStruct_i const &src) = delete;
  TAO_DynStruct_i &operator= (TAO_DynStruct_i const &src) = delete;
  TAO_DynStruct_i (TAO_DynStruct_i &&) = delete;
  TAO_DynStruct_i &operator= (TAO_DynStruct_i &&) = delete;

private:
  /// Each component is also a DynAny.
  ACE_Array_Base<DynamicAny::DynAny_var> da_members_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
# pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_DYNSTRUCT_I_H */
