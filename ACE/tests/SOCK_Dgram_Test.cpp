/**
 *  @file SOCK_Dgram_Test.cpp
 *
 *   @brief Tests that a call to open with an any address binds to the any address
 *   for the protocol passed in.
 *
 *   This test uses the same test setup as SOCK_Test.
 *
 *  @author Brian Buesker (bbuesker@qualcomm.com)
 */

#include "test_config.h"
#include <cstring>
#include <iterator>
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_sys_wait.h"
#include "ace/Thread.h"
#include "ace/Thread_Manager.h"
#include "ace/SOCK_Dgram.h"
#include "ace/Log_Msg.h"
#include "ace/Time_Value.h"
#include "ace/OS_NS_unistd.h"
#include "ace/OS_NS_sys_socket.h"

#include <memory>

#define SERVER_PORT 20000
#define TEST_DATA ACE_TEXT ("UDP Open Test")

static ACE_THR_FUNC_RETURN
client (void *arg)
{
  ACE_INET_Addr *remote_addr = static_cast<ACE_INET_Addr *> (arg);
  ACE_INET_Addr server_addr, peer_addr;
  ACE_SOCK_Dgram cli_dgram;
  ACE_Time_Value const timeout (1);

  ACE_TCHAR buf[20];
  ACE_TCHAR hostname_string[100];

  if (remote_addr->get_type () == AF_INET)
    {
      server_addr.set (remote_addr->get_port_number (),
                       ACE_LOCALHOST,
                       1,
                       remote_addr->get_type ());
    }
#if defined (ACE_HAS_IPV6)
  else
    {
      server_addr.set (remote_addr->get_port_number(),
                       ACE_IPV6_LOCALHOST,
                       1,
                       remote_addr->get_type ());
    }
#endif /* ACE_HAS_IPV6 */

  server_addr.addr_to_string (hostname_string, 100);
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("(%P|%t) starting client UDP send to %s\n"),
              hostname_string));

  if (cli_dgram.open (ACE_Addr::sap_any, server_addr.get_type ()) == -1)
    {
      ACE_ERROR((LM_ERROR,
                 ACE_TEXT("(%P|%t) protocol %d, %p\n"),
                 server_addr.get_type (),
                 ACE_TEXT ("SOCK_Dgram open")));
      return ACE_THR_FUNC_RETURN_NULL;
    }

  {
    if (remote_addr->get_type () == AF_INET) {
#if defined (ACE_RECVPKTINFO)
      int sockopt = 1;
      if (cli_dgram.set_option(IPPROTO_IP, ACE_RECVPKTINFO, &sockopt, sizeof sockopt) == -1) {
        ACE_ERROR((LM_ERROR,
                   ACE_TEXT("(%P|%t) setsockopt failed\n")));
        return ACE_THR_FUNC_RETURN_NULL;
      } else {
        ACE_DEBUG((LM_DEBUG,
                   ACE_TEXT("(%P|%t) setsockopt succeeded\n")));
      }
#endif
    }
#if defined (ACE_HAS_IPV6)
    else {
#if defined (ACE_RECVPKTINFO6)
      int sockopt = 1;
      if (cli_dgram.set_option(IPPROTO_IPV6, ACE_RECVPKTINFO6, &sockopt, sizeof sockopt) == -1) {
        ACE_ERROR((LM_ERROR,
                   ACE_TEXT("(%P|%t) setsockopt failed\n")));
        return ACE_THR_FUNC_RETURN_NULL;
      } else {
        ACE_DEBUG((LM_DEBUG,
                   ACE_TEXT("(%P|%t) setsockopt succeeded\n")));
      }
#endif
    }
#endif
  }

  if (cli_dgram.send (TEST_DATA, sizeof (TEST_DATA), server_addr) == -1)
    {
      ACE_ERROR((LM_ERROR,
                 ACE_TEXT("(%P|%t) UDP send to %s %p\n"),
                 hostname_string,
                 ACE_TEXT ("failed")));
      return ACE_THR_FUNC_RETURN_NULL;
    }

    {
      ACE_INET_Addr local_addr, to_addr;
      cli_dgram.get_local_addr(local_addr);

      if (local_addr.get_type () == AF_INET)
        {
          local_addr.set (local_addr.get_port_number (),
                          ACE_LOCALHOST,
                          1,
                          local_addr.get_type ());
          to_addr.set (9999, ACE_LOCALHOST, 1, AF_INET);
        }
#if defined (ACE_HAS_IPV6)
      else
        {
          local_addr.set (local_addr.get_port_number(),
                           ACE_IPV6_LOCALHOST,
                           1,
                           local_addr.get_type ());
          to_addr.set (9999, ACE_IPV6_LOCALHOST, 1, AF_INET6);
        }
#endif /* ACE_HAS_IPV6 */

#if defined(ACE_LACKS_RECVMSG)
      ssize_t rcv_cnt = cli_dgram.recv (buf,
                                        sizeof (buf),
                                        peer_addr,
                                        0,
                                        std::addressof (timeout));
#else
      iovec iov[1];
      // Some platforms define iov_base as char* instead of void*.
      iov[0].iov_base = reinterpret_cast<char *> (buf);
      iov[0].iov_len = sizeof buf;

      ssize_t const rcv_cnt = cli_dgram.recv (iov,
                                        1,
                                        peer_addr,
                                        0,
                                        &to_addr);
#endif

      if (rcv_cnt == -1)
        {
          if (errno == ETIME)
          {
            ACE_ERROR((LM_ERROR,
                       ACE_TEXT("(%P|%t) UDP recv on proto %d timed out\n"),
                       server_addr.get_type ()));
          }
          else
          {
            ACE_ERROR((LM_ERROR,
                       ACE_TEXT("(%P|%t) UDP recv on proto %d %p\n"),
                       server_addr.get_type (),
                       ACE_TEXT("failed")));
          }
        }
      else
        {
          // recv() ok, check data, 'from', and 'to' address
          size_t const rcv_siz = static_cast<size_t> (rcv_cnt);
          if (rcv_siz != sizeof (TEST_DATA))
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("(%P|%t) recv cnt %B; should be %B\n"),
                          rcv_siz,
                          sizeof (TEST_DATA)));
            }
          else
            {
              if (std::memcmp (buf, TEST_DATA, sizeof (TEST_DATA)) != 0)
                {
                  ACE_ERROR ((LM_ERROR,
                              ACE_TEXT ("(%P|%t) recv string should be %s; ")
                              ACE_TEXT (" but the received bytes differ\n"),
                              TEST_DATA));
                }
            }
          if (peer_addr.get_type () != server_addr.get_type ())
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("(%P|%t) recv addr type %d; should be %d\n"),
                          peer_addr.get_type (),
                          server_addr.get_type ()));
            }
          if (peer_addr.get_size () != server_addr.get_size ())
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("(%P|%t) recv addr size %d; should be %d\n"),
                          peer_addr.get_size (),
                          server_addr.get_size ()));
            }
