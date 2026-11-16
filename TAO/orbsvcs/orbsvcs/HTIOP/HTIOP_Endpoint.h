/**
 *  @file HTIOP_Endpoint.h
 *   @brief HTIOP implementation of PP Framework Endpoint interface.
 *  @author  Marina Spivak <marina@cs.wustl.edu>
 */
//=============================================================================

#ifndef HTIOP_ENDPOINT_H
#define HTIOP_ENDPOINT_H
#include /**/ "ace/pre.h"

#include "orbsvcs/HTIOP/HTIOP_Export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/HTBP/HTBP_Addr.h"

#include "tao/Endpoint.h"
#include "tao/ORB.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  namespace HTIOP
  {
    class Connection_Handler;

    /**
     * @class Endpoint
     *
     * @brief Endpoint
     *
     * HTIOP-specific implementation of PP Framework Endpoint interface.
     */
    class HTIOP_Export Endpoint : public TAO_Endpoint
    {
    public:
      friend class Profile;
      friend class TAO_SSLIOP_Profile;

      Endpoint ();

      /// Constructor.  This is the most efficient constructor since it
      /// does not require any address resolution processing.
      Endpoint (char const *host,
                CORBA::UShort port,
                char const *htid,
                ACE::HTBP::Addr const &addr);

      Endpoint (ACE::HTBP::Addr const &addr,
                int use_dotted_decimal_addresses);

      /// Constructor.  This constructor is used when decoding endpoints.
      Endpoint (char const *host,
                CORBA::UShort port,
                char const *htid);
      ~Endpoint () override;
      Endpoint (Endpoint const&) = delete;
      Endpoint (Endpoint&&) = delete;
      Endpoint& operator= (Endpoint const&) = delete;
      Endpoint& operator= (Endpoint&&) = delete;

      /// Constructor.  This is the most efficient constructor since it
      /// does not require any address resolution processing.
      Endpoint (const char *host,
                CORBA::UShort port,
                const char *htid,
                const ACE::HTBP::Addr &addr);

      Endpoint (const ACE::HTBP::Addr &addr,
                int use_dotted_decimal_addresses);

      /// Constructor.  This constructor is used when decoding endpoints.
      Endpoint (const char *host,
                CORBA::UShort port,
                const char *htid);

      ~Endpoint () override;

      /// @name TAO_Endpoint overrides
      /// @{
      TAO_Endpoint *next () override;
      int addr_to_string (char *buffer, size_t length) override;
      virtual void reset_hint ();

      /// Makes a copy of @c *this.
      TAO_Endpoint *duplicate () override;

      /// Return true if this endpoint is equivalent to @a other_endpoint.  Two
      /// endpoints are equivalent if their port and host are the same.
      CORBA::Boolean is_equivalent (TAO_Endpoint const *other_endpoint) override;

      /// Return a hash value for this object.
      CORBA::ULong hash () override;
      /// @}

      /// @name HTIOP_Endpoint-specific methods
      /// @{
      /// Return a reference to the <object_addr>.
      const ACE::HTBP::Addr &object_addr () const;

      /// Return a pointer to the host string.  This object maintains
      /// ownership of this string.
      char const *host () const;

      /// Copy the string @a h into @c host_ and return the resulting pointer.
      /// This object maintains ownership of this string.
      char const *host (char const *h);

      /// Return the port number.
      CORBA::UShort port () const;

      /// Set the port number.
      CORBA::UShort port (CORBA::UShort p);

      /// Return a pointer to the host string.  This object maintains
      /// ownership of this string.
      char const *htid () const;

      /// Copy the string @a h into @c host_ and return the resulting pointer.
      /// This object maintains ownership of this string.
      const char *htid (const char *h);
      /// @}

      //Connection_Handler *&hint ();
      // Access to our <hint_>.

    private:
      /// Helper method for setting INET_Addr.
      int set (ACE::HTBP::Addr const &addr,
               int use_dotted_decimal_addresses);

      /// String representing the host name.
      CORBA::String_var host_;

      /// TCP port number.
      CORBA::UShort port_;

      CORBA::String_var htid_;

      /// Cached instance of @c ACE::HTBP::Addr for use in making
      /// invocations, etc.
      ACE::HTBP::Addr object_addr_;

      /// Flag to indicate if the address has been resolved and set.
      int object_addr_set_;

      /// HTIOP Endpoints can be strung into a list.  Return the next
      /// endpoint in the list, if any.
      Endpoint *next_;
    };
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "orbsvcs/HTIOP/HTIOP_Endpoint.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif  /* HTIOP_PROFILE_H */
