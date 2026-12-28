#include "ace/OS_main.h"
#include "ace/OS_NS_fcntl.h"
#include "ace/OS_NS_unistd.h"
#include "ace/Malloc_Base.h"
#include "ace/Service_Config.h"
#include "ace/Read_Buffer.h"
#include "ace/OS_NS_stdlib.h"

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  ACE_HANDLE const handle = argc > 1 ? ACE_OS::open (argv[1], O_RDONLY) : ACE_STDIN;
  int const term = argc > 2 ? ACE_OS::atoi (argv[2]) : EOF;
  int const search = argc > 3 ? ACE_OS::atoi (argv[3]) : '\n';
  int const replace = argc > 4 ? ACE_OS::atoi (argv[4]) : '\0';

  ACE_Read_Buffer rb (handle);

  char *buf = nullptr;

  while ((buf = rb.read (term, search, replace)) != nullptr)
    {
      ACE_OS::write (ACE_STDOUT, buf, rb.size ());
      ACE_Allocator::instance ()->free (buf);
    }
  return 0;
}
