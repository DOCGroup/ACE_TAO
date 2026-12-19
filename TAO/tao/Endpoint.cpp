#include "tao/Endpoint.h"
#include "tao/ORB_Core.h"
#include <charconv>
#include <cstring>

#if !defined (__ACE_INLINE__)
#include "tao/Endpoint.inl"
#endif /* __ACE_INLINE__ */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

int
TAO_Endpoint::format_host_port (char *buffer, size_t length, char const *host, CORBA::UShort port, bool bracket_host)
{
  char digits[sizeof ("65535")];
  char *const end = std::to_chars (digits, digits + sizeof (digits) - 1, port).ptr;
  *end = '\0';
  size_t const port_length = end - digits;
  size_t const overhead = port_length + (bracket_host ? sizeof ("[]:") : sizeof (":"));
  size_t const host_length = std::strlen (host);
  if (length < overhead || host_length > length - overhead)
    {
      return -1;
    }

  if (bracket_host)
    {
      *buffer++ = '[';
    }
  std::memcpy (buffer, host, host_length);
  buffer += host_length;
  if (bracket_host)
    {
      *buffer++ = ']';
    }
  *buffer++ = ':';
  std::memcpy (buffer, digits, port_length + 1);
  return 0;
}

TAO_Endpoint *
TAO_Endpoint::next_filtered (TAO_ORB_Core *, TAO_Endpoint *root)
{
  if (root == nullptr)
  {
    return this;
  }
  return this->next ();
}

TAO_END_VERSIONED_NAMESPACE_DECL
