#ifndef TAO_IMR_IOR_FILE_H
#define TAO_IMR_IOR_FILE_H

#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_errno.h"

namespace ImR_IOR_File
{
  inline int
  write (ACE_TCHAR const *filename, char const *ior)
  {
    FILE *const file = ACE_OS::fopen (filename, ACE_TEXT ("w"));
    if (file == nullptr)
      {
        return -1;
      }
    if (ACE_OS::fputs (ior, file) == EOF)
      {
        int const write_errno = errno;
        ACE_OS::fclose (file);
        errno = write_errno;
        return -1;
      }
    return ACE_OS::fclose (file);
  }
}

#endif