#if !defined (ACE_LACKS_RECVMSG) && !defined (ACE_FACE_SAFETY_EXTENDED)
          bool check_destination = false;
# if defined (ACE_RECVPKTINFO)
          check_destination = local_addr.get_type () == AF_INET;
# endif
# if defined (ACE_HAS_IPV6) && defined (ACE_RECVPKTINFO6)
          check_destination = check_destination || local_addr.get_type () == AF_INET6;
# endif
          if (check_destination && local_addr != to_addr)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("(%P|%t) local addr is not equal to sent-to addr\n")));
            }
#endif
        }
    }

  cli_dgram.close();

  return ACE_THR_FUNC_RETURN_NULL;
}

static ACE_THR_FUNC_RETURN
server (void *arg)
{
  ACE_SOCK_Dgram *server_dgram = static_cast<ACE_SOCK_Dgram *> (arg);
  ACE_INET_Addr peer_addr;

  ACE_TCHAR buf[20];
  ACE_TCHAR hostname_string[100];
  ssize_t rcv_cnt;

  if ((rcv_cnt = server_dgram->recv (buf, sizeof (buf), peer_addr, 0)) == -1)
    {
      ACE_ERROR((LM_ERROR, ACE_TEXT("(%P|%t) %p\n"), ACE_TEXT("server recv")));
    }
  else
    {
      // recv() ok, check data and 'from' address
      size_t const rcv_siz = static_cast<size_t> (rcv_cnt);
      if (rcv_siz != sizeof (TEST_DATA))
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("(%P|%t) recv cnt %B; should be %B\n"),
                      rcv_siz,
                      sizeof (TEST_DATA)));
        }
      else
        {
          if (std::memcmp (buf, TEST_DATA, sizeof (TEST_DATA)) != 0)
            {
              ACE_ERROR ((LM_ERROR,
                          ACE_TEXT ("(%P|%t) recv string should be %s; ")
                          ACE_TEXT (" but the received bytes differ\n"),
                          TEST_DATA));
            }
        }

      if (0 == peer_addr.addr_to_string (hostname_string, std::size (hostname_string)))
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("(%P|%t) Echoing data to %s\n"),
                      hostname_string));
        }
      else
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("(%P|%t) %p\n"),
                      ACE_TEXT ("addr_to_string")));
        }
      if (server_dgram->send (TEST_DATA, sizeof (TEST_DATA),
                              peer_addr, 0) == -1)
        {
          ACE_ERROR((LM_ERROR,
                     ACE_TEXT("(%P|%t) %p\n"),
                     ACE_TEXT("Server UDP send failed")));
        }
    }
  server_dgram->close ();

  return ACE_THR_FUNC_RETURN_NULL;
}

