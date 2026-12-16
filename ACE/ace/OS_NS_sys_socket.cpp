#include "ace/OS_NS_sys_socket.h"

#if !defined (ACE_HAS_INLINED_OSCALLS)
# include "ace/OS_NS_sys_socket.inl"
#endif /* ACE_HAS_INLINED_OSCALLS */

#include <memory>
#include <new>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

#if defined (ACE_WIN32)
int ACE_OS::socket_initialized_;
#endif /* ACE_WIN32 */

ACE_HANDLE
ACE_OS::accept (ACE_HANDLE handle,
                struct sockaddr *addr,
                int *addrlen,
                ACE_Accept_QoS_Params const &qos_params)
{
# if defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0)
  ACE_SOCKCALL_RETURN (::WSAAccept (reinterpret_cast<ACE_SOCKET> (handle),
                                    addr,
                                    addrlen,
                                    reinterpret_cast<LPCONDITIONPROC> (qos_params.qos_condition_callback ()),
                                    qos_params.callback_data ()),
                       ACE_HANDLE,
                       ACE_INVALID_HANDLE);
# else
  ACE_UNUSED_ARG (qos_params);
  return ACE_OS::accept (handle,
                         addr,
                         addrlen);
# endif /* ACE_HAS_WINSOCK2 */
}

int
ACE_OS::connect (ACE_HANDLE handle,
                 const sockaddr *addr,
                 int addrlen,
                 ACE_QoS_Params const &qos_params)
{
  ACE_OS_TRACE ("ACE_OS::connect");
# if defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0)
  ACE_SOCKCALL_RETURN (::WSAConnect (reinterpret_cast<ACE_SOCKET> (handle),
                                     addr,
                                     static_cast<ACE_SOCKET_LEN> (addrlen),
                                     reinterpret_cast<WSABUF *> (qos_params.caller_data ()),
                                     reinterpret_cast<WSABUF *> (qos_params.callee_data ()),
                                     qos_params.socket_qos (),
                                     qos_params.group_socket_qos ()),
                       int, -1);
# else
  ACE_UNUSED_ARG (qos_params);
  return ACE_OS::connect (handle,
                          const_cast <sockaddr *> (addr),
                          addrlen);
# endif /* ACE_HAS_WINSOCK2 */
}

ACE_HANDLE
ACE_OS::join_leaf (ACE_HANDLE socket,
                   const sockaddr *name,
                   int namelen,
                   ACE_QoS_Params const &qos_params)
{
# if defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0)

  ACE_SOCKCALL_RETURN (::WSAJoinLeaf (reinterpret_cast<ACE_SOCKET> (socket),
                                      name,
                                      namelen,
                                      reinterpret_cast<WSABUF *> (qos_params.caller_data ()),
                                      reinterpret_cast<WSABUF *> (qos_params.callee_data ()),
                                      qos_params.socket_qos (),
                                      qos_params.group_socket_qos (),
                                      qos_params.flags ()),
                       ACE_HANDLE,
                       ACE_INVALID_HANDLE);

# else
  ACE_UNUSED_ARG (socket);
  ACE_UNUSED_ARG (name);
  ACE_UNUSED_ARG (namelen);
  ACE_UNUSED_ARG (qos_params);
  ACE_NOTSUP_RETURN (ACE_INVALID_HANDLE);
# endif /* ACE_HAS_WINSOCK2 */
}

int
ACE_OS::socket_init (int version_high, int version_low)
{
# if defined (ACE_WIN32) && !defined(ACE_DONT_INIT_WINSOCK)
  if (ACE_OS::socket_initialized_ == 0)
    {
      WORD version_requested = MAKEWORD (version_high, version_low);
      WSADATA wsa_data;
      int error = WSAStartup (version_requested, &wsa_data);

      if (error != 0)
        {
          ACE_OS::fprintf (stderr,
                          "ACE_OS::socket_init; WSAStartup failed, "
                            "WSAGetLastError returned %d\n",
                          error);
        }

      ACE_OS::socket_initialized_ = 1;
    }
# else
  ACE_UNUSED_ARG (version_high);
  ACE_UNUSED_ARG (version_low);
# endif /* ACE_WIN32 */
  return 0;
}

int
ACE_OS::socket_fini ()
{
# if defined (ACE_WIN32)
  if (ACE_OS::socket_initialized_ != 0)
    {
      if (WSACleanup () != 0)
        {
          int error = ::WSAGetLastError ();
          ACE_OS::fprintf (stderr,
                           "ACE_OS::socket_fini; WSACleanup failed, "
                             "WSAGetLastError returned %d\n",
                           error);
        }
      ACE_OS::socket_initialized_ = 0;
    }
# endif /* ACE_WIN32 */
  return 0;
}

