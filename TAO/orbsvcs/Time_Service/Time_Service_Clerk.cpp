#include "orbsvcs/Log_Macros.h"
#include "Clerk_i.h"
#include "ace/OS_main.h"

// This is the main driver program for the Time Service clerk.

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  Clerk_i clerk;

  ORBSVCS_DEBUG ((LM_DEBUG,
              "[SERVER] Process/Thread Id : (%P/%t) Time Service clerk\n"));

  try
    {
      int r = clerk.init (argc, argv);
      if (r == -1)
      {
        return 1;
      }
      else
        {
          clerk.run ();
        }
    }
  catch (CORBA::SystemException const &sysex)
    {
      sysex._tao_print_exception ("System Exception");
      return -1;
    }
  catch (CORBA::UserException const &userex)
    {
      userex._tao_print_exception ("User Exception");
      return -1;
    }

  return 0;
}
