#ifndef TAO_IMR_REGISTRY_OPTIONS_H
#define TAO_IMR_REGISTRY_OPTIONS_H

#include "ace/OS_NS_string.h"
#include <limits>
#include <vector>

namespace ImR_Registry_Options
{
  inline LONG
  set_string (HKEY key, ACE_TCHAR const *name, ACE_TCHAR const *value)
  {
    size_t const length = ACE_OS::strlen (value);
    if (length >= (std::numeric_limits<DWORD>::max) () / sizeof (ACE_TCHAR))
      {
        return ERROR_INVALID_DATA;
      }
    DWORD const bytes = static_cast<DWORD> ((length + 1) * sizeof (ACE_TCHAR));
    return ACE_TEXT_RegSetValueEx (key, name, 0, REG_SZ,
                                   reinterpret_cast<BYTE const *> (value), bytes);
  }

  inline bool
  get_string (HKEY key, ACE_TCHAR const *name, std::vector<ACE_TCHAR> &buffer)
  {
    for (;;)
      {
        DWORD bytes {};
        DWORD type {};
        LONG result = ACE_TEXT_RegQueryValueEx (key, name, nullptr, &type, nullptr, &bytes);
        if (result != ERROR_SUCCESS || type != REG_SZ || bytes % sizeof (ACE_TCHAR) != 0)
          {
            return false;
          }

        size_t const count = bytes / sizeof (ACE_TCHAR);
        if (count >= buffer.max_size ())
          {
            return false;
          }
        buffer.resize (count + 1);
        result = ACE_TEXT_RegQueryValueEx (key, name, nullptr, &type,
                                           reinterpret_cast<BYTE *> (buffer.data ()), &bytes);
        if (result == ERROR_MORE_DATA)
          {
            continue;
          }
        if (result != ERROR_SUCCESS || type != REG_SZ || bytes % sizeof (ACE_TCHAR) != 0)
          {
            return false;
          }
        // RegQueryValueEx does not guarantee a terminator for REG_SZ.
        buffer[bytes / sizeof (ACE_TCHAR)] = 0;
        return true;
      }
  }
}

#endif
