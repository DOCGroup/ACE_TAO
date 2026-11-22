/**
 * @file ObjectReferenceTemplate_i.h
 *
 * @brief This is the implementation of the
 * PortableInterceptor::ObjectReferenceTemplate ValueType.
 *
 * @author Johnny Willemsen  <jwillemsen@remedy.nl>
 */

#ifndef TAO_OBJECT_REFERENCE_TEMPLATE_I_H
#define TAO_OBJECT_REFERENCE_TEMPLATE_I_H

#include /**/ "ace/pre.h"

#include "tao/ObjRefTemplate/ort_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/ObjRefTemplate/Default_ORTC.h"

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace PortableServer
{
  class POA;

  using POA_ptr = POA *;
  using POA_var = TAO_Objref_Var_T<POA>;
}

namespace TAO
{
  /**
   * @class ObjectReferenceTemplate
   *
   * @brief Implementation of the PortableInterceptor::ObjectReferenceTemplate
   *        interface. This is a default implementation created to be returned
   *        by the IORInfo when the user requests the ORT or ORF.
   */
  class ObjectReferenceTemplate
    : public virtual OBV_TAO_Default_ORT::ObjectReferenceTemplate,
      public virtual CORBA::DefaultValueRefCountBase
  {
  public:
    ObjectReferenceTemplate () = delete;
    ObjectReferenceTemplate (ObjectReferenceTemplate const &) = delete;
    ObjectReferenceTemplate &operator= (ObjectReferenceTemplate const &) = delete;
    ObjectReferenceTemplate (ObjectReferenceTemplate &&) = delete;
    ObjectReferenceTemplate &operator= (ObjectReferenceTemplate &&) = delete;
    ObjectReferenceTemplate (const char *server_id,
                             const char *orb_id,
                             PortableInterceptor::AdapterName *adapter_name,
                             PortableServer::POA_ptr poa);
    ::CORBA::ValueBase *_copy_value () override;

    /**
     * @name PortableInterceptor::ObjectReferenceTemplate Methods
     *
     * Methods required by the
     * PortableInterceptor::ObjectReferenceTemplate ValueType.
     */
    /// @{
    char * server_id () override;

    char * orb_id () override;

    PortableInterceptor::AdapterName * adapter_name () override;
    /// @}

    /**
     * @name PortableInterceptor::ObjectReferenceFactory Methods
     *
     * Methods required by the
     * PortableInterceptor::ObjectReferenceFactory ValueType.
     */
    /// @{
    CORBA::Object_ptr make_object (
      char const *repository_id,
      PortableInterceptor::ObjectId const &id) override;
    /// @}

    ObjectReferenceTemplate () = delete;
    ObjectReferenceTemplate (ObjectReferenceTemplate const &) = delete;
    ObjectReferenceTemplate &operator= (ObjectReferenceTemplate const &) = delete;
    ObjectReferenceTemplate (ObjectReferenceTemplate &&) = delete;
    ObjectReferenceTemplate &operator= (ObjectReferenceTemplate &&) = delete;

  protected:
    /**
     * Protected destructor to enforce proper memory management via
     * reference counting.
     */
    ~ObjectReferenceTemplate () override = default;

  private:
    const char *server_id_;
    const char *orb_id_;
    PortableInterceptor::AdapterName_var adapter_name_;
    PortableServer::POA_var poa_;
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"

#endif /* TAO_OBJECT_REFERENCE_TEMPLATE_I_H */
