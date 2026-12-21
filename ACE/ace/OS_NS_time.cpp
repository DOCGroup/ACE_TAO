#include "ace/OS_NS_time.h"

#if !defined (ACE_HAS_INLINED_OSCALLS)
# include "ace/OS_NS_time.inl"
#endif /* ACE_HAS_INLINED_OSCALLS */

#if defined (ACE_LACKS_STRPTIME)
# include "ace/os_include/os_ctype.h"
#endif /* ACE_LACKS_STRPTIME */

#include "ace/OS_NS_Thread.h"
#include "ace/OS_NS_string.h"
#include "ace/Object_Manager_Base.h"
#include <ctime>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

char *
ACE_OS::asctime_r (const struct tm *t, char *buf, int buflen)
{
  ACE_OS_TRACE ("ACE_OS::asctime_r");

#if defined (ACE_LACKS_ASCTIME)
  ACE_UNUSED_ARG (t);
  ACE_UNUSED_ARG (buf);
  ACE_UNUSED_ARG (buflen);
  ACE_NOTSUP_RETURN (nullptr);
#else
  constexpr int asctime_buf_size = 26;
  if (buflen < asctime_buf_size)
    {
      errno = ERANGE;
      return nullptr;
    }

# if !defined (ACE_LACKS_ASCTIME_R) && \
     (defined (ACE_HAS_REENTRANT_FUNCTIONS) || defined (ACE_HAS_2_PARAM_ASCTIME_R) || \
      defined (ACE_HAS_SIZET_PTR_ASCTIME_R))
#  if defined (ACE_HAS_2_PARAM_ASCTIME_R)
  return ace_asctime_r_helper (t, buf);
#  elif defined (ACE_HAS_SIZET_PTR_ASCTIME_R)
  size_t native_size = static_cast<size_t> (buflen);
  return ::asctime_r (t, buf, &native_size);
#  else
  return ::asctime_r (t, buf, buflen);
#  endif
# elif defined (ACE_HAS_TR24731_2005_CRT)
  char *result = buf;
  ACE_SECURECRTCALL (asctime_s (buf, static_cast<size_t> (buflen), t), char *, 0, result);
  return result;
# else
  ACE_OS_GUARD
  char const *result = std::asctime (t);
  if (result == nullptr)
    {
      return nullptr;
    }
  ACE_OS::strsncpy (buf, result, buflen);
  return buf;
# endif
#endif /* ACE_LACKS_ASCTIME */
}

ACE_TCHAR *
ACE_OS::ctime_r (const time_t *t, ACE_TCHAR *buf, int buflen)
{
  ACE_OS_TRACE ("ACE_OS::ctime_r");

#if defined (ACE_LACKS_CTIME)
  ACE_UNUSED_ARG (t);
  ACE_UNUSED_ARG (buf);
  ACE_UNUSED_ARG (buflen);
  ACE_NOTSUP_RETURN (nullptr);
#else
  constexpr int ctime_buf_size = 26;

# if !defined (ACE_LACKS_CTIME_R) && \
     (defined (ACE_HAS_REENTRANT_FUNCTIONS) || defined (ACE_HAS_2_PARAM_CTIME_R) || defined (ACE_HAS_SIZET_PTR_CTIME_R))

  char *bufp {};
#   if defined (ACE_USES_WCHAR)
  char narrow_buf[ctime_buf_size];
  bufp = narrow_buf;
#   else
  bufp = buf;
#   endif /* ACE_USES_WCHAR */

  if (buflen < ctime_buf_size)
    {
      errno = ERANGE;
      return nullptr;
    }
#   if defined (ACE_HAS_2_PARAM_CTIME_R)
  ACE_OSCALL (::ctime_r (t, bufp), char *, bufp);
#   else /* ACE_HAS_2_PARAM_CTIME_R */

#      if defined (ACE_USES_WCHAR)
  int const native_buflen = ctime_buf_size;
#      else
  int const native_buflen = buflen;
#      endif
#      if defined (ACE_HAS_SIZET_PTR_CTIME_R)
  size_t native_size = static_cast<size_t> (native_buflen);
  bufp = ::ctime_r (t, bufp, &native_size);
#      else /* ACE_CTIME_R_RETURNS_INT */
  bufp = ::ctime_r (t, bufp, native_buflen);
#      endif /* ACE_CTIME_R_RETURNS_INT */

#   endif /* ACE_HAS_2_PARAM_CTIME_R */

  if (bufp == nullptr)
    {
      return nullptr;
    }

#   if defined (ACE_USES_WCHAR)
  ACE_Ascii_To_Wide wide_buf (bufp);
  wchar_t const *wide_result = wide_buf.wchar_rep ();
  if (wide_result == nullptr)
    {
      return nullptr;
    }
  ACE_OS::strsncpy (buf, wide_result, buflen);
  return buf;
#   else
  return bufp;
#   endif /* ACE_USES_WCHAR */

# elif defined (ACE_HAS_TR24731_2005_CRT)
  if (buflen < ctime_buf_size)
    {
      errno = ERANGE;
      return nullptr;
    }
  ACE_TCHAR *result = buf;
#  if defined (ACE_USES_WCHAR)
  ACE_SECURECRTCALL (_wctime_s (buf, buflen, t), wchar_t *, 0, result);
#  else
  ACE_SECURECRTCALL (ctime_s (buf, buflen, t), char *, 0, result);
#  endif
  return result;

# else
  if (buflen < ctime_buf_size)
    {
      errno = ERANGE;
      return nullptr;
    }

  ACE_OS_GUARD
  char const *result = std::ctime (t);
  if (result == nullptr)
    {
      return nullptr;
    }

#  if defined (ACE_USES_WCHAR)
  ACE_Ascii_To_Wide wide_buf (result);
  wchar_t const *wide_result = wide_buf.wchar_rep ();
  if (wide_result == nullptr)
    {
      return nullptr;
    }
  ACE_OS::strsncpy (buf, wide_result, buflen);
#  else
  ACE_OS::strsncpy (buf, result, buflen);
#  endif /* ACE_USES_WCHAR */
  return buf;
# endif /* !ACE_LACKS_CTIME_R && native ctime_r support */
#endif /* ACE_LACKS_CTIME */
}

