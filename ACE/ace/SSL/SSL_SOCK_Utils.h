/**
 * @file SSL_SOCK_Utils.h
 * @brief Internal helpers shared by the SSL socket acceptor and connector.
 */

#ifndef ACE_SSL_SOCK_UTILS_H
#define ACE_SSL_SOCK_UTILS_H

#include /**/ "ace/pre.h"

#include "ace/Handle_Set.h"
#include "ace/OS_Errno.h"

#include <openssl/ssl.h>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

namespace ACE_SSL_SOCK_Utils
{
  inline bool valid_handle (ACE_HANDLE const handle)
  {
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
    if (handle < 0)
      {
        errno = EINVAL;
        return false;
      }
#else
    // Array-based handle sets (Windows, MQX) accept any socket value;
    // MQX RTCS handles are addresses and can be negative as an int.
    ACE_UNUSED_ARG (handle);
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */
    return true;
  }

  inline bool set_handle_bit (ACE_HANDLE handle,
                              ACE_Handle_Set &handles)
  {
    return handles.set_bit_checked (handle) == 0;
  }

  inline bool set_wanted_handle_bit (SSL *session,
                                     ACE_HANDLE handle,
                                     ACE_Handle_Set &read_handles,
                                     ACE_Handle_Set &write_handles)
  {
    if (SSL_want_write (session))
      {
        return set_handle_bit (handle, write_handles);
      }

    if (SSL_want_read (session))
      {
        return set_handle_bit (handle, read_handles);
      }

    return false;
  }
}

ACE_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"

#endif /* ACE_SSL_SOCK_UTILS_H */
