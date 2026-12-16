/**
 *  @file INET_Addr_Test.cpp
 *
 *   @brief Performs several tests on the ACE_INET_Addr class.  It creates several
 *   IPv4 and IPv6 addresses and checks that the address formed by the
 *   class is valid.
 *
 *  @author John Aughey (jha@aughey.com)
 */

#include "test_config.h"
#include "ace/OS_NS_string.h"
#include "ace/INET_Addr.h"
#include "ace/Log_Msg.h"
#include "ace/OS_NS_arpa_inet.h"
#include "ace/os_include/os_netdb.h"
#include "ace/SString.h"
#include "ace/OS_NS_unistd.h"

#include <cstring>
#include <iterator>
#include <memory>

// Make sure that ACE_Addr::addr_type_ is the same
// as the family of the inet_addr_.
static int check_type_consistency (ACE_INET_Addr const &addr)
{
  int family = -1;

  if (addr.get_type () == AF_INET)
    {
      struct sockaddr_in *sa4 = (struct sockaddr_in *)addr.get_addr();
      family = sa4->sin_family;
    }
#if defined (ACE_HAS_IPV6)
  else if (addr.get_type () == AF_INET6)
    {
      struct sockaddr_in6 *sa6 = (struct sockaddr_in6 *)addr.get_addr();
      family = sa6->sin6_family;
    }
#endif

  if (addr.get_type () != family)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Inconsistency between ACE_SOCK::addr_type_ (%d) ")
                  ACE_TEXT ("and the sockaddr family (%d)\n"),
                  addr.get_type (),
                  family));
      return 1;
    }
  return 0;
}

static bool test_tao_use ()
{
  char host[256];
  if (::gethostname (host, 255) != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Test TAO Use fail %p\n"),
                  ACE_TEXT ("gethostname")));
      return false;
    }

  ACE_INET_Addr addr;
  addr.set ((unsigned short)0, host);

  ACE_CString full (host);
  full += ":12345";

  addr.set (full.c_str ());

  u_short const p = addr.get_port_number ();

  if (p != 12345)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Test TAO Use expected port 12345 got %d\n"),
                  p));
      return false;
   }

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Test TAO Use passed\n")));
  return true;
}

static bool test_port_assignment ()
{
#if defined (ACE_HAS_IPV6)
  ACE_INET_Addr addr1 (static_cast<unsigned short> (0), ACE_IPV6_ANY, AF_INET6);
  ACE_INET_Addr addr2;

  addr1.set_port_number (12345);
  addr2.set (addr1);
  if (addr1.get_port_number () != addr2.get_port_number ())
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("port number not properly copied. ")
                  ACE_TEXT ("addr1 port = %d addr2 port = %d\n"),
                  addr1.get_port_number (), addr2.get_port_number ()));
      return false;
    }
   ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Test Port Assignment passed\n")));
#else
   ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Test Port Assignment is IPv6 only\n")));
#endif /* ACE_HAS_IPV6 */
  return true;
}

static bool test_multiple ()
{
  bool success = true;

  // Check the behavior when there are multiple addresses assigned to a name.
  // The NTP pool should always return multiples, though always different.
  ACE_INET_Addr ntp;
  if (ntp.set (123, ACE_TEXT ("pool.ntp.org"), 1, AF_INET) == -1)
    {
      // This is just a warning to prevent fails on lookups on hosts with no
      // DNS service. The real value of this test is to accurately get
      // multiples from the result.
      ACE_ERROR ((LM_WARNING, ACE_TEXT ("%p\n"), ACE_TEXT ("pool.ntp.org")));
      return true;
    }
  ntp.set_port_number (456);
  size_t count = 0;
  ACE_TCHAR addr_string[256];
  for (;;)
    {
      ++count;
      ACE_TEST_ASSERT (ntp.get_port_number () == 456);
      ntp.addr_to_string (addr_string, std::size (addr_string));
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("IPv4 %B: %s\n"), count, addr_string));

      ACE_INET_Addr copy (ntp);
      ACE_INET_Addr assigned;
      assigned = ntp;
      ACE_TEST_ASSERT (copy == ntp && assigned == ntp);
      bool const more = ntp.next ();
      ACE_TEST_ASSERT (copy.next () == more && copy == ntp);
      ACE_TEST_ASSERT (assigned.next () == more && assigned == ntp);
      if (!more)
        {
          break;
        }
    }
  ACE_INET_Addr exhausted (ntp);
  ACE_TEST_ASSERT (!exhausted.next ());
  exhausted.reset ();
  ACE_TEST_ASSERT (exhausted.next () || count == 1);
  ACE_TEST_ASSERT (!ntp.next ());
  success = count > 1;

