#if defined (TAO_HAS_IIOP) && (TAO_HAS_IIOP == 0)

#include "ace/OS_main.h"

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  return 0;
}

#else /* TAO_HAS_IIOP */

#include "tao/IIOP_Profile.h"
#include "tao/IIOP_EndpointsC.h"

#include <cstring>
#include <memory>

struct IIOP_Profile_Deleter
{
  void operator() (TAO_IIOP_Profile *profile) const
  {
    if (profile != nullptr)
    {
      profile->_decr_refcnt ();
    }
  }
};

static bool
test_address_buffer (char const *host, CORBA::UShort port, char const *expected)
{
  TAO_IIOP_Endpoint endpoint (host, port, TAO_INVALID_PRIORITY);
  size_t const required = std::strlen (expected) + 1;
  char buffer[64] = "untouched";
  return required <= sizeof (buffer) && endpoint.addr_to_string (buffer, required - 1) == -1 &&
         std::strcmp (buffer, "untouched") == 0 && endpoint.addr_to_string (buffer, required) == 0 &&
         std::strcmp (buffer, expected) == 0;
}

static bool
round_trip (TAO_IIOP_Profile const &source, TAO_IIOP_Profile &destination)
{
  TAO_OutputCDR stream;
  source.encode (stream);
  TAO_InputCDR input (stream);
  CORBA::Boolean byte_order {};
  if (!input.skip_ulong () || !input.skip_ulong () || !input.read_boolean (byte_order))
    {
      return false;
    }
  input.reset_byte_order (byte_order);
  return destination.decode (input) == 1;
}

static bool
test_rt_endpoints (TAO_IIOP_Profile &profile)
{
#if defined (ACE_HAS_IPV6)
  TAO_IIOP_Endpoint *const last = static_cast<TAO_IIOP_Endpoint *> (profile.endpoint ()->next ()->next ());
  last->host ("fe80::2%test");
  char const *const expected_host = "fe80::2";
#else
  char const *const expected_host = "localhost";
#endif
  if (profile.encode_endpoints () != 0)
    {
      return false;
    }
  IOP::TaggedComponent component;
  component.tag = TAO_TAG_ENDPOINTS;
  if (!profile.tagged_components ().get_component (component))
    {
      return false;
    }
  TAO_InputCDR input (reinterpret_cast<char const *> (component.component_data.get_buffer ()),
                      component.component_data.length ());
  CORBA::Boolean byte_order {};
  if (!input.read_boolean (byte_order))
    {
      return false;
    }
  input.reset_byte_order (byte_order);
  TAO::IIOPEndpointSequence endpoints;
  return (input >> endpoints) && input.length () == 0 && endpoints.length () == 3 &&
         endpoints[0].port == 9238 && endpoints[1].port == 9239 && endpoints[1].priority == 1 &&
         endpoints[2].port == 9240 && endpoints[2].priority == 2 &&
         std::strcmp (endpoints[2].host.in (), expected_host) == 0;
}

#if defined (ACE_HAS_IPV6)
static bool
test_replaced_host ()
{
  TAO_IIOP_Endpoint endpoint ("fe80::1%test", 9241, TAO_INVALID_PRIORITY);
  char address[64] {};
  if (endpoint.addr_to_string (address, sizeof (address)) != 0 ||
      std::strcmp (address, "[fe80::1%test]:9241") != 0)
    {
      return false;
    }
  endpoint.host ("localhost");
  return endpoint.addr_to_string (address, sizeof (address)) == 0 &&
         std::strcmp (address, "localhost:9241") == 0;
}

