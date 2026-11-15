/**
 *  @file Any_Impl_T.h
 *  @authors  Carlos O'Ryan and Jeff Parsons
 */

#ifndef TAO_ANY_IMPL_T_H
#define TAO_ANY_IMPL_T_H

#include /**/ "ace/pre.h"

#include "tao/AnyTypeCode/Any_Impl.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace CORBA
{
  class Any;
}

namespace TAO
{
  /**
   * @class Any_Impl_T
   *
   * @brief Template Any class for pointer types.
   *
   * Used for interfaces and typecodes
   */
  template<typename T>
  class Any_Impl_T : public Any_Impl
  {
  public:
    Any_Impl_T () = delete;
    Any_Impl_T (Any_Impl_T const &) = delete;
    Any_Impl_T (Any_Impl_T &&) = delete;
    Any_Impl_T &operator= (Any_Impl_T const &) = delete;
    Any_Impl_T &operator= (Any_Impl_T &&) = delete;

    Any_Impl_T (_tao_destructor destructor,
                CORBA::TypeCode_ptr,
                T * const);
    ~Any_Impl_T () override = default;
    Any_Impl_T (Any_Impl_T const &) = delete;
    Any_Impl_T (Any_Impl_T &&) = delete;
    Any_Impl_T &operator= (Any_Impl_T const &) = delete;
    Any_Impl_T &operator= (Any_Impl_T &&) = delete;

    static void insert (CORBA::Any &,
                        _tao_destructor destructor,
                        CORBA::TypeCode_ptr,
                        T * const);
    static CORBA::Boolean extract (CORBA::Any const &,
                                   _tao_destructor,
                                   CORBA::TypeCode_ptr,
                                   T *&);

    CORBA::Boolean to_object (CORBA::Object_ptr &) const override;
    CORBA::Boolean to_value (CORBA::ValueBase *&) const override;
    CORBA::Boolean to_abstract_base (CORBA::AbstractBase_ptr &) const override;

    CORBA::Boolean marshal_value (TAO_OutputCDR &) override;
    CORBA::Boolean demarshal_value (TAO_InputCDR &);
    void _tao_decode (TAO_InputCDR &) override;
    void const *value () const;
    void free_value () override;

  private:
    T *value_ {};
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/AnyTypeCode/Any_Impl_T.inl"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#endif /* __ACE_INLINE__ */

#include "tao/AnyTypeCode/Any_Impl_T.cpp"

#include /**/ "ace/post.h"

#endif /* TAO_ANY_IMPL_T_H */
