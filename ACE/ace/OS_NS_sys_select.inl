// -*- C++ -*-
#include <memory>
#include "ace/OS_NS_errno.h"
#include "ace/OS_NS_macros.h"
#include "ace/Time_Value.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

// It would be really cool to add another version of select that would
// function like the one we're defending against below!
ACE_INLINE int
ACE_OS::select (int width,
                fd_set *rfds, fd_set *wfds, fd_set *efds,
                ACE_Time_Value const *timeout)
{
  ACE_OS_TRACE ("ACE_OS::select");
#if defined (ACE_LACKS_SELECT)
  ACE_UNUSED_ARG (width);
  ACE_UNUSED_ARG (rfds);
  ACE_UNUSED_ARG (wfds);
  ACE_UNUSED_ARG (efds);
  ACE_UNUSED_ARG (timeout);
  ACE_NOTSUP_RETURN (-1);
#elif defined (ACE_MQX)
  // RTCS uses 0 to wait indefinitely and UINT32_MAX to poll.
  ACE_UINT32 milliseconds {};
  if (timeout != nullptr)
    {
      if (*timeout < ACE_Time_Value::zero)
        {
          errno = EINVAL;
          return -1;
        }
      if (*timeout == ACE_Time_Value::zero)
        milliseconds = ACE_UINT32_MAX;
      else if (timeout->sec () > ACE_UINT32_MAX / 1000)
        milliseconds = ACE_UINT32_MAX - 1;
      else
        {
          ACE_UINT64 const ms = timeout->get_msec () + (timeout->usec () % 1000 != 0);
          milliseconds = ms >= ACE_UINT32_MAX ? ACE_UINT32_MAX - 1 : static_cast<ACE_UINT32> (ms);
        }
    }
  ACE_SOCKCALL_RETURN (::select (width, rfds, wfds, efds, milliseconds), int, -1);
#else
# if defined (ACE_HAS_NONCONST_SELECT_TIMEVAL)
  timeval copy;
  timeval *timep {};
  if (timeout != nullptr)
    {
      copy = *timeout;
      timep = std::addressof (copy);
    }
# else
  timeval const *timep = nullptr;
  if (timeout != nullptr)
    timep = *timeout;
# endif
  ACE_SOCKCALL_RETURN (::select (width, rfds, wfds, efds, timep),
                       int, -1);
#endif
}

ACE_INLINE int
ACE_OS::select (int width,
                fd_set *rfds, fd_set *wfds, fd_set *efds,
                ACE_Time_Value const &timeout)
{
  return ACE_OS::select (width, rfds, wfds, efds, std::addressof (timeout));
}

ACE_END_VERSIONED_NAMESPACE_DECL
