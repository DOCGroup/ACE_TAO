// -*- C++ -*-
//=============================================================================
/**
 *  @file    DynUnion_i.h
 *
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */
//=============================================================================


#ifndef TAO_DYNUNION_I_H
#define TAO_DYNUNION_I_H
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
 * @class TAO_DynUnion_i
 *
 * Implementation of Dynamic Any type for Unions.
 */
class TAO_DynamicAny_Export TAO_DynUnion_i
  : public virtual DynamicAny::DynUnion,
    public virtual TAO_DynCommon,
    public virtual ::CORBA::LocalObject
{
public:
  /// Constructor.
  explicit TAO_DynUnion_i (CORBA::Boolean allow_truncation=true);

  /// Destructor.
  ~TAO_DynUnion_i () = default;

  /// Constructor taking an Any argument.
  void init (CORBA::Any const& any);

  /// Constructor taking a typecode argument.
  void init (CORBA::TypeCode_ptr tc);

  /// @name LocalObject methods
  /// @{

  static TAO_DynUnion_i *_narrow (CORBA::Object_ptr obj);

  /// @}

  /// @name Functions specific to DynUnion
  /// @{

  DynamicAny::DynAny_ptr get_discriminator () override;

  void set_discriminator (DynamicAny::DynAny_ptr d) override;

  void set_to_default_member () override;

  void set_to_no_active_member () override;

  CORBA::Boolean has_no_active_member () override;

  CORBA::TCKind discriminator_kind () override;

  DynamicAny::DynAny_ptr member () override;

  char * member_name () override;

  CORBA::TCKind member_kind () override;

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
  /// Code common to the constructor from an Any arg and the member
  /// function from_any().
  void set_from_any (CORBA::Any const& any);

  /// Called by both versions of init().
  void init_common ();

  /// Iterative check for label value match.
  CORBA::Boolean label_match (CORBA::Any const& my_any,
                              CORBA::Any const& other_any);

  /// Use copy() or assign() instead of these.
  TAO_DynUnion_i (TAO_DynUnion_i const &src) = delete;
  TAO_DynUnion_i &operator= (TAO_DynUnion_i const &src) = delete;
  TAO_DynUnion_i (TAO_DynUnion_i &&) = delete;
  TAO_DynUnion_i &operator= (TAO_DynUnion_i &&) = delete;

private:
  /// Just two components.
  DynamicAny::DynAny_var member_;
  DynamicAny::DynAny_var discriminator_;

  /// The active member's slot in the union type code.
  CORBA::ULong member_slot_ {};
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
# pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_DYNUNION_I_H */
