/**
 *  @file Any_Array_Impl_T.h
 *  @authors  Carlos O'Ryan and Jeff Parsons
 */

#ifndef TAO_ANY_ARRAY_IMPL_T_H
#define TAO_ANY_ARRAY_IMPL_T_H

#include /**/ "ace/pre.h"

#include "tao/AnyTypeCode/Any_Impl.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  /**
   * @class Any_Array_Impl_T
   *
   * @brief Template Any class for array types.
   *
   * Used for arrays
   */
  template<typename T_slice, typename T_forany>
  class Any_Array_Impl_T : public Any_Impl
  {
  public:
    Any_Array_Impl_T () = delete;
    Any_Array_Impl_T (Any_Array_Impl_T const &) = delete;
    Any_Array_Impl_T (Any_Array_Impl_T &&) = delete;
    Any_Array_Impl_T &operator= (Any_Array_Impl_T const &) = delete;
    Any_Array_Impl_T &operator= (Any_Array_Impl_T &&) = delete;

    Any_Array_Impl_T (_tao_destructor destructor,
                      CORBA::TypeCode_ptr,
                      T_slice * const);
    ~Any_Array_Impl_T () override = default;
    Any_Array_Impl_T (Any_Array_Impl_T const &) = delete;
    Any_Array_Impl_T (Any_Array_Impl_T &&) = delete;
    Any_Array_Impl_T &operator= (Any_Array_Impl_T const &) = delete;
    Any_Array_Impl_T &operator= (Any_Array_Impl_T &&) = delete;

    static void insert (CORBA::Any &,
                        _tao_destructor destructor,
                        CORBA::TypeCode_ptr,
                        T_slice * const);
    static CORBA::Boolean extract (CORBA::Any const &,
                                   _tao_destructor,
                                   CORBA::TypeCode_ptr,
                                   T_slice *&);

    CORBA::Boolean marshal_value (TAO_OutputCDR &) override;
    CORBA::Boolean demarshal_value (TAO_InputCDR &);
    void _tao_decode (TAO_InputCDR &) override;

    void const *value () const;
    void free_value () override;

  private:
    T_slice *value_ {};
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/AnyTypeCode/Any_Array_Impl_T.inl"
#endif /* __ACE_INLINE__ */

#include "tao/AnyTypeCode/Any_Array_Impl_T.cpp"

#include /**/ "ace/post.h"

#endif /* TAO_ANY_ARRAY_IMPL_T_H */