#if defined (ACE_HAS_IPV6)
  ACE_INET_Addr ntp6;
  if (ntp6.set (123, ACE_TEXT ("2.pool.ntp.org"), 1, AF_INET6) == -1)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("%p\n"), ACE_TEXT ("2.pool.ntp.org")));
      return false;
    }
  ntp6.set_port_number (ACE_HTONS (789), 0);
  count = 0;
  do
    {
      ++count;      // If lookup succeeded, there's at least one
      ACE_TEST_ASSERT (ntp6.get_port_number () == 789);
      ntp6.addr_to_string (addr_string, std::size (addr_string));
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("IPv6 %B: %s\n"), count, addr_string));
    }
  while (ntp6.next ());
  if (count <= 1)
    {
      success = false;
    }
#endif /* ACE_HAS_IPV6 */

  return success;
}

static bool test_port_names()
{
  bool success = true;

  ACE_INET_Addr addr;

#if defined (ACE_LACKS_GETSERVBYNAME)
  // Since we don't have getservbyname, the call to set should fail.
  // Check that the call does in fact fail.
  if (addr.set("telnet") == 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("set with 'telnet' succeeded (expected failure)\n")));
      success = false;
    }
#else
  if (addr.set("telnet") != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("set with 'telnet' failed (expected success)\n")));
      success = false;
    }

  if (addr != ACE_INET_Addr("0.0.0.0:23"))
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("set with 'telnet' failed to yield correct address\n")));
      success = false;
    }
#endif /* ACE_LACKS_GETSERVBYNAME */

  if (addr.set("not a port name") == 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("set with 'not a port name' succeeded (expected failure)\n")));
      success = false;
    }

  return success;
}

struct Address {
  char const * name;
  bool loopback;
};

