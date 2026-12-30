#include "orbsvcs/SSLIOP/SSLIOP_Profile.h"
#include "orbsvcs/SSLIOP/ssl_endpointsC.h"
#include "tao/CDR.h"
#include <cstring>
#include <memory>
#include "ace/OS_NS_string.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_SSLIOP_Profile::TAO_SSLIOP_Profile (ACE_INET_Addr const & addr,
                               TAO::ObjectKey const & object_key,
                               TAO_GIOP_Message_Version const & version,
                               TAO_ORB_Core * orb_core,
                               ::SSLIOP::SSL const * ssl_component)
  : TAO_IIOP_Profile (addr,
                      object_key,
                      version,
                      orb_core),
  ssl_endpoint_ (ssl_component, nullptr),
  ssl_only_ (0)
{
  this->ssl_endpoint_.iiop_endpoint (std::addressof (this->endpoint_), true);
}

TAO_SSLIOP_Profile::TAO_SSLIOP_Profile (char const * host,
                               CORBA::UShort port,
                               TAO::ObjectKey const & object_key,
                               ACE_INET_Addr const & addr,
                               TAO_GIOP_Message_Version const & version,
                               TAO_ORB_Core * orb_core,
                               ::SSLIOP::SSL const * ssl_component)
  : TAO_IIOP_Profile (host,
                      port,
                      object_key,
                      addr,
                      version,
                      orb_core),
  ssl_endpoint_ (ssl_component, nullptr),
  ssl_only_ (0)
{
  this->ssl_endpoint_.iiop_endpoint (std::addressof (this->endpoint_), true);
}

TAO_SSLIOP_Profile::TAO_SSLIOP_Profile (TAO_ORB_Core * orb_core,
                               ::SSLIOP::SSL const * ssl_component)
  : TAO_IIOP_Profile (orb_core),
    ssl_endpoint_ (ssl_component, nullptr),
    ssl_only_ (0)
{
  this->ssl_endpoint_.iiop_endpoint (std::addressof (this->endpoint_), true);
}

TAO_SSLIOP_Profile::TAO_SSLIOP_Profile (TAO_ORB_Core * orb_core, bool ssl_only)
  : TAO_IIOP_Profile (orb_core),
    ssl_endpoint_ (nullptr, nullptr),
    ssl_only_ (ssl_only)
{
  this->ssl_endpoint_.iiop_endpoint (std::addressof (this->endpoint_), true);
}

TAO_SSLIOP_Profile::~TAO_SSLIOP_Profile ()
{
  // Clean up the list of endpoints since we own it.
  // Skip the head, since it is not dynamically allocated.
  TAO_Endpoint *tmp {};

  for (TAO_Endpoint *next = this->ssl_endpoint_.next ();
       next != nullptr;
       next = tmp)
    {
      tmp = next->next ();
      delete next;
    }
}

// return codes:
// -1 -> error
//  0 -> can't understand this version
//  1 -> success.
int
TAO_SSLIOP_Profile::decode (TAO_InputCDR & cdr)
{
  int r = this->TAO_IIOP_Profile::decode (cdr);
  if (r != 1)
  {
    return r;
  }

  // Attempt to decode SSLIOP::SSL tagged component.  It may not be
  // there if we are dealing with pure IIOP profile.
  bool ssl_component_found {};
  IOP::TaggedComponent component;
  component.tag = ::SSLIOP::TAG_SSL_SEC_TRANS;

  if (this->tagged_components ().get_component (component))
    {
      TAO_InputCDR cdr_component (reinterpret_cast<char const *> (component.component_data.get_buffer ()),
                                  component.component_data.length ());
      CORBA::Boolean byte_order {};
      if ((cdr_component >> ACE_InputCDR::to_boolean (byte_order)) == 0)
      {
        return -1;
      }
      cdr_component.reset_byte_order (static_cast<int> (byte_order));

      if (cdr_component >> this->ssl_endpoint_.ssl_component_)
      {
        ssl_component_found = true;
      }
      else
      {
        return -1;
      }
    }

  // Since IIOP portion of the profile has already been decoded, we
  // know how many endpoints it should contain and can finish
  // initialization accordingly.
  if (this->count_ < 2)
    {
      // This profile contains only one endpoint.  Finish initializing
      // it.
      this->ssl_endpoint_.iiop_endpoint (std::addressof (this->endpoint_), true);
      this->ssl_endpoint_.priority (this->endpoint_.priority ());
      return 1;
    }
  else
    {
      // This profile contains more than one endpoint.
      if (ssl_component_found)
        {
          // It is true ssl profile, i.e., not just IIOP, so must have
          // ssl endpoints encoded.

          if (this->decode_tagged_endpoints () == -1)
          {
            return -1;
          }

          return 1;
        }
      else
        {
          // IIOP profile - doesn't have ssl endpoints encoded.  We
          // must create 'dummy' ssl endpoint list anyways, in order to
          // make iiop endpoints accessable and usable. Since we've
          // already got one ssliop endpoint, only add the extra
          // endpoints (count_ - 1).
          for (size_t i {};
               i < this->count_ -1;
               ++i)
            {
              TAO_SSLIOP_Endpoint *endpoint {};
              ACE_NEW_RETURN (endpoint,
                              TAO_SSLIOP_Endpoint (nullptr, nullptr),
                              -1);
              this->add_endpoint (endpoint);
            }

          // Now that we have a complete list of ssl endpoins, we can
          // connect them with their iiop counterparts.
          TAO_IIOP_Endpoint *iiop_endp = std::addressof (this->endpoint_);

          for (TAO_SSLIOP_Endpoint * ssl_endp = std::addressof (this->ssl_endpoint_);
               ssl_endp != nullptr;
               ssl_endp = ssl_endp->next_)
            {
              ssl_endp->iiop_endpoint (iiop_endp, true);
              ssl_endp->priority (iiop_endp->priority ());
              iiop_endp = iiop_endp->next_;
            }

          return 1;
        }
    }
}

