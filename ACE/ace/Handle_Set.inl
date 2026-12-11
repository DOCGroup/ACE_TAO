// -*- C++ -*-
#include "ace/Log_Category.h"
#include "ace/OS_NS_errno.h"
#include <memory>

#if defined (ACE_HAS_STRINGS)
#  include "ace/os_include/os_strings.h"
#endif /* ACE_HAS_STRINGS */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/// Constructor, initializes the bitmask to all 0s.
ACE_INLINE
ACE_Handle_Set::ACE_Handle_Set ()
{
  ACE_TRACE ("ACE_Handle_Set::ACE_Handle_Set");
  FD_ZERO (std::addressof (this->mask_));
}

/// Initialize the bitmask to all 0s and reset the associated fields.
ACE_INLINE void
ACE_Handle_Set::reset ()
{
  ACE_TRACE ("ACE_Handle_Set::reset");
  this->max_handle_ = ACE_INVALID_HANDLE;
#if defined (ACE_HAS_BIG_FD_SET)
  this->min_handle_ = NUM_WORDS * WORDSIZE;
#endif /* ACE_HAS_BIG_FD_SET */
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  this->size_ = 0;
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */
  // #if !defined (ACE_HAS_BIG_FD_SET)      Why is this here?  -Steve Huston
  FD_ZERO (std::addressof (this->mask_));
  // #endif /* ACE_HAS_BIG_FD_SET */
}

/// Returns the number of the large bit.
ACE_INLINE ACE_HANDLE
ACE_Handle_Set::max_set () const
{
  ACE_TRACE ("ACE_Handle_Set::max_set");
  return this->max_handle_;
}

ACE_INLINE int
ACE_Handle_Set::select_width () const
{
#if defined (ACE_WIN32)
  return 0;
#elif defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  return this->num_set ();
#else
  return this->max_set () + 1;
#endif /* ACE_WIN32 */
}

ACE_INLINE int
ACE_Handle_Set::handle_error (ACE_HANDLE handle)
{
#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  // Array-based sets (Windows, MQX) store socket values as is. MQX RTCS
  // handles are addresses, so a valid handle can be negative as an int.
  return handle == ACE_INVALID_HANDLE ? EBADF : 0;
#else
  if (handle < 0)
    {
      return EBADF;
    }
  return handle < ACE_Handle_Set::MAXSIZE ? 0 : EINVAL;
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */
}

#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
ACE_INLINE SOCKET
ACE_Handle_Set::to_socket (ACE_HANDLE handle)
{
#if defined (ACE_WIN32)
  return reinterpret_cast<SOCKET> (handle);
#else
  return static_cast<SOCKET> (handle);
#endif /* ACE_WIN32 */
}
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */

ACE_INLINE bool
ACE_Handle_Set::is_set_i (ACE_HANDLE handle) const
{
  fd_set *set = const_cast<fd_set *> (std::addressof (this->mask_));
  return FD_ISSET (handle, set);
}

ACE_INLINE void
ACE_Handle_Set::set_bit_i (ACE_HANDLE handle)
{
  if (!this->is_set_i (handle))
    {
#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
      FD_SET (ACE_Handle_Set::to_socket (handle),
              std::addressof (this->mask_));
#else /* ACE_HANDLE_SET_USES_FD_ARRAY */
#if defined (ACE_HAS_BIG_FD_SET)
      if (handle < this->min_handle_)
        {
          this->min_handle_ = handle;
        }
#endif /* ACE_HAS_BIG_FD_SET */

      FD_SET (handle,
              std::addressof (this->mask_));
      ++this->size_;

      if (handle > this->max_handle_)
        {
          this->max_handle_ = handle;
        }
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */
    }
}

ACE_INLINE void
ACE_Handle_Set::clr_bit_i (ACE_HANDLE handle)
{
  if (this->is_set_i (handle))
    {
#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
      FD_CLR (ACE_Handle_Set::to_socket (handle),
              std::addressof (this->mask_));
#else
      FD_CLR (handle,
              std::addressof (this->mask_));
      --this->size_;
      if (handle == this->max_handle_)
        {
          this->set_max (this->max_handle_);
        }
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */
    }
}

/// Checks whether handle is enabled.
ACE_INLINE bool
ACE_Handle_Set::is_set (ACE_HANDLE handle) const
{
  ACE_TRACE ("ACE_Handle_Set::is_set");

  // A handle the set cannot represent is never enabled; do not read
  // past mask_.
  return ACE_Handle_Set::handle_error (handle) == 0
    && this->is_set_i (handle);
}

ACE_INLINE int
ACE_Handle_Set::is_set_checked (ACE_HANDLE handle) const
{
  ACE_TRACE ("ACE_Handle_Set::is_set_checked");

  int const error = ACE_Handle_Set::handle_error (handle);
  if (error != 0)
    {
      ACE_OS::last_error (error);
      return -1;
    }

  return this->is_set_i (handle);
}

/// Enables the handle.
ACE_INLINE void
ACE_Handle_Set::set_bit (ACE_HANDLE handle)
{
  ACE_TRACE ("ACE_Handle_Set::set_bit");

  // Ignore a handle the set cannot represent instead of writing past
  // mask_.
  if (ACE_Handle_Set::handle_error (handle) == 0)
    {
      this->set_bit_i (handle);
    }
}

ACE_INLINE int
ACE_Handle_Set::set_bit_checked (ACE_HANDLE handle)
{
  ACE_TRACE ("ACE_Handle_Set::set_bit_checked");

  int const error = ACE_Handle_Set::handle_error (handle);
  if (error != 0)
    {
      ACE_OS::last_error (error);
      return -1;
    }

#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  // Check the capacity first: membership of an array-based set needs a
  // scan, which set_bit_i() repeats, so only pay for it when the set is
  // full.
  if (this->num_set () >= ACE_FD_SETSIZE && !this->is_set_i (handle))
    {
      ACE_OS::last_error (ENOSPC);
      return -1;
    }
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */

  this->set_bit_i (handle);
  return 0;
}

/// Disables the handle.
ACE_INLINE void
ACE_Handle_Set::clr_bit (ACE_HANDLE handle)
{
  ACE_TRACE ("ACE_Handle_Set::clr_bit");

  if (ACE_Handle_Set::handle_error (handle) == 0)
    {
      this->clr_bit_i (handle);
    }
}

ACE_INLINE int
ACE_Handle_Set::clr_bit_checked (ACE_HANDLE handle)
{
  ACE_TRACE ("ACE_Handle_Set::clr_bit_checked");

  int const error = ACE_Handle_Set::handle_error (handle);
  if (error != 0)
    {
      ACE_OS::last_error (error);
      return -1;
    }

  this->clr_bit_i (handle);
  return 0;
}

/// Returns a count of the number of enabled bits.
ACE_INLINE int
ACE_Handle_Set::num_set () const
{
  ACE_TRACE ("ACE_Handle_Set::num_set");
#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  return this->mask_.fd_count;
#else /* !ACE_HANDLE_SET_USES_FD_ARRAY */
  return this->size_;
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */
}

/// Returns a pointer to the underlying fd_set.
ACE_INLINE
ACE_Handle_Set::operator fd_set *()
{
  ACE_TRACE ("ACE_Handle_Set::operator fd_set *");

  return this->fdset ();
}

/// Returns a pointer to the underlying fd_set.
ACE_INLINE fd_set *
ACE_Handle_Set::fdset ()
{
  ACE_TRACE ("ACE_Handle_Set::fdset");

  return this->num_set () > 0 ? std::addressof (this->mask_) : nullptr;
}

ACE_END_VERSIONED_NAMESPACE_DECL
