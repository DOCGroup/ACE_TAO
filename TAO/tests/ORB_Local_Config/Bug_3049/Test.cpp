/// @author Phil Mesnier <mesnier_p@ociweb.com>

#include "tao/corba.h"
#include "tao/ORB_Core.h"
#include "ace/ARGV.h"
#include "ace/Dynamic_Service.h"
#include "Service_Configuration_Per_ORB.h"

ACE_TCHAR const argA[] = ACE_TEXT ("AAA -ORBGestalt LOCAL -ORBId ORB-A");
ACE_TCHAR const argB[] = ACE_TEXT ("BBB -ORBGestalt LOCAL -ORBId ORB-B -ORBSvcConf a.conf");
ACE_TCHAR const argC[] = ACE_TEXT ("BBB -ORBGestalt ORB:ORB-B -ORBId ORB-C");

/// Tests Bug 3049 across three ORBs: ORB-A is the default ORB and uses the
/// global configuration; ORB-B loads a service in its local configuration,
/// and ORB-C shares ORB-B's configuration. The service should be visible
/// through ORB-C but remain unavailable globally.
int
testBug3049 (int, ACE_TCHAR *[])
{
  ACE_TRACE ("testBug3049");

  try
  {
    ACE_ARGV arg0(argA);
    int n = arg0.argc();
    CORBA::ORB_var ORBA = CORBA::ORB_init(n,arg0.argv());

    ACE_ARGV arg1(argB);
    n = arg1.argc();
    CORBA::ORB_var ORBB = CORBA::ORB_init(n,arg1.argv());

    ACE_ARGV arg2(argC);
    n = arg2.argc();
    CORBA::ORB_var ORBC = CORBA::ORB_init(n,arg2.argv());

    // Confirm that ORBC has SHMIOP, which it inherits from ORBB, and
    // that SHMIOP is not available in the global context

    ACE_Service_Object *so = 0;
    int error = 0;
    so = ACE_Dynamic_Service<ACE_Service_Object>::instance ("SHMIOP_Factory");
    if (so != 0)
      {
        error++;
        ACE_ERROR ((LM_DEBUG,
                      ACE_TEXT ("Unexpected to find SHMIOP_Factory globally\n")));
      }

    so = ACE_Dynamic_Service<ACE_Service_Object>::instance
      (ORBC->orb_core()->configuration(), "SHMIOP_Factory");
    if (so == 0)
      {
        error++;
        ACE_ERROR ((LM_DEBUG,
                    ACE_TEXT("Failed to find ")
                    ACE_TEXT("SHMIOP_Factory in ORBC\n")));
      }

    ORBA->destroy();

    ORBB->destroy();

    ORBC->destroy();

    if (error > 0)
      return -1;
  }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Unhandled exception caught");
      return -1;
    }
  catch (...)
    {
      ACE_ERROR_RETURN ((LM_DEBUG, ACE_TEXT ("Unexpected exception\n")), -1);
    }

  return 0;
}

/// Runs the Bug 3049 test.
int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  return testBug3049 (argc, argv);
}
