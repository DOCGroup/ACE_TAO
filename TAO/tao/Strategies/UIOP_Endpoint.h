
/**
 * @file UIOP_Endpoint.h
 * @brief UIOP implementation of PP Framework Endpoint interface.
 * @author  Marina Spivak <marina@cs.wustl.edu>
 */

#ifndef TAO_UIOP_ENDPOINT_H
#define TAO_UIOP_ENDPOINT_H
#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

# if TAO_HAS_UIOP == 1

#include "tao/Strategies/strategies_export.h"
#include "tao/Endpoint.h"
#include "ace/UNIX_Addr.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_UIOP_Endpoint
 *
 * @brief TAO_UIOP_Endpoint
 *
 * UIOP-specific implementation of PP Framework Endpoint interface.
 */
class TAO_Strategies_Export TAO_UIOP_Endpoint : public TAO_Endpoint
{
public:
  TAO_UIOP_Endpoint (TAO_UIOP_Endpoint const &) = delete;
  TAO_UIOP_Endpoint &operator= (TAO_UIOP_Endpoint const &) = delete;
  TAO_UIOP_Endpoint (TAO_UIOP_Endpoint &&) = delete;
  TAO_UIOP_Endpoint &operator= (TAO_UIOP_Endpoint &&) = delete;
  friend class TAO_UIOP_Profile;

  TAO_UIOP_Endpoint ();

  TAO_UIOP_Endpoint (ACE_UNIX_Addr const &addr,
                     CORBA::Short priority = TAO_INVALID_PRIORITY);
  ~TAO_UIOP_Endpoint () override = default;

  // See Endpoint.h for the base interface.
  TAO_Endpoint *next () override;
  int addr_to_string (char *buffer, size_t length) override;
  TAO_Endpoint *duplicate () override;

  /// @name TAO_Endpoint methods
  /// @{

  /// Return true if this endpoint is equivalent to @a other_endpoint.  Two
  /// endpoints are equivalent if their rendezvous points are the same.
  CORBA::Boolean is_equivalent (TAO_Endpoint const *other_endpoint) override;

  /// Return a hash value for this object.
  CORBA::ULong hash () override;
  /// @}

  /// @name UIOP-specific methods
  /// @{

  /// Return a reference to the @c object_addr.
  ACE_UNIX_Addr const &object_addr () const;

  /// Return a pointer to the rendezvous point string.
  /// This object maintains ownership of the returned string.
  char const *rendezvous_point () const;
  /// @}

private:
  TAO_UIOP_Endpoint (TAO_UIOP_Endpoint const &) = delete;
  TAO_UIOP_Endpoint &operator= (TAO_UIOP_Endpoint const &) = delete;
  TAO_UIOP_Endpoint (TAO_UIOP_Endpoint &&) = delete;
  TAO_UIOP_Endpoint &operator= (TAO_UIOP_Endpoint &&) = delete;

  /// Cached instance of @c ACE_UNIX_Addr for use in making
  /// invocations, etc.
  ACE_UNIX_Addr object_addr_;

  /// UIOP Endpoints can be strung into a list.  Return the next
  /// endpoint in the list, if any.
  TAO_UIOP_Endpoint *next_ {};
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/Strategies/UIOP_Endpoint.inl"
#endif /* __ACE_INLINE__ */

# endif  /* TAO_HAS_UIOP == 1 */

#include /**/ "ace/post.h"
#endif  /* TAO_UIOP_ENDPOINT_H */
