/**
 * @file completion_order.cpp
 * @brief Verify that client completion waits for queued oneway requests.
 */

#include "AppShutdown.h"
#include "Foo_A_ClientEngine.h"
#include "Foo_A_i.h"
#include "tao/ORB_Core.h"
#include "ace/Log_Msg.h"

namespace
{
  bool check_completion_order (CORBA::ORB_ptr orb)
  {
    Foo_A_i servant;
    servant.done ();
    servant.done ();
    TheAppShutdown->wait ();
    if (orb->orb_core ()->has_shutdown ())
      {
        ACE_ERROR_RETURN ((LM_ERROR, "Shutdown ran before queued oneways completed\n"), false);
      }

    CORBA::Long const requests = 2 * Foo_A_ClientEngine::oneway_count;
    for (CORBA::Long i = 1; i < requests; ++i)
      {
        servant.op4 (i);
      }
    TheAppShutdown->wait ();
    if (orb->orb_core ()->has_shutdown ())
      {
        ACE_ERROR_RETURN ((LM_ERROR, "Shutdown ran before the final oneway completed\n"), false);
      }

    servant.op4 (requests);
    TheAppShutdown->wait ();
    if (!orb->orb_core ()->has_shutdown ())
      {
        ACE_ERROR_RETURN ((LM_ERROR, "Shutdown did not run after all requests completed\n"), false);
      }
    return true;
  }
}

int ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);
      TheAppShutdown->init (orb.in (), 2);
      bool const valid = check_completion_order (orb.in ());
      if (!orb->orb_core ()->has_shutdown ())
        {
          orb->shutdown (false);
        }
      TheAppShutdown->wait ();
      orb->destroy ();
      return valid ? 0 : 1;
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Completion-order test");
      return 1;
    }
}
