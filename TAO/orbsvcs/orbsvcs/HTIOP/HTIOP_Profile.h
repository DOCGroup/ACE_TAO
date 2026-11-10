/**
 *  @file HTIOP_Profile.h
 *   @brief HTIOP profile specific processing
 *  @author  Fred Kuhns <fredk@cs.wustl.edu>
 */

#ifndef HTIOP_PROFILE_H
#define HTIOP_PROFILE_H
#include /**/ "ace/pre.h"

#include "tao/Profile.h"
#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/Object_KeyC.h"
#include "orbsvcs/HTIOP/HTIOP_Endpoint.h"

#include "ace/Synch.h"

#if !defined (OCI_TAG_HTIOP_PROFILE)
# define OCI_TAG_HTIOP_PROFILE 0x4f434902U
#endif

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  namespace HTIOP
  {
    // TAO HTIOP_Profile concrete Profile definitions
    /**
     * @class HTIOP_Profile
     *
     * @brief This class defines the protocol specific attributes required
     * for locating ORBs over a TCP/IP network.
     *
     * This class defines the HTIOP profile as specified in the CORBA
     * specification.
     */
    class HTIOP_Export Profile : public TAO_Profile
    {
    public:
      /// The object key delimiter that HTIOP uses or expects.
      static char const object_key_delimiter_;
      char object_key_delimiter () const override;

      /// Return the char string prefix.
      static char const *prefix ();

      /// Profile constructor, same as above except the object_key has
      /// already been marshaled.
      Profile (ACE::HTBP::Addr const &addr,
               TAO::ObjectKey const &object_key,
               TAO_GIOP_Message_Version const &version,
               TAO_ORB_Core *orb_core);

      ///  Profile constructor, this is the most efficient since it
      /// doesn't require any address resolution processing.
      Profile (char const *host,
               CORBA::UShort port,
               char const *htid,
               TAO::ObjectKey const &object_key,
               ACE::HTBP::Addr const &addr,
               TAO_GIOP_Message_Version const &version,
               TAO_ORB_Core *orb_core);

      /// Profile constructor, default.
      explicit Profile (TAO_ORB_Core *orb_core);
      Profile (Profile const&) = delete;
      Profile (Profile&&) = delete;
      Profile& operator= (Profile const&) = delete;
      Profile& operator= (Profile&&) = delete;

      /// Destructor is to be called only through <_decr_refcnt>.
      ~Profile () override;
      Profile (Profile const&) = delete;
      Profile (Profile&&) = delete;
      Profile& operator= (Profile const&) = delete;
      Profile& operator= (Profile&&) = delete;

      /**
       * Return a string representation for this profile.
       * client must deallocate memory.
       * This is used to create url-style reference.  Only one
       * endpoint is included into the string.
       */
      char * to_string () const override;

      /**
       * Endpoints are transmitted using TAO-proprietory tagged component.
       * Component tag is TAO_TAG_ENDPOINTS and component data is an
       * encapsulation of a sequence of structs, each representing a
       * single endpoint.  Data format is specified in iiop_endpoins.pidl.
       */
      int encode_endpoints () override;

      /// Return pointer to the head of this profile's endpoints list.
      TAO_Endpoint *endpoint () override;

      /// Return how many endpoints this profile contains.
      CORBA::ULong endpoint_count () const override;

      /**
       * Add @a endp to this profile's list of endpoints (it is inserted
       * next to the head of the list).  This profiles takes ownership of
       * @a endp.
       */
      void add_endpoint (Endpoint *endp);

      /// Return a hash value for this object.
      CORBA::ULong hash (CORBA::ULong max) override;

    protected:
      /// Template methods. Please see Profile.h for the documentation.
      int decode_profile (TAO_InputCDR &cdr) override;
      int decode_endpoints () override;
      void parse_string_i (char const *string) override;
      void create_profile_body (TAO_OutputCDR &cdr) const override;
      CORBA::Boolean do_is_equivalent (TAO_Profile const *other_profile) override;

    protected:
      /**
       * Head of this profile's list of endpoints.  This endpoint is not
       * dynamically allocated because a profile always contains at least
       * one endpoint.
       *
       * Addressing info of the default endpoint, i.e., head of the list,
       * is transmitted using standard HTIOP ProfileBody components.  See
       * @c encode_endpoints() method documentation above for how the rest of
       * the endpoint list is transmitted.
       */
      Endpoint endpoint_;

      /// Number of endpoints in the list headed by @c endpoint_.
      CORBA::ULong count_;
    };
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif  /* HTIOP_PROFILE_H */
