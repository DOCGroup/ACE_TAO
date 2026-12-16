#include "ace/os_include/sys/os_time.h"
#include "ace/os_include/os_errno.h"

#if defined (ACE_VXWORKS) || defined (ACE_HAS_CLOCK_GETTIME_REALTIME) || defined (ACE_LACKS_GETTIMEOFDAY)
#  include "ace/OS_NS_time.h"
#endif /* ACE_VXWORKS || ACE_HAS_CLOCK_REALTIME */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_INLINE ACE_Time_Value
ACE_OS::gettimeofday ()
{
  // ACE_OS_TRACE ("ACE_OS::gettimeofday");

#if defined (ACE_LACKS_GETTIMEOFDAY) && defined (ACE_HAS_CLOCK_GETTIME)
  timespec ts;
  if (ACE_OS::clock_gettime (CLOCK_REALTIME, &ts) == -1)
    {
      return ACE_Time_Value (-1);
    }

  return ACE_Time_Value (ts);
#elif defined (ACE_WIN32)
  FILETIME tfile;
  ::GetSystemTimeAsFileTime (&tfile);
  return ACE_Time_Value (tfile);
#elif defined (ACE_HAS_TIMEZONE_GETTIMEOFDAY) || \
      defined (ACE_HAS_VOIDPTR_GETTIMEOFDAY) || \
      defined (ACE_HAS_SVR4_GETTIMEOFDAY)
  timeval tv;
  return ::gettimeofday (&tv, nullptr) == -1 ? ACE_Time_Value (-1) : ACE_Time_Value (tv);
#elif defined (ACE_VXWORKS)
  timespec ts;
  if (ACE_OS::clock_gettime (CLOCK_REALTIME, &ts) == -1)
    {
      return ACE_Time_Value (-1);
    }
  return ACE_Time_Value (ts.tv_sec, ts.tv_nsec / 1000L);
#elif defined (ACE_MQX)
  TIME_STRUCT ts;
  _time_get (&ts);
  return ACE_Time_Value (ts.SECONDS, ts.MILLISECONDS * 1000);
#elif defined (ACE_LACKS_GETTIMEOFDAY)
  ACE_NOTSUP_RETURN (ACE_Time_Value (-1));
#else
  timeval tv;
  return ::gettimeofday (&tv) == -1 ? ACE_Time_Value (-1) : ACE_Time_Value (tv);
#endif
}

ACE_INLINE ACE_Time_Value
ACE_OS::gettimeofday_ ()
{
  return ACE_OS::gettimeofday ();
}

ACE_END_VERSIONED_NAMESPACE_DECL
