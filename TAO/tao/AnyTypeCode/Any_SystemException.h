/**
 *  @file Any_SystemException.h
 *  @authors  Carlos O'Ryan and Jeff Parsons
 */
#ifndef TAO_ANY_SYSTEMEXCEPTION_H
#define TAO_ANY_SYSTEMEXCEPTION_H

#include /**/ "ace/pre.h"

#include "tao/AnyTypeCode/Any_Impl.h"
#include "tao/SystemException.h"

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
   * @class Any_SystemException
   *
   * @brief Template Any class for IDL types with 2 modes of insertion
   *
   * Used for the IDL types that have copying and non-copying insertion,
   * but which are not (de)marshaled as pointers - struct, union, sequence,
   * and exception.
   */
  class Any_SystemException : public Any_Impl
  {
  public:
    Any_SystemException () = delete;
    Any_SystemException (Any_SystemException const &) = delete;
    Any_SystemException (Any_SystemException &&) = delete;
    Any_SystemException &operator= (Any_SystemException const &) = delete;
    Any_SystemException &operator= (Any_SystemException &&) = delete;

    Any_SystemException (_tao_destructor destructor,
                         CORBA::TypeCode_ptr,
                         CORBA::SystemException* const);

    Any_SystemException (_tao_destructor destructor,
                         CORBA::TypeCode_ptr,
                         CORBA::SystemException const &);

    explicit Any_SystemException (CORBA::TypeCode_ptr);
    ~Any_SystemException () override = default;
    Any_SystemException (Any_SystemException const &) = delete;
    Any_SystemException (Any_SystemException &&) = delete;
    Any_SystemException &operator= (Any_SystemException const &) = delete;
    Any_SystemException &operator= (Any_SystemException &&) = delete;

    static void insert (CORBA::Any &,
                        _tao_destructor,
                        CORBA::TypeCode_ptr,
                        CORBA::SystemException * const);

    static void insert_copy (CORBA::Any &,
                             _tao_destructor destructor,
                             CORBA::TypeCode_ptr,
                             CORBA::SystemException const &);

    static CORBA::Boolean extract (CORBA::Any const &,
                                   _tao_destructor,
                                   CORBA::TypeCode_ptr,
                                   CORBA::SystemException const *&,
                                   excp_factory f);

    CORBA::Boolean marshal_value (TAO_OutputCDR &) override;
    CORBA::Boolean demarshal_value (TAO_InputCDR &);

    void const *value () const;
    void free_value () override;

  protected:
    CORBA::SystemException *value_ {};
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /*TAO_ANY_SYSTEMEXCEPTION_H*/