static int
spawn (int proto)
{
  ACE_SOCK_Dgram server_dgram;
  ACE_INET_Addr server_addr;

  if (proto == AF_INET)
    {
      server_addr.set (SERVER_PORT, ACE_LOCALHOST, 1, proto);
    }
#if defined (ACE_HAS_IPV6)
  else
    {
      server_addr.set (SERVER_PORT, ACE_IPV6_LOCALHOST, 1, proto);
    }
#endif /* ACE_HAS_IPV6 */

  // Bind UDP server to the appropriate port
  if (server_dgram.open (server_addr, proto) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("(%P|%t) %p\n"),
                         ACE_TEXT ("server dgram open")),
                         1);
    }
  else
    {
      if (server_addr.get_port_number() != SERVER_PORT)
        {
          ACE_TCHAR hostname_string[100];
          server_addr.addr_to_string (hostname_string, 100);
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT("(%P|%t) Portnumber has unexpected value of %d on host %s\n"),
                             server_addr.get_port_number(), hostname_string), 1);
        }
      else
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("(%P|%t) started server at proto %d, port %d\n"),
                      proto,
                      server_addr.get_port_number ()));
#if !defined (ACE_LACKS_FORK)
          switch (ACE_OS::fork (ACE_TEXT ("child")))
            {
            case -1:
              ACE_ERROR_BREAK ((LM_ERROR,
                                ACE_TEXT ("(%P|%t) %p\n"),
                                ACE_TEXT ("fork failed")));
              /* NOTREACHED */
            case 0:
              client (std::addressof (server_addr));
              ACE_OS::exit (0);
              /* NOTREACHED */
            default:
              server (std::addressof (server_dgram));
              ACE_OS::wait ();
            }
#elif defined (ACE_HAS_THREADS)
          if (ACE_Thread_Manager::instance ()->spawn
              (server,
               &server_dgram,
               THR_NEW_LWP | THR_DETACHED) == -1)
            ACE_ERROR_RETURN ((LM_ERROR,
                               ACE_TEXT ("(%P|%t) %p\n"),
                               ACE_TEXT ("thread create failed")),
                               1);

          if (ACE_Thread_Manager::instance ()->spawn
              (client,
               &server_addr,
               THR_NEW_LWP | THR_DETACHED) == -1)
            ACE_ERROR_RETURN ((LM_ERROR,
                        ACE_TEXT ("(%P|%t) %p\n"),
                        ACE_TEXT ("thread create failed")),
                        1);

          // Wait for the threads to exit.
          ACE_Thread_Manager::instance ()->wait ();