int run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("INET_Addr_Test"));

  int status = 0;     // Innocent until proven guilty

  // Try to set up known IP and port.
  u_short const port (80);
  ACE_UINT32 const ia_any = INADDR_ANY;
  ACE_INET_Addr const local_addr(port, ia_any);
  status |= check_type_consistency (local_addr);
  if (local_addr.get_port_number () != 80)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Got port %d, expecting 80\n"),
                  (int)(local_addr.get_port_number ())));
      status = 1;
    }
  if (local_addr.get_ip_address () != ia_any)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Mismatch on local IP addr\n")));
      status = 1;
    }

  ACE_TCHAR formatted[sizeof ("0.0.0.0:80")];
  ACE_TEST_ASSERT (local_addr.addr_to_string (formatted, std::size (formatted)) == 0);
  ACE_TEST_ASSERT (ACE_OS::strcmp (formatted, ACE_TEXT ("0.0.0.0:80")) == 0);
  formatted[0] = ACE_TEXT ('!');
  ACE_TEST_ASSERT (local_addr.addr_to_string (formatted, std::size (formatted) - 1) == -1);
  ACE_TEST_ASSERT (formatted[0] == ACE_TEXT ('!'));

  // The byte buffer passed to set_address need not be aligned for ACE_UINT32.
  alignas (ACE_UINT32) char bytes[sizeof (ACE_UINT32) + 1];
  ACE_UINT32 const ipv4 = 0xc0000201;
  std::memcpy (bytes + 1, &ipv4, sizeof (ipv4));
  ACE_INET_Addr from_bytes (local_addr);
  ACE_TEST_ASSERT (from_bytes.set_address (bytes + 1, sizeof (ipv4)) == 0);
  ACE_TEST_ASSERT (from_bytes.get_ip_address () == ipv4);
  ACE_TEST_ASSERT (from_bytes.get_port_number () == port);

  // Assignment constructor
  ACE_INET_Addr const local_addr2 (local_addr);
  status |= check_type_consistency (local_addr2);
  if (local_addr2.get_port_number () != 80)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Copy got port %d, expecting 80\n"),
                  (int)(local_addr2.get_port_number ())));
      status = 1;
    }
  if (local_addr2.get_ip_address () != ia_any)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Mismatch on copy local IP addr\n")));
      status = 1;
    }
  if (local_addr != local_addr2)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Copy local addr mismatch\n")));
      status = 1;
    }

  // Try to parse out a simple address:port string. Intentionally reuse
  // the ACE_INET_Addr to ensure resetting an address works.
  char const *addr_ports[] =
    {
      "127.0.0.1:80", "www.dre.vanderbilt.edu:80", nullptr
    };
  ACE_INET_Addr addr_port;
  for (int i = 0; addr_ports[i] != nullptr; ++i)
    {
      if (addr_port.set (addr_ports[i]) == 0)
        {
          status |= check_type_consistency (addr_port);
          if (addr_port.get_port_number () != 80)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("Got port %d from %s\n"),
                          (int)(addr_port.get_port_number ()),
                          addr_ports[i]));
              status = 1;
            }
          ACE_INET_Addr const check (addr_ports[i]);
          if (addr_port != check)
            {
              ACE_ERROR ((LM_ERROR, ACE_TEXT ("Reset on iter %d failed\n"), i));

              if (addr_port.get_type() != check.get_type()) {
                ACE_ERROR ((LM_ERROR, ACE_TEXT ("  addr_port.get_type()= %d, check.get_type()=%d\n")
                  , addr_port.get_type(), check.get_type()));
              }
              if (addr_port.get_size() != check.get_size()) {
                ACE_ERROR ((LM_ERROR, ACE_TEXT ("  addr_port.get_size()= %d, check.get_size()=%d\n")
                  , addr_port.get_size(), check.get_size()));
              }
#if defined(ACE_HAS_IPV6)
              if (addr_port.get_type() == check.get_type() && addr_port.get_size() == check.get_size()){
                if (addr_port.get_type() == AF_INET6) {
                  const struct sockaddr_in6 *addr_port_in6 =
                    static_cast<const struct sockaddr_in6*> (addr_port.get_addr());
                  const struct sockaddr_in6 *check_in6 =
                    static_cast<const struct sockaddr_in6*> (check.get_addr());

                  ACE_ERROR((LM_ERROR, ACE_TEXT ("  addr_port_in6->sin6_family=%d, check_in6->sin6_family=%d\n")
                    , (int)addr_port_in6->sin6_family, (int)check_in6->sin6_family));

                  ACE_ERROR((LM_ERROR, ACE_TEXT ("  addr_port_in6->sin6_port=%d, check_in6->sin6_port=%d\n")
                    , (int)addr_port_in6->sin6_port, (int)check_in6->sin6_port));

                  ACE_ERROR((LM_ERROR, ACE_TEXT ("  addr_port_in6->sin6_flowinfo=%d, check_in6->sin6_flowinfo=%d\n")
                    , (int)addr_port_in6->sin6_flowinfo, (int)check_in6->sin6_flowinfo));

                  ACE_ERROR((LM_ERROR, ACE_TEXT ("  addr_port_in6->sin6_scope_id=%d, check_in6->sin6_scope_id=%d\n")
                    , (int)addr_port_in6->sin6_scope_id, (int)check_in6->sin6_scope_id));

                  ACE_ERROR((LM_DEBUG, ACE_TEXT ("  addr_port_in6->sin6_addr=")));
                  ACE_HEX_DUMP((LM_DEBUG, reinterpret_cast<char const *>(&addr_port_in6->sin6_addr), sizeof(addr_port_in6->sin6_addr)));
                  ACE_ERROR((LM_DEBUG, ACE_TEXT ("  check_in6->sin6_addr=")));
                  ACE_HEX_DUMP((LM_DEBUG, reinterpret_cast<char const *>(&check_in6->sin6_addr), sizeof(check_in6->sin6_addr)));
                }
              }
#endif
              status = 1;
            }
        }
      else
        {
          // Sometimes this fails because the run-time host lacks the capability to
          // resolve a name. But it shouldn't fail on the first one, 127.0.0.1.
          if (i == 0)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("%C: %p\n"),
                          addr_ports[i],
                          ACE_TEXT ("lookup")));
              status = 1;
            }
          else
            {
              ACE_ERROR ((LM_WARNING,
                          ACE_TEXT ("%C: %p\n"),
                          addr_ports[i],
                          ACE_TEXT ("lookup")));
            }
        }
    }

  char const *ipv4_addresses[] =
    {
      "127.0.0.1", "138.38.180.251", "64.219.54.121", "192.0.0.1", "10.0.0.1", nullptr
    };

  ACE_INET_Addr addr;
  status |= check_type_consistency (addr);
  char hostaddr[1024];

  for (int i=0; ipv4_addresses[i] != nullptr; ++i)
    {
      struct in_addr addrv4;
      ACE_OS::memset ((void *) &addrv4, 0, sizeof addrv4);
      ACE_UINT32 addr32;

      ACE_OS::inet_pton (AF_INET, ipv4_addresses[i], &addrv4);

      ACE_OS::memcpy (&addr32, &addrv4, sizeof (addr32));

      status |= !(addr.set (80, ipv4_addresses[i]) == 0);
      status |= check_type_consistency (addr);

      /*
      ** Now check to make sure get_ip_address matches and get_host_addr
      ** matches.
      */
      if (addr.get_ip_address () != ACE_HTONL (addr32))
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("Error: %C failed get_ip_address() check\n")
                      ACE_TEXT ("0x%x != 0x%x\n"),
                      ipv4_addresses[i],
                      addr.get_ip_address (),
                      ACE_HTONL (addr32)));
          status = 1;
        }

      if (addr.get_host_addr () != nullptr &&
          std::strcmp (addr.get_host_addr(), ipv4_addresses[i]) != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%C failed get_host_addr() check\n")
                      ACE_TEXT ("%C != %C\n"),
                      ipv4_addresses[i],
                      addr.get_host_addr (),
                      ipv4_addresses[i]));
          status = 1;
        }

      // Now we check the operation of get_host_addr(char*,int)
      char const * haddr = addr.get_host_addr (hostaddr, sizeof(hostaddr));
      if (haddr != nullptr &&
          std::strcmp (hostaddr, haddr) != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%C failed get_host_addr(char* buf,int) check\n")
                      ACE_TEXT ("buf ['%C'] != return value ['%C']\n"),
                      ipv4_addresses[i],
                      hostaddr,
                      haddr));
          status = 1;
        }
      if (std::strcmp (hostaddr, ipv4_addresses[i]) != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%C failed get_host_addr(char*,int) check\n")
                      ACE_TEXT ("buf ['%C'] != expected value ['%C']\n"),
                      ipv4_addresses[i],
                      hostaddr,
                      ipv4_addresses[i]));
          status = 1;
        }

      // Clear out the address by setting it to 1 and check
      addr.set (0, ACE_UINT32 (1), 1);
      status |= check_type_consistency (addr);
      if (addr.get_ip_address () != 1)
        {
          ACE_ERROR ((LM_ERROR, ACE_TEXT ("Failed to set address to 1\n")));
          status = 1;
        }

      // Now set the address using a 32 bit number and check that we get
      // the right string out of get_host_addr().
      addr.set (80, addr32, 0); // addr32 is already in network byte order
      status |= check_type_consistency(addr);

      if (addr.get_host_addr () != nullptr &&
          std::strcmp (addr.get_host_addr (), ipv4_addresses[i]) != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("%C failed second get_host_addr() check\n")
                      ACE_TEXT ("return value ['%C'] != expected value ['%C']\n"),
                      ipv4_addresses[i],
                      addr.get_host_addr (),
                      ipv4_addresses[i]));
          status = 1;
        }

      // Test for ACE_INET_Addr::set_addr().
      struct sockaddr_in sa4;
      sa4.sin_family = AF_INET;
      sa4.sin_addr = addrv4;
      sa4.sin_port = ACE_HTONS (8080);

      addr.set (0, ACE_UINT32 (1), 1);
      addr.set_addr (&sa4, sizeof(sa4));
      status |= check_type_consistency (addr);

      if (addr.get_port_number () != 8080)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("ACE_INET_Addr::set_addr() ")
                      ACE_TEXT ("failed to update port number.\n")));
          status = 1;
        }

      if (addr.get_ip_address () != ACE_HTONL (addr32))
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("ACE_INET_Addr::set_addr() ")
                      ACE_TEXT ("failed to update address.\n")));
          status = 1;
        }

    }