CORBA::Boolean
TAO_SSLIOP_Profile::do_is_equivalent (TAO_Profile const * other_profile)
{
  TAO_SSLIOP_Profile const *op =
    dynamic_cast<TAO_SSLIOP_Profile const *> (other_profile);

  // Make sure we have a TAO_SSLIOP_Profile.
  if (op == nullptr)
  {
    return false;
  }

  // Now verify TAO_SSLIOP_Endpoint equivalence.
  TAO_SSLIOP_Endpoint const *other_endp = std::addressof (op->ssl_endpoint_);
  for (TAO_SSLIOP_Endpoint *endp = std::addressof (this->ssl_endpoint_);
       endp != nullptr;
       endp = endp->next_)
    {
      if (endp->is_equivalent (other_endp))
      {
        other_endp = other_endp->next_;
      }
      else
      {
        return false;
      }
    }

  return true;
}

TAO_Endpoint*
TAO_SSLIOP_Profile::endpoint ()
{
  return std::addressof (this->ssl_endpoint_);
}

void
TAO_SSLIOP_Profile::add_endpoint (TAO_SSLIOP_Endpoint * endp)
{
  endp->next_ = this->ssl_endpoint_.next_;
  this->ssl_endpoint_.next_ = endp;

  // We do not want to add our IIOP endpoint counterpart when we are
  // decoding a profile, and IIOP endpoints have been added before we
  // even get to SSLIOP-specific decoding.
  if (endp->iiop_endpoint () != nullptr)
  {
    this->TAO_IIOP_Profile::add_endpoint (endp->iiop_endpoint ());
  }
}

int
TAO_SSLIOP_Profile::encode_endpoints ()
{
  // If we have more than one endpoint, we encode info about others
  // into a tagged component for wire transfer.
  if (this->count_ > 1)
    {
      // Encode all endpoints except the first one, since it is always
      // transferred through standard profile component.

      // Create a data structure and fill it with endpoint info for wire
      // transfer.
      TAO_SSLEndpointSequence endpoints;
      endpoints.length (this->count_ - 1);

      TAO_SSLIOP_Endpoint const *endpoint = this->ssl_endpoint_.next_;
      for (CORBA::ULong i {}; i < this->count_ - 1; ++i)
        {
          endpoints[i] = endpoint->ssl_component ();
          endpoint = endpoint->next_;
        }

      // Encode the data structure.
      TAO_OutputCDR out_cdr;
      if (((out_cdr << ACE_OutputCDR::from_boolean (TAO_ENCAP_BYTE_ORDER))
           == 0)
          || (out_cdr << endpoints) == 0)
      {
        return -1;
      }

      CORBA::ULong const length = static_cast<CORBA::ULong> (out_cdr.total_length ());

      IOP::TaggedComponent tagged_component;
      tagged_component.tag = TAO::TAG_SSL_ENDPOINTS;
      tagged_component.component_data.length (length);
      CORBA::Octet *buf =
        tagged_component.component_data.get_buffer ();

      for (ACE_Message_Block const *iterator = out_cdr.begin ();
           iterator != nullptr;
           iterator = iterator->cont ())
        {
          CORBA::ULong const i_length = static_cast<CORBA::ULong> (iterator->length ());
          std::memcpy (buf, iterator->rd_ptr (), i_length);

          buf += i_length;
        }

      // Add component with encoded endpoint data to this profile's
      // TaggedComponents.
      tagged_components_.set_component (tagged_component);
    }

  return this->TAO_IIOP_Profile::encode_endpoints ();
}