#else
          ACE_ERROR ((LM_INFO,
                      ACE_TEXT ("(%P|%t) ")
                      ACE_TEXT ("only one thread may be run ")
                      ACE_TEXT ("in a process on this platform\n")));
#endif /* ACE_HAS_THREADS */
      }

      server_dgram.close ();
    }

  return 0;
}

#if defined (ACE_LINUX) && defined (ACE_HAS_IPV6) && defined (IP_MULTICAST_IF)
int
test_dual_stack_multicast_interface ()
{
  unsigned int const loopback_index = ACE_OS::if_nametoindex ("lo");
  if (loopback_index == 0)
    {
      return 0;
    }

  ACE_SOCK_Dgram socket;
  if (socket.open (ACE_Addr::sap_any, PF_INET6) == -1)
    {
      return 0;
    }

  in_addr multicast_interface {};
  int option_length = sizeof (multicast_interface);
  ACE_TCHAR const * const interfaces[] = {ACE_TEXT ("lo"), ACE_TEXT ("127.0.0.1")};
  for (ACE_TCHAR const * const interface_name : interfaces)
    {
      int const set_result = socket.set_nic (interface_name);
      int const get_result = socket.get_option (IPPROTO_IP, IP_MULTICAST_IF,
                                                &multicast_interface, &option_length);
      if (set_result == -1 || get_result == -1
          || multicast_interface.s_addr != ACE_HTONL (INADDR_LOOPBACK))
        {
          socket.close ();
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Failed to set IPv4 multicast interface %s on a dual-stack socket\n"),
                             interface_name),
                            1);
        }
    }

  unsigned int ipv6_interface {};
  option_length = sizeof (ipv6_interface);
  if (socket.set_nic (ACE_TEXT ("lo"), AF_INET6) == -1
      || socket.get_option (IPPROTO_IPV6, IPV6_MULTICAST_IF,
                            &ipv6_interface, &option_length) == -1
      || ipv6_interface != loopback_index)
    {
      socket.close ();
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("Failed to set IPv6 multicast interface\n")),
                        1);
    }

  if (socket.set_nic (ACE_TEXT ("127.0.0.1"), AF_INET6) != -1)
    {
      socket.close ();
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("Accepted an IPv4 address as an IPv6 interface\n")),
                        1);
    }
  socket.close ();

  ACE_SOCK_Dgram ipv4_socket;
  if (ipv4_socket.open (ACE_Addr::sap_any, PF_INET) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Unable to open IPv4 datagram socket\n")), 1);
    }
  int const ipv4_result = ipv4_socket.set_nic (ACE_TEXT ("lo"));
  option_length = sizeof (multicast_interface);
  int const get_ipv4_result = ipv4_socket.get_option (IPPROTO_IP, IP_MULTICAST_IF,
                                                       &multicast_interface, &option_length);
  ipv4_socket.close ();
  if (ipv4_result == -1 || get_ipv4_result == -1
      || multicast_interface.s_addr != ACE_HTONL (INADDR_LOOPBACK))
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("Failed to set multicast interface on an IPv4 socket\n")),
                        1);
    }
  return 0;
}
#endif /* ACE_LINUX && ACE_HAS_IPV6 && IP_MULTICAST_IF */

