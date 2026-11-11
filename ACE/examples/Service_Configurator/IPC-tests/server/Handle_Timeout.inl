#include "ace/Service_Config.h"
#include "ace/Get_Opt.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_string.h"
#include "ace/Truncate.h"

ACE_INLINE
Handle_Timeout::Handle_Timeout () : count (0)
{
}

ACE_INLINE int
Handle_Timeout::info (ACE_TCHAR **strp, size_t length) const
{
  ACE_TCHAR buf[BUFSIZ];

  ACE_OS::strcpy (buf, ACE_TEXT("# tests timeout facility\n"));

  if (*strp == nullptr && (*strp = ACE_OS::strdup (buf)) == nullptr)
    {
      return -1;
    }
  else
    {
      ACE_OS::strncpy (*strp, buf, length);
    }

  return ACE_Utils::truncate_cast<int> (ACE_OS::strlen (buf));
}

ACE_INLINE int
Handle_Timeout::init (int argc, ACE_TCHAR *argv[])
{
  ACE_Time_Value delta (10);
  ACE_Time_Value interval (1);
  ACE_Get_Opt    get_opt (argc, argv, ACE_TEXT("a:d:i:"), 0);
  intptr_t       arg {};

  for (int c; (c = get_opt ()) != -1; )
     switch (c)
       {
       case 'd':
         delta.sec (ACE_OS::atoi (get_opt.opt_arg ()));
         break;
       case 'i':
         interval.sec (ACE_OS::atoi (get_opt.opt_arg ()));
         break;
       case 'a':
         arg = ACE_OS::atoi (get_opt.opt_arg ());
         break;
       default:
         break;
       }

  if (ACE_Reactor::instance ()->schedule_timer (this,
                                                reinterpret_cast<void *> (arg),
                                                delta,
                                                interval) == -1)
    {
      return -1;
    }
  else
    {
      return 0;
    }
}

ACE_INLINE int
Handle_Timeout::fini ()
{
  return 0;
}

ACE_INLINE ACE_HANDLE
Handle_Timeout::get_handle () const
{
  return ACE_INVALID_HANDLE;
}

ACE_INLINE int
Handle_Timeout::handle_timeout (ACE_Time_Value const &tv,
                                void const *arg)
{
  if (this->count++ >= 10)
    return -1; // Automatically cancel periodic timer...

  // Cast arg to a long, first, because a pointer is the same
  // size as a long on all current ACE platforms.
  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("time for this(%u) expired at (%d, %d) with arg = %d\n"),
              this,
              tv.sec (),
              tv.usec (),
              (int) (ptrdiff_t) arg));
  return 0;
}