ssize_t
ACE_OS::sendv_partial_i (ACE_HANDLE handle,
                         const iovec *buffers,
                         int n)
{
  // the divide and conquer logic should remain consistent
  // with send_partial_i
#if defined (ACE_HAS_WINSOCK2) && (ACE_HAS_WINSOCK2 != 0)
  ACE_UINT64 size {};
  for (int i {}; i < n; ++i)
    {
      size += buffers[i].iov_len;
    }
  // The original send failed. Retry only if a smaller nonempty prefix exists.
  if (size <= 1)
    {
      errno = ENOBUFS;
      return -1;
    }

  std::unique_ptr<WSABUF[]> remaining (new (std::nothrow) WSABUF[n]);
  if (!remaining)
    {
      errno = ENOMEM;
      return -1;
    }
  for (int i {}; i < n; ++i)
    {
      remaining[i] = {buffers[i].iov_len, buffers[i].iov_base};
    }

  while (size > 1)
    {
      ACE_UINT64 remove = size / 2;
      size -= remove;
      while (remove >= remaining[n - 1].len)
        {
          remove -= remaining[--n].len;
        }
      remaining[n - 1].len -= static_cast<ULONG> (remove);

      DWORD bytes_sent {};
      int const result = ::WSASend (reinterpret_cast<SOCKET> (handle), remaining.get (), n,
                                    &bytes_sent, 0, nullptr, nullptr);
      if (result != SOCKET_ERROR)
        {
          return static_cast<ssize_t> (bytes_sent);
        }
      ACE_OS::set_errno_to_wsa_last_error ();
      if (errno != ENOBUFS || bytes_sent != 0)
        {
          return -1;
        }
    }

  return -1;
#else
  ACE_UNUSED_ARG (handle);
  ACE_UNUSED_ARG (buffers);
  ACE_UNUSED_ARG (n);
  ACE_NOTSUP_RETURN (-1);
#endif /* ACE_HAS_WINSOCK2 */
}

ssize_t
ACE_OS::send_partial_i (ACE_HANDLE handle,
                        char const *buf,
                        size_t len,
                        int flags)
{
  // the divide and conquer logic should remain consistent
  // with sendv_partial_i
#if !defined (ACE_LACKS_SEND) && defined (ACE_WIN32)
  while (len > 1)
    {
      len -= len / 2;
      int const result = ::send (reinterpret_cast<SOCKET> (handle), buf, static_cast<int> (len), flags);
      if (result != SOCKET_ERROR)
        {
          return result;
        }
      ACE_OS::set_errno_to_wsa_last_error ();
      if (errno != ENOBUFS)
        {
          return -1;
        }
    }

  errno = ENOBUFS;
  return -1;
#else
  ACE_UNUSED_ARG (handle);
  ACE_UNUSED_ARG (buf);
  ACE_UNUSED_ARG (len);
  ACE_UNUSED_ARG (flags);
  ACE_NOTSUP_RETURN (-1);
#endif /* ACE_LACKS_SEND && ACE_WIN32 */
}

#if !defined ACE_LACKS_RECVMSG && defined ACE_HAS_WINSOCK2 && ACE_HAS_WINSOCK2
int ACE_OS::recvmsg_win32_i (ACE_HANDLE handle,
                             msghdr *msg,
                             int flags,
                             unsigned long &bytes_received)
{
  static GUID wsaRcvMsgGuid = WSAID_WSARECVMSG;
  LPFN_WSARECVMSG wsaRcvMsg = 0;
  unsigned long ioctlN = 0;
  SOCKET const sock = reinterpret_cast<SOCKET> (handle);
  if (::WSAIoctl (sock, SIO_GET_EXTENSION_FUNCTION_POINTER,
                  &wsaRcvMsgGuid, sizeof wsaRcvMsgGuid,
                  &wsaRcvMsg, sizeof wsaRcvMsg,
                  &ioctlN, 0, 0))
    {
      ACE_OS::set_errno_to_wsa_last_error ();
      return -1;
    }

  if (!wsaRcvMsg)
    {
      ACE_NOTSUP_RETURN (-1);
    }

  WSAMSG wsaMsg =
  {
    msg->msg_name,
    msg->msg_namelen,
    reinterpret_cast<WSABUF *> (msg->msg_iov),
    static_cast<unsigned long> (msg->msg_iovlen),
    {
      static_cast<unsigned long> (msg->msg_controllen),
      static_cast<char *> (msg->msg_control),
    },
    static_cast<unsigned long> (flags),
  };

  if (wsaRcvMsg (sock, &wsaMsg, &bytes_received, 0, 0))
    {
      ACE_OS::set_errno_to_wsa_last_error ();
      return -1;
    }

  msg->msg_namelen = wsaMsg.namelen;
  msg->msg_controllen = static_cast<int> (wsaMsg.Control.len);
  return 0;
}

int ACE_OS::sendmsg_win32_i (ACE_HANDLE handle,
                             msghdr const *msg,
                             int flags,
                             unsigned long &bytes_sent)
{
#  if _WIN32_WINNT >= 0x0600
  WSAMSG wsaMsg =
  {
    msg->msg_name,
    msg->msg_namelen,
    reinterpret_cast<WSABUF *> (msg->msg_iov),
    static_cast<unsigned long> (msg->msg_iovlen),
    {
      static_cast<unsigned long> (msg->msg_controllen),
      static_cast<char *> (msg->msg_control),
    },
    static_cast<unsigned long> (flags),
  };

  SOCKET const sock = reinterpret_cast<SOCKET> (handle);
  if (::WSASendMsg (sock, &wsaMsg, wsaMsg.dwFlags, &bytes_sent, 0, 0))
    {
      ACE_OS::set_errno_to_wsa_last_error ();
      return -1;
    }

  return 0;
#  else
  ACE_UNUSED_ARG (handle);
  ACE_UNUSED_ARG (msg);
  ACE_UNUSED_ARG (flags);
  ACE_UNUSED_ARG (bytes_sent);
  ACE_NOTSUP_RETURN (-1);
#  endif
}
#endif

ACE_END_VERSIONED_NAMESPACE_DECL