static int
test_vectored_datagram ()
{
  ACE_INET_Addr address (static_cast<u_short> (0), static_cast<ACE_UINT32> (INADDR_LOOPBACK));
  ACE_SOCK_Dgram socket;
  if (socket.open (address) == -1 || socket.get_local_addr (address) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Opening UDP loopback socket failed\n")), 1);
    }

  char first[] = "ab";
  char last[] = "cde";
  iovec parts[3] {};
  parts[0].iov_base = first;
  parts[0].iov_len = 2;
  parts[1].iov_base = first;
  parts[2].iov_base = last;
  parts[2].iov_len = 3;
  size_t sent {};
  ssize_t const status = socket.send (parts, 3, sent, 0, address, nullptr, nullptr);
  char received[6] {};
  ACE_INET_Addr peer;
  ACE_Time_Value const timeout (2);
  bool const ok = status == 0 && sent == 5 &&
                  socket.recv (received, sizeof (received), peer, 0, &timeout) == 5 &&
                  ACE_OS::strcmp (received, "abcde") == 0;
  char head[2] {};
  char tail[] = "....";
  parts[0].iov_base = head;
  parts[1].iov_base = nullptr;
  parts[2].iov_base = tail;
  parts[2].iov_len = 4;
  bool const scattered = socket.send ("abc", 3, address) == 3 &&
                         socket.recv (parts, 3, peer) == 3 &&
                         head[0] == 'a' && head[1] == 'b' && ACE_OS::strcmp (tail, "c...") == 0;
  bool const empty = socket.send ("", 0, address) == 0 && socket.recv (parts, 3, peer) == 0 &&
                     head[0] == 'a' && head[1] == 'b' && ACE_OS::strcmp (tail, "c...") == 0;
  socket.close ();
  if (!ok)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Expected one five-byte UDP datagram\n")), 1);
    }
  if (!scattered || !empty)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Incorrect scatter for a short or empty UDP datagram\n")), 1);
    }
  return 0;
}

#if defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0)
static int
test_failed_vectored_receive ()
{
  char data {};
  iovec part {};
  part.iov_base = &data;
  part.iov_len = 1;
  int flags {};
  size_t received = 1;
  ssize_t const result = ACE_OS::recvfrom (ACE_INVALID_HANDLE, &part, 1, received, flags,
                                           nullptr, nullptr, nullptr, nullptr);
  if (result != -1 || errno != WSAENOTSOCK || received != 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Incorrect result for an invalid UDP socket\n")), 1);
    }
  return 0;
}
#endif

#if defined (FIONREAD)
static int
test_empty_allocating_receive ()
{
  ACE_INET_Addr address (static_cast<u_short> (0), static_cast<ACE_UINT32> (INADDR_LOOPBACK));
  ACE_SOCK_Dgram socket;
  if (socket.open (address) == -1 || socket.get_local_addr (address) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Opening UDP loopback socket failed\n")), 1);
    }

  ACE_INET_Addr peer;
  ACE_Time_Value const timeout (2);
  iovec packet {};
  char next {};
  bool const ok = socket.send ("", 0, address) == 0 &&
                  socket.recv (&packet, peer, 0, &timeout) == 0 &&
                  packet.iov_len == 0 && packet.iov_base == nullptr &&
                  peer == address &&
                  socket.send ("x", 1, address) == 1 &&
                  socket.recv (&next, 1, peer, 0, &timeout) == 1 && next == 'x';
  socket.close ();
  if (!ok)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Failed to consume an empty UDP datagram\n")), 1);
    }
  return 0;
}
#endif

int run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("SOCK_Dgram_Test"));

  int retval = test_vectored_datagram ();
#if defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0)
  if (retval == 0)
    {
      retval = test_failed_vectored_receive ();
    }
#endif
#if defined (FIONREAD)
  if (retval == 0)
    {
      retval = test_empty_allocating_receive ();
    }
#endif
  if (retval == 0)
    {
      retval = spawn (AF_INET);
    }

#if defined (ACE_HAS_IPV6)

  if (retval == 0)
    {
      retval = spawn (AF_INET6);
    }

#if defined (ACE_LINUX) && defined (IP_MULTICAST_IF)
  if (retval == 0)
    {
      retval = test_dual_stack_multicast_interface ();
    }
#endif /* ACE_LINUX && IP_MULTICAST_IF */

#endif /* ACE_HAS_IPV6 */

  ACE_END_TEST;
  return retval;
}
