
/**
 *  @file IORInfo.h
 *  @author Ossama Othman <ossama@uci.edu>
 */

#ifndef TAO_IOR_INFO_H
#define TAO_IOR_INFO_H

#include /**/ "ace/pre.h"

#include "tao/IORInterceptor/IORInfoC.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/LocalObject.h"

// This is to remove "inherits via dominance" warnings from MSVC.
// MSVC is being a little too paranoid.
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/// Forward declarations.
class TAO_Root_POA;

/**
 * @class TAO_IORInfo
 *
 * @brief This class exposes an interface that allows IORInterceptors add
 * tagged components to IORs.
 */
class TAO_IORInfo
  : public virtual PortableInterceptor::IORInfo,
    public virtual ::CORBA::LocalObject
{
public:
  TAO_IORInfo () = delete;
  TAO_IORInfo (TAO_IORInfo const &) = delete;
  void operator= (TAO_IORInfo const &) = delete;
  TAO_IORInfo (TAO_IORInfo &&) = delete;
  void operator= (TAO_IORInfo &&) = delete;
  TAO_IORInfo (TAO_Root_POA *poa);

  /**
   * @name PortableInterceptor::IORInfo Methods
   *
   * Methods exposed by the PortableInterceptor::IORInfo interface.
   */
  /// @{

  /// Return the policy matching the given policy type that is in
  /// effect for the object whose IOR is being created.
  CORBA::Policy_ptr get_effective_policy (CORBA::PolicyType type) override;

  /// Add the given tagged component to all profiles.
  void add_ior_component (IOP::TaggedComponent const &component) override;

  /// Add the given tagged component to all profiles matching the given
  /// ProfileId.
  void add_ior_component_to_profile (
      IOP::TaggedComponent const &component,
      IOP::ProfileId profile_id) override;
  /// @}

  char * manager_id () override;

  PortableInterceptor::AdapterState state () override;

  PortableInterceptor::ObjectReferenceTemplate *adapter_template () override;

  PortableInterceptor::ObjectReferenceFactory *current_factory () override;

  void current_factory (PortableInterceptor::ObjectReferenceFactory *current_factory) override;

  TAO_IORInfo () = delete;
  TAO_IORInfo (TAO_IORInfo const &) = delete;
  TAO_IORInfo &operator= (TAO_IORInfo const &) = delete;
  TAO_IORInfo (TAO_IORInfo &&) = delete;
  TAO_IORInfo &operator= (TAO_IORInfo &&) = delete;

  /// Invalidate this IORInfo instance.
  /**
   * Once the IOR interception points have been invoked, this IORInfo
   * instance is no longer valid.
   */
  void invalidate ();

  /// Inform the this IORInfo object that the
  /// IORInterceptor::components_established() interception point has
  /// been called.
  /**
   * This method is used to inform the IORInfo object when the
   * add_ior_component() and add_ior_component_to_profile() methods
   * are invalid.  They are only valid in the
   * IORInterceptor::establish_components() interception point.
   */
  void components_established ();

protected:
  /// Protected destructor to enforce proper memory management through
  /// the reference counting mechanism.
  ~TAO_IORInfo () override = default;

  /// Check if this IORInfo instance is valid.
  /**
   * Once all IORInterceptor interception points have been called,
   * this IORInfo object is no longer valid.  Throw an exception in
   * that case.
   */
  void check_validity ();

private:
  /// Pointer to POA
  TAO_Root_POA * poa_ {};

  /// True if the IORInterceptor::components_established()
  /// interception point was called.  False otherwise.
  /**
   * This flag is used to prevent the add_ior_component() and
   * add_ior_component_to_profile() methods from being incorrectly
   * called after the IORInterceptor::establish_components()
   * interception point has been called.
   */
  CORBA::Boolean components_established_ {};
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/IORInterceptor/IORInfo.inl"
#endif /* __ACE_INLINE__ */

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"

#endif /* TAO_IOR_INFO_H */
