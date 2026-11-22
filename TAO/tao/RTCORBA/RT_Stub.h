/**
 *  @file RT_Stub.h
 *  @brief This file contains the declaration for the RTCORBA Stub.
 *  @author  Angelo Corsaro <corsaro@cs.wustl.edu>
 *  @author  Frank Hunleth <fhunleth@cs.wustl.edu>
 */

#ifndef TAO_RT_STUB_H_
#define TAO_RT_STUB_H_

#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if defined (TAO_HAS_CORBA_MESSAGING) && TAO_HAS_CORBA_MESSAGING != 0

#include "tao/RTCORBA/rtcorba_export.h"

#include "tao/Stub.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_PriorityModelPolicy;
class TAO_PriorityBandedConnectionPolicy;
class TAO_ClientProtocolPolicy;
class TAO_PrivateConnectionPolicy;

/**
 * @class TAO_RT_Stub
 *
 * This class represent a stub with extended functionality, which are needed
 * for RTCORBA.
 */
class TAO_RTCORBA_Export TAO_RT_Stub : public TAO_Stub
{
public:
  TAO_RT_Stub () = delete;
  TAO_RT_Stub (TAO_RT_Stub const &) = delete;
  TAO_RT_Stub (TAO_RT_Stub &&) = delete;
  TAO_RT_Stub &operator = (TAO_RT_Stub const &) = delete;
  TAO_RT_Stub &operator = (TAO_RT_Stub &&) = delete;
  TAO_RT_Stub (char const *repository_id,
               TAO_MProfile const &profiles,
               TAO_ORB_Core *orb_core);
  ~TAO_RT_Stub () override;

#if (TAO_HAS_CORBA_MESSAGING == 1)

  /**
   * Returns the effective policy if @a type is a known client-exposed
   * policy type.  Returns the effective override for all other policy
   * types.
   */
  CORBA::Policy_ptr get_policy (CORBA::PolicyType type) override;

  CORBA::Policy_ptr get_cached_policy (TAO_Cached_Policy_Type type) override;

  TAO_Stub* set_policy_overrides (CORBA::PolicyList const & policies,
                                  CORBA::SetOverrideType set_add) override;

#endif /* TAO_HAS_CORBA_MESSAGING */

private:
  /// Helper method used to parse the policies.
  void parse_policies ();

  void exposed_priority_model (CORBA::Policy_ptr policy);

  void exposed_priority_banded_connection (CORBA::Policy_ptr policy);

  void exposed_client_protocol (CORBA::Policy_ptr policy);

  /// Returns the CORBA::Policy (which will be narrowed to be
  /// used as RTCORBA::PriorityModelPolicy) exported
  /// in object's IOR.
  CORBA::Policy_ptr exposed_priority_model ();

  /// Returns the CORBA::Policy (which will be narrowed and used
  /// as RTCORBA::PriorityBandedConnectionPolicy) exported
  /// in object's IOR.
  CORBA::Policy_ptr exposed_priority_banded_connection ();

  /// Returns the CORBA::Policy (which will be narrowed and used
  /// as RTCORBA::ClientProtocolPolicy) exported
  /// in object's IOR.
  CORBA::Policy_ptr exposed_client_protocol ();

  /**
   * Methods for obtaining effective policies.
   *
   * The effective policy is the one that would be used for a request. It is
   * determined by obtaining the effective override for a policy type and
   * reconciling it with the policy value exported in the object's IOR.
   */

  CORBA::Policy_ptr effective_priority_banded_connection ();
  CORBA::Policy_ptr effective_client_protocol ();

  /// These attributes cache policies and avoid reparsing the MProfile policy
  /// list for each policy query.

  CORBA::Policy_var priority_model_policy_;

  CORBA::Policy_var priority_banded_connection_policy_;

  CORBA::Policy_var client_protocol_policy_;

  bool are_policies_parsed_ {};

private:
  TAO_RT_Stub () = delete;
  TAO_RT_Stub (TAO_RT_Stub const &) = delete;
  TAO_RT_Stub (TAO_RT_Stub &&) = delete;
  TAO_RT_Stub &operator = (TAO_RT_Stub const &) = delete;
  TAO_RT_Stub &operator = (TAO_RT_Stub &&) = delete;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_CORBA_MESSAGING && TAO_HAS_CORBA_MESSAGING != 0 */

#include /**/ "ace/post.h"

#endif /* TAO_RT_STUB_FACTORY_H_ */
