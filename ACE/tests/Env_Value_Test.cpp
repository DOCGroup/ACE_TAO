/// @file Env_Value_Test.cpp
/// @brief This is a simple test to make sure the Env_Value template is
/// working correctly.
///
/// @author Chris Cleeland <cleeland@cs.wustl.edu>

#include "test_config.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_string.h"
#include "ace/Process.h"
#include "ace/Env_Value_T.h"
#include "ace/SString.h"

#define TEST_THIS(type, varname, defval, expval) \
do { \
  ACE_Env_Value<type> val (varname, (defval)); \
  if (val != (expval)) { \
    ACE_ERROR ((LM_ERROR, \
               ACE_TEXT ("val %d does not match expected value of %d\n"), \
               (int) (type) val, (int) (expval))); \
  } \
} while (0)

int
run_main (int, ACE_TCHAR* [])
{
#ifdef ACE_LACKS_PUTENV
    ACE_START_TEST (ACE_TEXT ("Env_Value_Test"));
    ACE_END_TEST;
#else
  // Only Win32 can set wide-char environment strings. So, for all
  // others, use char string literals regardless of ACE_USES_WCHAR.
#  if defined (ACE_WIN32)
  ACE_OS::putenv (ACE_TEXT ("TEST_VALUE_POSITIVE=10.2"));
  ACE_OS::putenv (ACE_TEXT ("TEST_VALUE_NEGATIVE=-10.2"));
#  else
  ACE_OS::putenv ("TEST_VALUE_POSITIVE=10.2");
  ACE_OS::putenv ("TEST_VALUE_NEGATIVE=-10.2");
#  endif /* ACE_WIN32 */
    {
    ACE_START_TEST (ACE_TEXT ("Env_Value_Test"));

      ACE_Env_Value<int> unbound;
      if (unbound.varname () != nullptr || static_cast<int> (unbound) != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("Default Env_Value state was not initialized\n")));
        }

      TEST_THIS (int, ACE_TEXT ("TEST_VALUE_POSITIVE"), 4, 10);
      TEST_THIS (double, ACE_TEXT ("TEST_VALUE_POSITIVE"), -1.0, 10.2);
      TEST_THIS (long, ACE_TEXT ("TEST_VALUE_POSITIVE"), 0, 10);
      TEST_THIS (unsigned long, ACE_TEXT ("TEST_VALUE_POSITIVE"), 0, 10);
      TEST_THIS (short, ACE_TEXT ("TEST_VALUE_POSITIVE"), 0, 10);
      TEST_THIS (unsigned short, ACE_TEXT ("TEST_VALUE_POSITIVE"), 0, 10);

      TEST_THIS (int, ACE_TEXT ("TEST_VALUE_NEGATIVE"), 4, -10);
      TEST_THIS (double, ACE_TEXT ("TEST_VALUE_NEGATIVE"), -1.0, -10.2);
      TEST_THIS (long, ACE_TEXT ("TEST_VALUE_NEGATIVE"), 0, -10L);
      TEST_THIS (unsigned long, ACE_TEXT ("TEST_VALUE_NEGATIVE"), 0, (unsigned long) -10);
      TEST_THIS (short, ACE_TEXT ("TEST_VALUE_NEGATIVE"), 0, -10);
      TEST_THIS (unsigned short, ACE_TEXT ("TEST_VALUE_NEGATIVE"), 0, (unsigned short) -10);

      struct Expansion_Case
      {
        ACE_TCHAR const *input;
        ACE_TCHAR const *expected;
      };
      Expansion_Case const expansion_cases[] = {
        {ACE_TEXT ("$TEST_VALUE_POSITIVE"), ACE_TEXT ("10.2")},
        {ACE_TEXT ("prefix/$TEST_VALUE_NEGATIVE/suffix"),
         ACE_TEXT ("prefix/-10.2/suffix")},
        {ACE_TEXT ("plain text"), ACE_TEXT ("plain text")},
        {ACE_TEXT (""), ACE_TEXT ("")}
      };
      for (Expansion_Case const &test_case : expansion_cases)
        {
          ACE_TCHAR *expanded = ACE_OS::strenvdup (test_case.input);
          ACE_TEST_ASSERT (expanded != nullptr);
          ACE_TEST_ASSERT (ACE_OS::strcmp (expanded, test_case.expected) == 0);
          ACE_OS::free (expanded);
        }

      ACE_TCHAR const* const defstr = ACE_TEXT ("Sarah Cleeland is Two!");

      ACE_Env_Value<ACE_TString> sval1 (ACE_TEXT ("This_Shouldnt_Be_Set_Hopefully"),
                                        defstr);
      if (ACE_OS::strcmp (static_cast<ACE_TString>(sval1).c_str(), defstr) != 0) {
        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("Mismatch: %s should be %s\n"),
                    static_cast<ACE_TString>(sval1).c_str(), defstr));
      }

      const ACE_TString strval(ACE_TEXT("-10.2"));

      ACE_Env_Value<ACE_TString> sval2 (ACE_TEXT ("TEST_VALUE_NEGATIVE"),
                                        defstr);
      if (ACE_OS::strcmp (static_cast<ACE_TString>(sval2).c_str(), strval.c_str()) != 0) {
        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("Mismatch: %s should be %s\n"),
                    static_cast<ACE_TString>(sval2).c_str(), strval.c_str()));
      }
      ACE_END_TEST;
    }
#endif // ACE_LACKS_PUTENV
  return 0;
}