#if defined (ACE_HAS_IPV6)
  if (ACE::ipv6_enabled ())
    {
      ACE_INET_Addr const endpoint (80, "2001:db8:0:1:0:2:0:3");
      ACE_INET_Addr const other_port (81, "2001:db8:0:1:0:2:0:3");
      ACE_INET_Addr const other_host (80, "2001:db8:0:1:0:2:0:4");
      ACE_TEST_ASSERT (endpoint.is_ip_equal (other_port));
      ACE_TEST_ASSERT (!endpoint.is_ip_equal (other_host));
      ACE_UINT32 const expected_hash = ACE_HTONL (0x20010db8u) + ACE_HTONL (1u) + ACE_HTONL (2u) + ACE_HTONL (3u) + 80u;
      ACE_TEST_ASSERT (endpoint.hash () == expected_hash);
      ACE_TEST_ASSERT (other_port.hash () == expected_hash + 1u);

      ACE_INET_Addr switched (80, static_cast<ACE_UINT32> (INADDR_LOOPBACK));
      sockaddr_in6 native {};
      native.sin6_family = AF_INET6;
      native.sin6_addr = in6addr_loopback;
      native.sin6_port = ACE_HTONS (8080);
      native.sin6_scope_id = 3;
      native.sin6_flowinfo = ACE_HTONL (1);
      switched.set_addr (std::addressof (native), sizeof (native));
      ACE_TEST_ASSERT (switched.get_type () == AF_INET6);
      ACE_TEST_ASSERT (switched.get_size () == sizeof (native));
      ACE_TEST_ASSERT (switched.is_loopback ());
      ACE_TEST_ASSERT (switched.get_port_number () == 8080);
      sockaddr_in6 const *stored = static_cast<sockaddr_in6 const *> (switched.get_addr ());
      ACE_TEST_ASSERT (stored->sin6_scope_id == native.sin6_scope_id);
      ACE_TEST_ASSERT (stored->sin6_flowinfo == native.sin6_flowinfo);

      char local_host_name[1024];
      ACE_OS::hostname(local_host_name, 1024);
      char const * local_names[] = {"localhost", local_host_name};

      for (char const *local_name : local_names)
      {
         ACE_INET_Addr addr;
         int const old_type = addr.get_type();
         if (addr.set(12345, local_name) == 0) {
           if (addr.get_type() != old_type) {
             ACE_ERROR ((LM_ERROR,
                         ACE_TEXT ("IPv6 set failed: addr.set(12345, \"%C\"), old addr.type() = %d, new addr_type()= %d\n"),
                         local_name,
                         old_type,
                         addr.get_type ()));
             status = 1;
           }
         }
         else {
           ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("IPv6 set failed: addr.set(12345, \"%C\") returns nonzero\n"), local_name));
         }
      }

      char const *ipv6_addresses[] = {
        "1080::8:800:200c:417a", // unicast address
        "ff01::101",             // multicast address
        "::1",                   // loopback address
        "::",                    // unspecified addresses
        nullptr
      };

      for (int i=0; ipv6_addresses[i] != nullptr; ++i)
        {
          ACE_INET_Addr const addr (80, ipv6_addresses[i]);
          status |= check_type_consistency (addr);

          if (0 != std::strcmp (addr.get_host_addr (), ipv6_addresses[i]))
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("IPv6 get_host_addr failed: %C != %C\n"),
                          addr.get_host_addr (),
                          ipv6_addresses[i]));
              status = 1;
            }
        }

      ACE_INET_Addr loopback;
      ACE_TEST_ASSERT (loopback.set (80, "::1", 1, AF_INET6) == 0);
      status |= check_type_consistency (loopback);

      char hostname[MAXHOSTNAMELEN + 1];
      if (loopback.get_host_name (hostname, std::size (hostname)) == 0)
        {
          ACE_INET_Addr resolved;
          bool found = false;
          if (resolved.set (80, hostname, 1, AF_INET6) == 0)
            {
              do
                {
                  found = loopback.is_ip_equal (resolved);
                }
              while (!found && resolved.next ());
            }
          if (!found)
            {
              ACE_DEBUG ((LM_WARNING, ACE_TEXT ("IPv6 loopback is missing from the addresses for %C\n"), hostname));
            }
        }
      else
        {
          ACE_DEBUG ((LM_WARNING, ACE_TEXT ("No reverse name for the IPv6 loopback address\n")));
        }
    }
  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("IPv6 tests done\n")));