int
TAO_SSLIOP_Profile::decode_tagged_endpoints ()
{
  IOP::TaggedComponent tagged_component;
  tagged_component.tag = TAO::TAG_SSL_ENDPOINTS;

  if (this->tagged_components_.get_component (tagged_component))
    {
      CORBA::Octet const *buf =
        tagged_component.component_data.get_buffer ();

      TAO_InputCDR in_cdr (reinterpret_cast<char const* > (buf),
                           tagged_component.component_data.length ());

      // Extract the Byte Order.
      CORBA::Boolean byte_order;
      if ((in_cdr >> ACE_InputCDR::to_boolean (byte_order)) == 0)
      {
        return -1;
      }
      in_cdr.reset_byte_order (static_cast<int> (byte_order));

      // Extract endpoints sequence.
      TAO_SSLEndpointSequence endpoints;
      if ((in_cdr >> endpoints) == 0)
      {
        return -1;
      }

      // Use information extracted from the tagged component to
      // populate the profile.  Begin from the end of the sequence to
      // preserve endpoint order, since <add_endpoint> method reverses
      // the order of endpoints in the list.
      for (CORBA::ULong i = endpoints.length () - 1;
           (i + 1) != 0;
           --i)
        {
          TAO_SSLIOP_Endpoint *endpoint {};
          ACE_NEW_RETURN (endpoint,
                          TAO_SSLIOP_Endpoint (nullptr, nullptr),
                          -1);
          endpoint->ssl_component_ = endpoints[i];
          this->add_endpoint (endpoint);
        }

      // Now that we have a complete list of ssl endpoins, we can
      // connect them with their iiop counterparts, which have been
      // extracted/chained during the IIOP profile decoding.
      TAO_IIOP_Endpoint *iiop_endp = std::addressof (this->endpoint_);

      for (TAO_SSLIOP_Endpoint * ssl_endp = std::addressof (this->ssl_endpoint_);
           ssl_endp != nullptr;
           ssl_endp = ssl_endp->next_)
        {
          ssl_endp->iiop_endpoint (iiop_endp, true);
          ssl_endp->priority (iiop_endp->priority ());
          iiop_endp = iiop_endp->next_;
        }

      return 0;
    }

  // Since this method is only called if we are expecting
  // TAO_TAG_SSL_ENDPOINTS component, failure to find it is an error.
  return -1;
}

void
TAO_SSLIOP_Profile::parse_string (char const * ior)
{
   TAO_IIOP_Profile::parse_string (ior);

   this->ssl_endpoint_.iiop_endpoint (std::addressof (this->endpoint_), true);

   if( ssl_only_)
   {
      this->ssl_endpoint_.ssl_component_.port = this->endpoint_.port_;

      // Note that the Security::NoProtection bit is cleared since we
      // are sure the server supports SSL (we're told so)
      ACE_CLR_BITS (this->ssl_endpoint_.ssl_component_.target_supports,
            Security::NoProtection);
   }
}

void
TAO_SSLIOP_Profile::remove_endpoint (TAO_SSLIOP_Endpoint *endp)
{
  if (endp == nullptr)
  {
    return;
  }

  // special handling for the target matching the base endpoint
  if (endp == std::addressof (this->ssl_endpoint_))
    {
      if (--this->count_ > 0)
        {
          TAO_SSLIOP_Endpoint* ssl_n = this->ssl_endpoint_.next_;
          this->ssl_endpoint_ = *ssl_n;
          // since the assignment operator does not copy the next_
          // pointer, we must do it by hand
          this->ssl_endpoint_.next_ = ssl_n->next_;
          delete ssl_n;
          TAO_IIOP_Endpoint *n = this->endpoint_.next_;
          this->endpoint_ = *n;
          this->endpoint_.next_ = n->next_;
          delete n;
        }
      return;
    }

  TAO_SSLIOP_Endpoint* last = std::addressof (this->ssl_endpoint_);
  TAO_SSLIOP_Endpoint* cur = this->ssl_endpoint_.next_;

  while (cur != nullptr)
  {
    if (cur == endp)
    {
      break;
    }
    last = cur;
    cur = cur->next_;
  }

  if (cur != nullptr)
  {
    TAO_IIOP_Endpoint *base = cur->iiop_endpoint();
    last->iiop_endpoint(base->next_, true);
    last->next_ = cur->next_;
    cur->next_ = nullptr;
    --this->count_;
    delete cur;
  }
}

void
TAO_SSLIOP_Profile::remove_generic_endpoint (TAO_Endpoint *ep)
{
  this->remove_endpoint(dynamic_cast<TAO_SSLIOP_Endpoint *>(ep));
}

TAO_END_VERSIONED_NAMESPACE_DECL
