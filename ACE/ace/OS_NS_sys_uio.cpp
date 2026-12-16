#include "ace/OS_NS_sys_uio.h"

#if !defined (ACE_HAS_INLINED_OSCALLS)
# include "ace/OS_NS_sys_uio.inl"
#endif /* ACE_HAS_INLINED_OSCALLS */

#include "ace/OS_Memory.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_unistd.h"
#include <algorithm>
#include <cstdint>
#include <limits>

#ifdef ACE_HAS_ALLOC_HOOKS
# include "ace/Global_Macros.h"
# include "ace/Malloc_Base.h"
#endif

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

#if defined (ACE_LACKS_READV) || defined (ACE_LACKS_WRITEV)
namespace
{
  ssize_t transfer_size (iovec const *iov, int n)
  {
    if (n < 0)
      {
        errno = EINVAL;
        return -1;
      }
    std::uintmax_t limit = (std::numeric_limits<ssize_t>::max) ();
#if defined (ACE_WIN32)
    // ReadFile and WriteFile take a DWORD byte count.
    limit = (std::min) (limit, static_cast<std::uintmax_t> ((std::numeric_limits<DWORD>::max) ()));
#endif
    std::uintmax_t total {};
    for (int i = 0; i < n; ++i)
      {
        std::uintmax_t const length = static_cast<std::uintmax_t> (iov[i].iov_len);
        if (length > limit - total)
          {
            errno = EINVAL;
            return -1;
          }
        total += length;
      }
    return static_cast<ssize_t> (total);
  }
}
#endif

#if defined (ACE_LACKS_READV)

// "Fake" readv for operating systems without it.  Note that this is
// thread-safe.

ssize_t
ACE_OS::readv_emulation (ACE_HANDLE handle,
                         const iovec *iov,
                         int n)
{
  ACE_OS_TRACE ("ACE_OS::readv_emulation");

  ssize_t const length = transfer_size (iov, n);
  if (length < 0)
    {
      return -1;
    }

  // In case there's a single element, skip the memcpy.
  if (1 == n)
    {
      return ACE_OS::read (handle, iov[0].iov_base, iov[0].iov_len);
    }

  char *buf;
# ifdef ACE_HAS_ALLOC_HOOKS
  ACE_ALLOCATOR_RETURN (buf,
                        static_cast<char *> (ACE_Allocator::instance ()->malloc (length)),
                        -1);
# else
  ACE_NEW_RETURN (buf,
                  char[length],
                  -1);
# endif /* ACE_HAS_ALLOC_HOOKS */

  ssize_t const received = ACE_OS::read (handle, buf, length);
  if (received > 0)
    {
      size_t remaining = static_cast<size_t> (received);
      char const *ptr = buf;
      for (int i = 0; i < n && remaining != 0; ++i)
        {
          size_t const copied = (std::min) (remaining, static_cast<size_t> (iov[i].iov_len));
          if (copied != 0)
            {
              ACE_OS::memcpy (iov[i].iov_base, ptr, copied);
              ptr += copied;
              remaining -= copied;
            }
        }
    }

# ifdef ACE_HAS_ALLOC_HOOKS
  ACE_Allocator::instance ()->free (buf);
# else
  delete [] buf;
# endif /* ACE_HAS_ALLOC_HOOKS */
  return received;
}
#endif /* ACE_LACKS_READV */

#if defined (ACE_LACKS_WRITEV)

// "Fake" writev for operating systems without it.  Note that this is
// thread-safe.

ssize_t
ACE_OS::writev_emulation (ACE_HANDLE handle, const iovec *iov, int n)
{
  ACE_OS_TRACE ("ACE_OS::writev_emulation");

  ssize_t const length = transfer_size (iov, n);
  if (length < 0)
    {
      return -1;
    }

  // 'handle' may be a datagram socket (or similar) so this operation
  // must not be divided into multiple smaller writes.

  if (n == 1)
    {
      return ACE_OS::write (handle, iov[0].iov_base, iov[0].iov_len);
    }

  char *buf;
# ifdef ACE_HAS_ALLOC_HOOKS
  ACE_ALLOCATOR_RETURN (buf,
                        static_cast<char *> (ACE_Allocator::instance ()->malloc (length)),
                        -1);
# else
  ACE_NEW_RETURN (buf, char[length], -1);
# endif /* ACE_HAS_ALLOC_HOOKS */

  char *iter = buf;
  for (int i = 0; i < n; ++i)
    {
      if (iov[i].iov_len != 0)
        {
          ACE_OS::memcpy (iter, iov[i].iov_base, iov[i].iov_len);
          iter += iov[i].iov_len;
        }
    }

  ssize_t const result = ACE_OS::write (handle, buf, length);

# ifdef ACE_HAS_ALLOC_HOOKS
  ACE_Allocator::instance ()->free (buf);
# else
  delete[] buf;
# endif /* ACE_HAS_ALLOC_HOOKS */

  return result;
}
# endif /* ACE_LACKS_WRITEV */

ACE_END_VERSIONED_NAMESPACE_DECL
