/**
 *  @file SHMIOP_Profile.h
 *   @brief SHMIOP profile specific processing
 *  @author  Nanbor Wang <nanbor@cs.wustl.edu>
 */

#ifndef TAO_SHMIOP_PROFILE_H
#define TAO_SHMIOP_PROFILE_H

#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined (TAO_HAS_SHMIOP) && (TAO_HAS_SHMIOP != 0)

#include "tao/Strategies/strategies_export.h"
#include "tao/Profile.h"
#include "tao/Strategies/SHMIOP_Endpoint.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_SHMIOP_Profile
 *
 * @brief This class defines the protocol specific attributes required
 * for locating local ORBs over local IPC mechanism to use the
 * shared memory transport.
 *
 * This class defines the SHMIOP profile.
 */
class TAO_Strategies_Export TAO_SHMIOP_Profile : public TAO_Profile
{
public:
  TAO_SHMIOP_Profile () = delete;
  TAO_SHMIOP_Profile (TAO_SHMIOP_Profile const &) = delete;
  TAO_SHMIOP_Profile &operator= (TAO_SHMIOP_Profile const &) = delete;
  TAO_SHMIOP_Profile (TAO_SHMIOP_Profile &&) = delete;
  TAO_SHMIOP_Profile &operator= (TAO_SHMIOP_Profile &&) = delete;
  /// The object key delimiter that SHMIOP uses or expects.
  static constexpr char object_key_delimiter_ {'/'};
  char object_key_delimiter () const override;

  /// Return the char string prefix.
  static char const *prefix ();

  /// Profile constructor, same as above except the object_key has
  /// already been marshaled.
  TAO_SHMIOP_Profile (ACE_MEM_Addr const &addr,
                      TAO::ObjectKey const &object_key,
                      TAO_GIOP_Message_Version const &version,
                      TAO_ORB_Core *orb_core);

  /// Profile constructor, this is the most efficient since it
  /// doesn't require any address resolution processing.
  TAO_SHMIOP_Profile (char const *host,
                      CORBA::UShort port,
                      TAO::ObjectKey const &object_key,
                      ACE_INET_Addr const &addr,
                      TAO_GIOP_Message_Version const &version,
                      TAO_ORB_Core *orb_core);

  explicit TAO_SHMIOP_Profile (TAO_ORB_Core *orb_core);
  /// Destructor is to be called only through @c _decr_refcnt.
  ~TAO_SHMIOP_Profile ();

  /// Template methods, please see Profile.h for documentation.
  char *to_string () const override;
  int encode_endpoints () override;
  TAO_Endpoint *endpoint () override;
  CORBA::ULong endpoint_count () const override;
  CORBA::ULong hash (CORBA::ULong max) override;
  /**
   * Add @c endp to this profile's list of endpoints (it is inserted
   * next to the head of the list).  This profiles takes ownership of
   * @c endp.
   */
  void add_endpoint (TAO_SHMIOP_Endpoint *endp);

protected:
  /// Template methods. Please see tao/Profile.h for documentation.
  int decode_profile (TAO_InputCDR &cdr) override;
  void parse_string_i (char const *string) override;
  void create_profile_body (TAO_OutputCDR &cdr) const override;
  int decode_endpoints () override;
  CORBA::Boolean do_is_equivalent (TAO_Profile const *other_profile) override;

private:
  TAO_SHMIOP_Profile () = delete;
  TAO_SHMIOP_Profile (TAO_SHMIOP_Profile const &) = delete;
  TAO_SHMIOP_Profile &operator= (TAO_SHMIOP_Profile const &) = delete;
  TAO_SHMIOP_Profile (TAO_SHMIOP_Profile &&) = delete;
  TAO_SHMIOP_Profile &operator= (TAO_SHMIOP_Profile &&) = delete;

  /**
   * Head of this profile's list of endpoints.  This endpoint is not
   * dynamically allocated because a profile always contains at least
   * one endpoint.
   *
   * Currently, a profile contains more than one endpoint, i.e.,
   * list contains more than just the head, only when RTCORBA is enabled.
   * However, in the near future, this will be used in nonRT
   * mode as well, e.g., to support TAG_ALTERNATE_IIOP_ADDRESS-style
   * feature.
   * Addressing info of the default endpoint, i.e., head of the list,
   * is transmitted using standard SHMIOP ProfileBody components.  See
   * @c encode_endpoints method documentation above for how the rest of
   * the endpoint list is transmitted.
   */
  TAO_SHMIOP_Endpoint endpoint_;

  /// Number of endpoints in the list headed by @c endpoint_.
  CORBA::ULong count_ {1};
};

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_SHMIOP && TAO_HAS_SHMIOP != 0 */

#include /**/ "ace/post.h"

#endif  /* TAO_SHMIOP_PROFILE_H */
