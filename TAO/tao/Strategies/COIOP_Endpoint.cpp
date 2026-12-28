#include "tao/Strategies/COIOP_Endpoint.h"

#if defined (TAO_HAS_COIOP) && (TAO_HAS_COIOP != 0)

#include "tao/Strategies/COIOP_Connection_Handler.h"
#include "tao/debug.h"
#include "tao/ORB_Constants.h"

#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_string.h"

#if !defined (__ACE_INLINE__)
# include "tao/Strategies/COIOP_Endpoint.inl"
#endif /* __ACE_INLINE__ */

#include "ace/os_include/os_netdb.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_COIOP_Endpoint::TAO_COIOP_Endpoint (ACE_Utils::UUID const& uuid)
  : TAO_Endpoint (TAO_TAG_COIOP_PROFILE)
    , uuid_ (uuid)
{
}

TAO_COIOP_Endpoint::TAO_COIOP_Endpoint ()
  : TAO_Endpoint (TAO_TAG_COIOP_PROFILE),
    uuid_ ()
{
}

int
TAO_COIOP_Endpoint::addr_to_string (char *buffer, size_t length)
{
  ACE_CString const * const str = uuid_.to_string ();
  size_t const actual_len =
    str->length ();

  if (length < actual_len)
    {
      return -1;
    }

  ACE_OS::sprintf (buffer, "%s",
                   str->c_str());

  return 0;
}

TAO_Endpoint *
TAO_COIOP_Endpoint::next ()
{
  return nullptr;
}

TAO_Endpoint *
TAO_COIOP_Endpoint::duplicate ()
{
  TAO_COIOP_Endpoint *endpoint {};

  ACE_NEW_RETURN (endpoint,
                  TAO_COIOP_Endpoint (this->uuid_),
                  nullptr);

  return endpoint;
}

CORBA::Boolean
TAO_COIOP_Endpoint::is_equivalent (TAO_Endpoint const *other_endpoint)
{
  TAO_Endpoint *endpt = const_cast<TAO_Endpoint *> (other_endpoint);

  TAO_COIOP_Endpoint *endpoint = dynamic_cast<TAO_COIOP_Endpoint *> (endpt);
  if (endpoint == nullptr)
    {
      return false;
    }

  return (this->uuid_ == endpoint->uuid_);
}

CORBA::ULong
TAO_COIOP_Endpoint::hash ()
{
  if (this->hash_val_ != 0)
    {
      return this->hash_val_;
    }

  {
    ACE_GUARD_RETURN (TAO_SYNCH_MUTEX,
                      guard,
                      this->addr_lookup_lock_,
                      this->hash_val_);
    // .. DCL
    if (this->hash_val_ != 0)
      {
        return this->hash_val_;
      }

    ACE_CString const *stringval = this->uuid_.to_string ();
    this->hash_val_ =
      stringval->hash ();
  }

  return this->hash_val_;
}

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_COIOP && TAO_HAS_COIOP != 0 */