#else
  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("ACE_HAS_IPV6 not set; no IPv6 tests run\n")));
#endif

  struct Address const loopback_addresses[] =
    { {"127.0.0.1", true}, {"127.1.2.3", true}
      , {"127.0.0.0", true}, {"127.255.255.255", true}
      , {"126.255.255.255", false}, {"128.0.0.0", false}, {nullptr, true}
    };

  for (int i=0; loopback_addresses[i].name != nullptr; ++i)
    {
      struct in_addr addrv4;
      ACE_UINT32 addr32 = 0;

      ACE_OS::inet_pton (AF_INET, loopback_addresses[i].name, &addrv4);

      ACE_OS::memcpy (&addr32, &addrv4, sizeof (addr32));

      addr.set (80, loopback_addresses[i].name);

      if (addr.is_loopback() != loopback_addresses[i].loopback)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("ACE_INET_Addr::is_loopback() ")
                      ACE_TEXT ("failed to distinguish loopback address. %C\n")
                      , loopback_addresses[i].name));
          status = 1;
        }
    }

  ACE_TEST_ASSERT (addr.string_to_addr ("65535", AF_INET) == 0);
  ACE_TEST_ASSERT (addr.is_any () && addr.get_port_number () == 65535);
  ACE_TEST_ASSERT (addr.string_to_addr ("65536", AF_INET) == -1);
  ACE_TEST_ASSERT (addr.string_to_addr ("127.0.0.1:0", AF_INET) == 0);
  ACE_TEST_ASSERT (addr.is_loopback () && addr.get_port_number () == 0);
#if defined (ACE_HAS_IPV6)
  ACE_TEST_ASSERT (addr.string_to_addr ("[::1]:8080", AF_INET6) == 0);
  ACE_TEST_ASSERT (addr.is_loopback () && addr.get_port_number () == 8080);
#endif

  if (addr.string_to_addr ("127.0.0.1:72000", AF_INET) != -1)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("ACE_INET_Addr::string_to_addr() ")
                  ACE_TEXT ("failed to detect port number overflow\n")));
      status = 1;
    }

  if (!test_tao_use ())
  {
    status = 1;
  }

  if (!test_multiple ())
  {
    status = 1;
  }

  if (!test_port_assignment ())
  {
    status = 1;
  }

  ACE_INET_Addr const a1 (80, "127.0.0.1");
  ACE_INET_Addr const a2 = a1;
  if (a1 != a2)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Address equality check failed after assignment\n")));
      status = 1;
    }

  if (!test_port_names ())
  {
    status = 1;
  }

  ACE_END_TEST;

  return status;
}