struct tm *
ACE_OS::localtime_r (const time_t *t, struct tm *res)
{
  ACE_OS_TRACE ("ACE_OS::localtime_r");
#if defined (ACE_HAS_TR24731_2005_CRT)
  ACE_SECURECRTCALL (localtime_s (res, t), struct tm *, 0, res);
  return res;
#elif defined (ACE_LACKS_LOCALTIME_R)
  ACE_OS_GUARD

  ACE_UNUSED_ARG (res);
  struct tm * res_ptr {};
  ACE_OSCALL (::localtime (t), struct tm *, res_ptr);
  if (res_ptr == nullptr)
    {
      return nullptr;
    }
  else
    {
      *res = *res_ptr;
      return res;
    }
#else
  return ace_localtime_r_helper (t, res);
#endif /* ACE_HAS_TR24731_2005_CRT */
}

time_t
ACE_OS::mktime (struct tm *t)
{
  ACE_OS_TRACE ("ACE_OS::mktime");
#if defined (ACE_HAS_THREADS)  &&  !defined (ACE_HAS_MT_SAFE_MKTIME)
  ACE_OS_GUARD
#endif /* ACE_HAS_THREADS  &&  ! ACE_HAS_MT_SAFE_MKTIME */

  return std::mktime (t);
}

#if defined (ACE_LACKS_STRPTIME)
char *
ACE_OS::strptime_emulation (char const *buf, char const *format, struct tm *tm)
{
  int bi = 0;
  int fi = 0;
  bool percent = false;

  if (!buf || !format)
    return 0;

  while (format[fi] != '\0')
    {
      if (percent)
        {
          percent = false;
          switch (format[fi])
            {
            case '%':                        // an escaped %
              if (buf[bi] == '%')
                {
                  ++fi;
                  ++bi;
                }
              else
                {
                  return const_cast<char*> (buf + bi);
                }
              break;

              /* not supported yet: weekday via locale long/short names
                 case 'a':                        / * weekday via locale * /
                 / * FALL THROUGH * /
                 case 'A':                        / * long/short names * /
                 break;
                 */

              /* not supported yet:
                 case 'b':                        / * month via locale * /
                 / * FALL THROUGH * /
                 case 'B':                        / * long/short names * /
                 / * FALL THROUGH * /
                 case 'h':
                 break;
                 */

              /* not supported yet:
                 case 'c':                        / * %x %X * /
                 break;
                 */

              /* not supported yet:
                 case 'C':                        / * date & time -  * /
                 / * locale long format * /
                 break;
                 */

            case 'd':                        /* day of month (1-31) */
              /* FALL THROUGH */
            case 'e':
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_mday, &bi, &fi, 1, 31))
                {
                  return const_cast<char*> (buf + bi);
                }

              break;

            case 'D':                        /* %m/%d/%y */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_mon, &bi, &fi, 1, 12))
                {
                  return const_cast<char*> (buf + bi);
                }

              --fi;
              tm->tm_mon--;

              if (buf[bi] != '/')
                {
                  return const_cast<char*> (buf + bi);
                }

              ++bi;

              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_mday, &bi, &fi, 1, 31))
                {
                  return const_cast<char*> (buf + bi);
                }

              --fi;
              if (buf[bi] != '/')
                {
                  return const_cast<char*> (buf + bi);
                }
              ++bi;
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_year, &bi, &fi, 0, 99))
                {
                  return const_cast<char*> (buf + bi);
                }
              if (tm->tm_year < 69)
                {
                  tm->tm_year += 100;
                }
              break;

            case 'H':                        /* hour (0-23) */
              /* FALL THROUGH */
            case 'k':
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_hour, &bi, &fi, 0, 23))
                {
                  return const_cast<char*> (buf + bi);
                }
              break;

              /* not supported yet:
                 case 'I':                        / * hour (0-12) * /
                 / * FALL THROUGH * /
                 case 'l':
                 break;
                 */

            case 'j':                        /* day of year (0-366) */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_yday, &bi, &fi, 1, 366))
                {
                  return const_cast<char*> (buf + bi);
                }

              tm->tm_yday--;
              break;

            case 'm':                        /* an escaped % */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_mon, &bi, &fi, 1, 12))
                {
                  return const_cast<char*> (buf + bi);
                }

              tm->tm_mon--;
              break;

            case 'M':                        /* minute (0-59) */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_min, &bi, &fi, 0, 59))
                {
                  return const_cast<char*> (buf + bi);
                }

              break;

              /* not supported yet:
                 case 'p':                        / * am or pm for locale * /
                 break;
                 */

              /* not supported yet:
                 case 'r':                        / * %I:%M:%S %p * /
                 break;
                 */

            case 'R':                        /* %H:%M */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_hour, &bi, &fi, 0, 23))
                {
                  return const_cast<char*> (buf + bi);
                }

              --fi;
              if (buf[bi] != ':')
                {
                  return const_cast<char*> (buf + bi);
                }
              ++bi;
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_min, &bi, &fi, 0, 59))
                {
                  return const_cast<char*> (buf + bi);
                }

              break;

            case 'S':                        /* seconds (0-61) */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_sec, &bi, &fi, 0, 61))
                {
                  return const_cast<char*> (buf + bi);
                }
              break;

            case 'T':                        /* %H:%M:%S */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_hour, &bi, &fi, 0, 23))
                {
                  return const_cast<char*> (buf + bi);
                }

              --fi;
              if (buf[bi] != ':')
                {
                  return const_cast<char*> (buf + bi);
                }
              ++bi;
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_min, &bi, &fi, 0, 59))
                {
                  return const_cast<char*> (buf + bi);
                }

              --fi;
              if (buf[bi] != ':')
                {
                  return const_cast<char*> (buf + bi);
                }
              ++bi;
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_sec, &bi, &fi, 0, 61))
                {
                  return const_cast<char*> (buf + bi);
                }

              break;

            case 'w':                        /* day of week (0=Sun-6) */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_wday, &bi, &fi, 0, 6))
                {
                  return const_cast<char*> (buf + bi);
                }

              break;

              /* not supported yet: date, based on locale
                 case 'x':                        / * date, based on locale * /
                 break;
                 */

              /* not supported yet:
                 case 'X':                        / * time, based on locale * /
                 break;
                 */

            case 'y':                        /* the year - 1900 (0-99) */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_year, &bi, &fi, 0, 99))
                {
                  return const_cast<char*> (buf + bi);
                }

              if (tm->tm_year < 69)
                {
                  tm->tm_year += 100;
                }
              break;

            case 'Y':                        /* the full year (1999) */
              if (!ACE_OS::strptime_getnum
                     (buf + bi, &tm->tm_year, &bi, &fi, 0, 0))
                {
                  return const_cast<char*> (buf + bi);
                }

              tm->tm_year -= 1900;
              break;

            default:                        /* unrecognised */
              return const_cast<char*> (buf + bi);
            } /* switch (format[fi]) */
        }
      else
        { /* if (percent) */
          if (format[fi] == '%')
            {
              percent = true;
              ++fi;
            }
          else
            {
              if (format[fi] == buf[bi])
                {
                  ++fi;
                  ++bi;
                }
              else
                {
                  return const_cast<char*> (buf + bi);
                }
            }
        } /* if (percent) */
    } /* while (format[fi] */

  return const_cast<char*> (buf + bi);
}

int
ACE_OS::strptime_getnum (char const *buf,
                         int *num,
                         int *bi,
                         int *fi,
                         int min,
                         int max)
{
  int i = 0, tmp = 0;

  while (isdigit (buf[i]))
    {
      tmp = (tmp * 10) + (buf[i] - '0');
      if (max && (tmp > max))
        {
          return 0;
        }
      ++i;
    }

  if (tmp < min)
    {
      return 0;
    }
  else if (i)
    {
      *num = tmp;
      (*fi)++;
      *bi += i;
      return 1;
    }
  else
    {
      return 0;
    }
}
#endif /* ACE_LACKS_STRPTIME */

ACE_END_VERSIONED_NAMESPACE_DECL
