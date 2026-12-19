// A simple test for performance of the ACEXML_escape_string() function

#include "ACEXML/common/XML_Util.h"

#include "ace/OS_main.h"
#include "ace/Time_Value.h"
#include "ace/OS_NS_sys_time.h"
#include "ace/Log_Msg.h"
#include <array>
#include <cstddef>

constexpr size_t MAX_ITERATIONS = 100 * 1000;
constexpr size_t NUM_TEST_STRS = 6;

static bool is_escaped (ACEXML_String const &s)
{
  if (s.length () == 0)
  {
    return false;
  }
  if (s[0] != ACE_TEXT('&'))
  {
    return false;
  }
  if (s[s.length() - 1] != ACE_TEXT(';'))
  {
    return false;
  }
  return true;
}

static int run_tests (std::array<ACEXML_String, NUM_TEST_STRS> const& test_strings,
                      size_t const iterations)
{
  // Test 1 - Escape the strings using a new temporary string each iteration.
  ACE_Time_Value start (ACE_OS::gettimeofday ());
  for (size_t i {}; i < iterations; ++i)
  {
    ACEXML_String const tmp = ACEXML_escape_string (test_strings[i % NUM_TEST_STRS]);
    if (! is_escaped(tmp))
    {
      ACE_ERROR ((LM_ERROR, "Error: Failed to escape string\n"));
      return 1;
    }
  }
  ACE_DEBUG ((LM_DEBUG, "Test1 took %Lums\n",
              (ACE_OS::gettimeofday () - start).msec ()));

  // Test 2 - Escape the strings using a shared temporary string. This shouldn't
  // be any faster than Test 1 as long as the compiler has return value optimization.
  ACEXML_String tmp;
  start = ACE_OS::gettimeofday ();
  for (size_t i {}; i < iterations; ++i)
  {
    tmp = ACEXML_escape_string (test_strings[i % NUM_TEST_STRS]);
    if (! is_escaped(tmp))
    {
      ACE_ERROR ((LM_ERROR, "Error: Failed to escape string\n"));
      return 1;
    }
  }
  ACE_DEBUG ((LM_DEBUG, "Test2 took %Lums\n",
              (ACE_OS::gettimeofday () - start).msec ()));

  // Test 3 - Escape the strings using a shared temporary string. This time, we use
  // the alternate form of ACEXML_escape_string() so that our temporary buffer is reused.
  tmp.clear (true);
  start = ACE_OS::gettimeofday ();
  for (size_t i {}; i < iterations; ++i)
  {
    ACEXML_escape_string (test_strings[i % NUM_TEST_STRS], tmp);
    if (! is_escaped(tmp))
    {
      ACE_ERROR ((LM_ERROR, "Error: Failed to escape string\n"));
      return 1;
    }
  }
  ACE_DEBUG ((LM_DEBUG, "Test3 took %Lums\n",
              (ACE_OS::gettimeofday () - start).msec ()));

  // Test 4 - Same as Test 3, except that the tmp buffer shouldn't have to resize.
  start = ACE_OS::gettimeofday ();
  for (size_t i {}; i < iterations; ++i)
  {
    ACEXML_escape_string (test_strings[i % NUM_TEST_STRS], tmp);
    if (! is_escaped(tmp))
    {
      ACE_ERROR ((LM_ERROR, "Error: Failed to escape string\n"));
      return 1;
    }
  }
  ACE_DEBUG ((LM_DEBUG, "Test4 took %Lums\n",
              (ACE_OS::gettimeofday () - start).msec ()));
  return 0;
}

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACEXML_String const input (ACE_TEXT ("begin<&>middle'\"end"));
  ACEXML_String const expected (ACE_TEXT ("begin&lt;&amp;&gt;middle&apos;&quot;end"));
  ACEXML_String in_place (input);
  ACEXML_escape_string (in_place, in_place);
  if (in_place != expected || ACEXML_escape_string (input) != expected)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Incorrect XML escape sequence\n")), 1);
    }
  ACEXML_escape_string (ACEXML_String (), in_place);
  if (in_place.length () != 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Empty input should clear the output\n")), 1);
    }

  std::array<ACEXML_String, NUM_TEST_STRS> test_strings {
    ACE_TEXT("\"xxxxx\"xxxxxxxx xx\"xxxxxx xxxxxx\"xxxxxxxxxx xxxxxxxx\"xxxxxx\""),
    ACE_TEXT("'xxxxx\'xxxxxxxx' xxxxxxxx xx'xxxxxxxx'xxxxxx xxxxxxx'xxxxxxx'"),
    ACE_TEXT("&xxxx&xxxxxxxxx &xxxxxxxx xxxxx&xxxxxxxxxxx xxxx&xxxxxxxxxx&"),
    ACE_TEXT(">xx>xxxxxxxxxxx >xxxxxxxx xxxxx>xxxxxxxxxxx xxxxx>xxxxxxxxx>"),
    ACE_TEXT("<xxxxx<xxxxxxxx xxxxxxxx <xxxxxxxxxxxxxxx<x xxxxxxxxxxxxxx<"),
    ACE_TEXT("&xxxx\"xxxxxxx&xx xxx'xxxxx xx<xxxxxxx>xxxxxxx xx\"xxxxxxxxxxxx>"),
  };

  if (run_tests (test_strings, MAX_ITERATIONS) != 0)
  {
    return 1;
  }

  ACE_DEBUG ((LM_DEBUG, "Rerun tests with larger strings\n"));
  for (size_t i {}; i < NUM_TEST_STRS; ++i)
  {
    for (size_t j {}; j < 5; ++j)
    {
      test_strings[i] += test_strings[i];
    }
  }

  if (run_tests (test_strings, MAX_ITERATIONS / 10) != 0)
  {
    return 1;
  }

  return 0;
}
