#include "ace/Log_Msg.h"
#include <cstring>

#include "orbsvcs/Notify/MonitorControl/Control.h"
#include "tao/Exception.h"

#if defined (TAO_HAS_MONITOR_FRAMEWORK) && (TAO_HAS_MONITOR_FRAMEWORK == 1)

static ACE_CString command;

class ControlTest : public TAO_NS_Control
{
public:
  ControlTest (ACE_CString const & name)
    : TAO_NS_Control (name.c_str ())
  {
  }

  bool execute (char const *cmd) override
  {
    command = cmd;
    return (std::strcmp (cmd, TAO_NS_CONTROL_SHUTDOWN) == 0);
  }
};

void
error (char const *msg)
{
  ACE_ERROR ((LM_ERROR, "%s\n", msg));
  ACE_OS::exit (1);
}

#endif /* TAO_HAS_MONITOR_FRAMEWORK==1 */

int
ACE_TMAIN (int, ACE_TCHAR*[])
{
#if defined (TAO_HAS_MONITOR_FRAMEWORK) && (TAO_HAS_MONITOR_FRAMEWORK == 1)

  try
    {
      ACE_CString name ("Control Test");
      ControlTest ct (name);

      if (name != ct.name ())
        {
          error ("The TAO_NS_Control name does not work");
        }

      if (ct.execute (TAO_NS_CONTROL_REMOVE_CONSUMER))
        {
          error ("The control object should have returned false");
        }

      if (!ct.execute (TAO_NS_CONTROL_SHUTDOWN))
        {
          error ("The control object shouldn't have returned false");
        }

      if (command != TAO_NS_CONTROL_SHUTDOWN)
        {
          error ("The TAO_NS_Control callback does not work");
        }
    }
  catch (CORBA::Exception const & ex)
    {
      ex._tao_print_exception ("Control: ");
      error ("Caught a CORBA exception");
    }
  catch (...)
    {
      error ("Caught an unexpected exception type");
    }

#endif /* TAO_HAS_MONITOR_FRAMEWORK==1 */

  return 0;
}
