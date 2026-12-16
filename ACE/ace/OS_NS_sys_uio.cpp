#include "ace/OS_NS_sys_uio.h"

#if !defined (ACE_HAS_INLINED_OSCALLS)
# include "ace/OS_NS_sys_uio.inl"
#endif /* ACE_HAS_INLINED_OSCALLS */

#include "ace/OS_Errno.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_unistd.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <new>

#ifdef ACE_HAS_ALLOC_HOOKS
# include "ace/Malloc_Base.h"
#endif

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

#if defined (ACE_LACKS_READV) || defined (ACE_LACKS_WRITEV)
namespace
{
  struct Buffer_Deleter
  {
#if defined (ACE_HAS_ALLOC_HOOKS)
    ACE_Allocator *allocator;
#endif

    void operator() (char *p) const
    {
      ACE_Errno_Guard const guard (errno);
#if defined (ACE_HAS_ALLOC_HOOKS)
      this->allocator->free (p);
#else
      delete[] p;
#endif
    }
  };

  using Transfer_Buffer = std::unique_ptr<char[], Buffer_Deleter>;

  Transfer_Buffer allocate_buffer (size_t size)
  {
#if defined (ACE_HAS_ALLOC_HOOKS)
    ACE_Allocator *const allocator = ACE_Allocator::instance ();
    Transfer_Buffer buffer (static_cast<char *> (allocator->malloc (size)), Buffer_Deleter {allocator});
#else
    Transfer_Buffer buffer (new (std::nothrow) char[size]);
#endif
    if (!buffer)
      {
        errno = ENOMEM;
      }
    return buffer;
  }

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

  Transfer_Buffer const buffer = allocate_buffer (length);
  if (!buffer)
    {
      return -1;
    }

  ssize_t const received = ACE_OS::read (handle, buffer.get (), length);
  if (received > 0)
    {
      size_t remaining = static_cast<size_t> (received);
      char const *ptr = buffer.get ();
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

  Transfer_Buffer const buffer = allocate_buffer (length);
  if (!buffer)
    {
      return -1;
    }

  char *iter = buffer.get ();
  for (int i = 0; i < n; ++i)
    {
      if (iov[i].iov_len != 0)
        {
          ACE_OS::memcpy (iter, iov[i].iov_base, iov[i].iov_len);
          iter += iov[i].iov_len;
        }
    }

  return ACE_OS::write (handle, buffer.get (), length);
}
# endif /* ACE_LACKS_WRITEV */

ACE_END_VERSIONED_NAMESPACE_DECL
