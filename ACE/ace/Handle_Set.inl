// -*- C++ -*-
#include "ace/Log_Category.h"
#include "ace/OS_NS_errno.h"
#include <memory>

#if defined (ACE_HAS_STRINGS)
#  include "ace/os_include/os_strings.h"
#endif /* ACE_HAS_STRINGS */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/// Initialize the bitmask to all 0s and reset the associated fields.
ACE_INLINE void
ACE_Handle_Set::reset ()
{
  ACE_TRACE ("ACE_Handle_Set::reset");
  this->max_handle_ = ACE_INVALID_HANDLE;
#if defined (ACE_HAS_BIG_FD_SET)
  this->min_handle_ = NUM_WORDS * WORDSIZE;
#endif /* ACE_HAS_BIG_FD_SET */
  this->size_ = 0;
  // #if !defined (ACE_HAS_BIG_FD_SET)      Why is this here?  -Steve Huston
  FD_ZERO (std::addressof (this->mask_));
  // #endif /* ACE_HAS_BIG_FD_SET */
}

#if defined (ACE_HAS_BIG_FD_SET)
ACE_INLINE ACE_Handle_Set &
ACE_Handle_Set::operator = (ACE_Handle_Set const &rhs)
{
  ACE_TRACE ("ACE_Handle_Set::operator =");

  if (rhs.size_ > 0)
    {
      this->size_ = rhs.size_;
      this->max_handle_ = rhs.max_handle_;
      this->min_handle_ = rhs.min_handle_;
      this->mask_ = rhs.mask_;
    }
  else
    {
      this->reset ();
    }

  return *this;
}

ACE_INLINE
ACE_Handle_Set::ACE_Handle_Set (ACE_Handle_Set const &rhs)
{
  ACE_TRACE ("ACE_Handle_Set::ACE_Handle_Set");

  if (rhs.size_ > 0)
    {
      this->size_ = rhs.size_;
      this->max_handle_ = rhs.max_handle_;
      this->min_handle_ = rhs.min_handle_;
      this->mask_ = rhs.mask_;
    }
  else
    {
      this->reset ();
    }
}
#endif /* ACE_HAS_BIG_FD_SET */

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
  int width {};
  for (u_int i {}; i < this->mask_.fd_count; ++i)
    {
      int const candidate_width = this->mask_.fd_array[i] + 1;
      if (width < candidate_width)
        {
          width = candidate_width;
        }
    }
  return width;
#else
  return this->max_set () + 1;
#endif /* ACE_WIN32 */
}

/// Checks whether handle is enabled.
ACE_INLINE bool
ACE_Handle_Set::is_set (ACE_HANDLE handle) const
{
  ACE_TRACE ("ACE_Handle_Set::is_set");

  fd_set *set = const_cast<fd_set *> (std::addressof (this->mask_));
  bool ret = FD_ISSET (handle, set);

#if defined (ACE_HAS_BIG_FD_SET)
  ret = ret && this->size_ > 0;
#elif defined (ACE_VXWORKS) && ACE_VXWORKS >= 0x690
  ret = ret != 0;
#endif
  return ret;
}

ACE_INLINE int
ACE_Handle_Set::handle_error (ACE_HANDLE handle)
{
#if defined (ACE_WIN32)
  return handle == ACE_INVALID_HANDLE ? EBADF : 0;
#elif defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  return handle < 0 ? EBADF : 0;
#else
  if (handle < 0)
    {
      return EBADF;
    }
  return handle < ACE_Handle_Set::MAXSIZE ? 0 : EINVAL;
#endif /* ACE_WIN32 */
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

  return this->is_set (handle);
}

/// Enables the handle.
ACE_INLINE void
ACE_Handle_Set::set_bit (ACE_HANDLE handle)
{
  ACE_TRACE ("ACE_Handle_Set::set_bit");
  if ((handle != ACE_INVALID_HANDLE)
      && (!this->is_set (handle)))
    {
#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
      FD_SET ((SOCKET) handle,
              std::addressof (this->mask_));
      ++this->size_;
#else /* ACE_HANDLE_SET_USES_FD_ARRAY */
#if defined (ACE_HAS_BIG_FD_SET)
      if (this->size_ == 0)
        {
          FD_ZERO (std::addressof (this->mask_));
        }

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
  if (!this->is_set (handle) && this->num_set () >= ACE_FD_SETSIZE)
    {
      ACE_OS::last_error (ENOSPC);
      return -1;
    }
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */

  this->set_bit (handle);
  return 0;
}

/// Disables the handle.
ACE_INLINE void
ACE_Handle_Set::clr_bit (ACE_HANDLE handle)
{
  ACE_TRACE ("ACE_Handle_Set::clr_bit");

  if ((handle != ACE_INVALID_HANDLE) &&
      (this->is_set (handle)))
    {
      FD_CLR ((ACE_SOCKET) handle,
              std::addressof (this->mask_));
      --this->size_;

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
      if (handle == this->max_handle_)
        {
          this->set_max (this->max_handle_);
        }
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */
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

  this->clr_bit (handle);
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

  if (this->size_ > 0)
    {
      return std::addressof (this->mask_);
    }
  else
    {
      return nullptr;
    }
}

/// Returns a pointer to the underlying fd_set.
ACE_INLINE fd_set *
ACE_Handle_Set::fdset ()
{
  ACE_TRACE ("ACE_Handle_Set::fdset");

  if (this->size_ > 0)
    {
      return std::addressof (this->mask_);
    }
  else
    {
      return nullptr;
    }
}

ACE_END_VERSIONED_NAMESPACE_DECL