static bool
test_scoped_alternate (TAO_ORB_Core *orb_core)
{
  std::unique_ptr<TAO_IIOP_Profile, IIOP_Profile_Deleter> const profile {new TAO_IIOP_Profile (orb_core)};
  profile->add_endpoint (new TAO_IIOP_Endpoint ("fe80::1%test", 9241, TAO_INVALID_PRIORITY));
  IOP::TaggedComponent component;
  component.tag = IOP::TAG_ALTERNATE_IIOP_ADDRESS;
  if (profile->encode_alternate_endpoints () != 0 || !profile->tagged_components ().get_component (component))
    {
      return false;
    }

  TAO_InputCDR input (reinterpret_cast<char const *> (component.component_data.get_buffer ()),
                      component.component_data.length ());
  CORBA::Boolean byte_order {};
  if (!input.read_boolean (byte_order))
    {
      return false;
    }
  input.reset_byte_order (byte_order);
  CORBA::String_var host;
  CORBA::UShort port {};
  return (input >> host.out ()) && (input >> port) && std::strcmp (host.in (), "fe80::1") == 0 &&
         port == 9241 && input.length () == 0;
}
#endif

int ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  CORBA::ORB_var const orb {CORBA::ORB_init (argc, argv)};
  TAO_ORB_Core *const orb_core = orb->orb_core ();

  if (!test_address_buffer ("localhost", 0, "localhost:0") ||
      !test_address_buffer ("192.0.2.1", 65535, "192.0.2.1:65535"))
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Incorrect IIOP address buffer size\n"), 1);
    }
#if defined (ACE_HAS_IPV6)
  if (!test_address_buffer ("fe80::1%test", 42, "[fe80::1%test]:42") || !test_replaced_host ())
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Incorrect address after replacing an IPv6 endpoint host\n"), 1);
    }
  if (!test_scoped_alternate (orb_core))
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Incorrect scoped IPv6 alternate endpoint encoding\n"), 1);
    }
#endif

  // 1. Construct a profile with at least 2 *alternate* endpoints

  ACE_INET_Addr const addr (9238, "localhost"), addr2 (9239, "localhost"),
    addr3 (9240, "localhost");
  TAO::ObjectKey const okey {};
  TAO_GIOP_Message_Version const version {};
  std::unique_ptr<TAO_IIOP_Profile, IIOP_Profile_Deleter> const test_profile {
    new TAO_IIOP_Profile ("localhost", 9238, okey,
                          addr, version, orb_core)};
  std::unique_ptr<TAO_IIOP_Endpoint> endpoint2 {std::make_unique<TAO_IIOP_Endpoint> (addr2, 0)};
  endpoint2->priority (1);
  test_profile->add_endpoint (endpoint2.release ());
  std::unique_ptr<TAO_IIOP_Endpoint> endpoint3 {std::make_unique<TAO_IIOP_Endpoint> (addr3, 0)};
  endpoint3->priority (2);
  endpoint3->host ("localhost");
  test_profile->add_endpoint (endpoint3.release ());
  test_profile->encode_alternate_endpoints ();

  // 2. Marshal and demarshal it

  std::unique_ptr<TAO_IIOP_Profile, IIOP_Profile_Deleter> const test_profile2 {
    new TAO_IIOP_Profile (orb_core)};
  if (!round_trip (*test_profile, *test_profile2) || !test_profile->is_equivalent (test_profile2.get ()))
    {
      return 1;
    }

  test_profile->tagged_components ().remove_component (IOP::TAG_ALTERNATE_IIOP_ADDRESS);
  if (!test_rt_endpoints (*test_profile))
    {
      ACE_ERROR_RETURN ((LM_ERROR, "Incorrect RT IIOP endpoint sequence\n"), 1);
    }
  std::unique_ptr<TAO_IIOP_Profile, IIOP_Profile_Deleter> const decoded {new TAO_IIOP_Profile (orb_core)};
  if (!round_trip (*test_profile, *decoded) || decoded->endpoint_count () != 3 ||
      decoded->endpoint ()->next ()->priority () != 1 || decoded->endpoint ()->next ()->next ()->priority () != 2)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "RT IIOP endpoint order changed during decoding\n"), 1);
    }
  return 0;
}

#endif /* TAO_HAS_IIOP */
