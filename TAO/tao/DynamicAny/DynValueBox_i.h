// -*- C++ -*-
//=============================================================================
/**
 *  @file    DynValueBox_i.h
 *
 *  @author  simon dot massey at prismtech dot com
 */
//=============================================================================


#ifndef TAO_DYNVALUEBOX_I_H
#define TAO_DYNVALUEBOX_I_H
#include /**/ "ace/pre.h"

#include "tao/DynamicAny/DynValueCommon_i.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined (_MSC_VER)
# pragma warning(push)
# pragma warning (disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_DynValueBox_i
 *
 * @brief Implementation of the DynValueBox class.
 */
class TAO_DynamicAny_Export TAO_DynValueBox_i
  : public virtual DynamicAny::DynValueBox,
    public virtual TAO_DynValueCommon_i
{
public:
  /// Constructor.
  explicit TAO_DynValueBox_i (CORBA::Boolean allow_truncation=true);

  /// Destructor.
  ~TAO_DynValueBox_i () = default;

  /// Initialize using just a TypeCode.
  void init (CORBA::TypeCode_ptr tc);

  /// Initialize using an Any.
  void init (CORBA::Any const& any);

  /// @name LocalObject methods
  /// @{

  static TAO_DynValueBox_i *_narrow (CORBA::Object_ptr obj);

  /// @}

  /// @name Functions specific to DynValueBox
  /// @{

  CORBA::Any * get_boxed_value () override;

  void set_boxed_value (CORBA::Any const& boxed) override;

  DynamicAny::DynAny_ptr get_boxed_value_as_dyn_any () override;

  void set_boxed_value_as_dyn_any (DynamicAny::DynAny_ptr boxed) override;

  /// @}

  /// @name DynAny common functions not implemented in TAO_DynCommon
  /// @{

  void from_any (CORBA::Any const& value) override;

  CORBA::Any * to_any () override;

  CORBA::Boolean equal (DynamicAny::DynAny_ptr dyn_any) override;

  void destroy () override;

  DynamicAny::DynAny_ptr current_component () override;

  /// @}

  /// @name DynValueCommon methods
  /// @{

  void set_to_value () override;

  /// @}

private:
  /// Check if the typecode is acceptable.
  void check_typecode (CORBA::TypeCode_ptr tc) override;

  /// Code common to the constructor from an Any arg and the member
  /// function from_any().
  void set_from_any (CORBA::Any const& any);

  // = Use copy() or assign() instead of these.
  TAO_DynValueBox_i (TAO_DynValueBox_i const &src) = delete;
  TAO_DynValueBox_i &operator= (TAO_DynValueBox_i const &src) = delete;
  TAO_DynValueBox_i (TAO_DynValueBox_i &&) = delete;
  TAO_DynValueBox_i &operator= (TAO_DynValueBox_i &&) = delete;

  /// The boxed component of DynValueBox is another DynAny.
  DynamicAny::DynAny_var boxed_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
# pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_DYNVALUEBOX_I_H */
