/**
 * @file Integer_Truncate_Test.cpp
 * @brief Test @c ACE_Utils::truncate_cast<> function template.
 * @author Ossama Othman <ossama_othman at symantec dot com>
 */

#include "test_config.h"

#include <ace/Truncate.h>
#include <limits>

#include <algorithm>
#include <functional>
#include <iterator>

using namespace ACE_Utils;

static_assert (truncate_cast<unsigned char> (-1) == static_cast<unsigned char> (-1));
static_assert (truncate_cast<signed char> ((std::numeric_limits<unsigned char>::max) ()) ==
               (std::numeric_limits<signed char>::max) ());
static_assert (truncate_cast<int> (-1) == -1);
static_assert (truncate_cast<int> (short {-1}) == -1);
static_assert (truncate_cast<unsigned int> (-1) == static_cast<unsigned int> (-1));
static_assert (truncate_cast<int> ((std::numeric_limits<unsigned int>::max) ()) ==
               (std::numeric_limits<int>::max) ());

bool
sizeof_from_lt_sizeof_to ()
{
  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("Running sizeof(FROM) < sizeof(TO) test\n")));

  bool success = true;

  // signed from_type, unsigned to_type
  {
    using from_type = signed char;
    using to_type = unsigned int;

    ACE_TEST_ASSERT (sizeof (from_type) < sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (truncate_cast<to_type> (f) != static_cast<to_type> (f))
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tsigned from_type / unsigned to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // unsigned from_type, signed to_type
  {
    using from_type = unsigned char;
    using to_type = int;

    ACE_TEST_ASSERT (sizeof (from_type) < sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (truncate_cast<to_type> (f) != static_cast<to_type> (f))
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tunsigned from_type / signed to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // signed from_type, signed to_type
  {
    using from_type = signed char;
    using to_type = int;

    ACE_TEST_ASSERT (sizeof (from_type) < sizeof (to_type));

    from_type const f1 = -1;  // Should not be truncated.
    from_type const f2 =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (truncate_cast<to_type> (f1) != f1
        || truncate_cast<to_type> (f2) != f2)
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tsigned from_type / signed to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // unsigned from_type, unsigned to_type
  {
    using from_type = unsigned char;
    using to_type = unsigned int;

    ACE_TEST_ASSERT (sizeof (from_type) < sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (truncate_cast<to_type> (f) != static_cast<to_type> (f))
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tunsigned from_type / unsigned to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("\t%s\n"),
              success
              ? ACE_TEXT ("PASSED")
              : ACE_TEXT ("FAILED")));

  return success;
}

bool
sizeof_from_eq_sizeof_to ()
{
  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("Running sizeof(FROM) == sizeof(TO) test\n")));

  bool success = true;

  // signed from_type, unsigned to_type
  {
    using from_type = int;
    using to_type = unsigned int;

    ACE_TEST_ASSERT (sizeof (from_type) == sizeof (to_type));

    from_type const f1 = -1;  // Should not be truncated.
    from_type const f2 =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (static_cast<from_type> (truncate_cast<to_type> (f1)) != f1
        || static_cast<from_type> (truncate_cast<to_type> (f2)) != f2)
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tsigned from_type / unsigned to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // unsigned from_type, signed to_type
  {
    using from_type = unsigned int;
    using to_type = int;

    ACE_TEST_ASSERT (sizeof (from_type) == sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should be truncated.

    if (truncate_cast<to_type> (f) != (std::numeric_limits<to_type>::max) ())
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tunsigned from_type / signed to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // signed from_type, signed to_type
  {
    using from_type = int;
    using to_type = int;

    ACE_TEST_ASSERT (sizeof (from_type) == sizeof (to_type));

    from_type const f1 = -1;  // Should not be truncated.
    from_type const f2 =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (truncate_cast<to_type> (f1) != f1
        || truncate_cast<to_type> (f2) != f2)
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tsigned from_type / signed to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // unsigned from_type, unsigned to_type
  {
    using from_type = unsigned int;
    using to_type = unsigned int;

    ACE_TEST_ASSERT (sizeof (from_type) == sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should not be truncated.

    if (truncate_cast<to_type> (f) != f)
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tunsigned from_type / unsigned to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("\t%s\n"),
              success
              ? ACE_TEXT ("PASSED")
              : ACE_TEXT ("FAILED")));

  return success;
}

bool
sizeof_from_gt_sizeof_to ()
{
  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("Running sizeof(FROM) > sizeof(TO) test\n")));

  bool success = true;

  // signed from_type, unsigned to_type
  {
    using from_type = int;
    using to_type = unsigned char;

    ACE_TEST_ASSERT (sizeof (from_type) > sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should be truncated.

    if (truncate_cast<to_type> (f) != (std::numeric_limits<to_type>::max) ())
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tsigned from_type / unsigned to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // unsigned from_type, signed to_type
  {
    using from_type = unsigned int;
    using to_type = signed char;

    ACE_TEST_ASSERT (sizeof (from_type) > sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should be truncated.

    if (truncate_cast<to_type> (f) != (std::numeric_limits<to_type>::max) ())
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tunsigned from_type / signed to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // signed from_type, signed to_type
  {
    using from_type = int;
    using to_type = signed char;

    ACE_TEST_ASSERT (sizeof (from_type) > sizeof (to_type));

    from_type const f1 = -1;  // Should not be truncated.
    from_type const f2 =
      (std::numeric_limits<from_type>::max) ();  // Should be truncated.

    if (truncate_cast<to_type> (f1) != f1
        || truncate_cast<to_type> (f2) != (std::numeric_limits<to_type>::max) ())
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tsigned from_type / signed to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  // unsigned from_type, unsigned to_type
  {
    using from_type = unsigned int;
    using to_type = unsigned char;

    ACE_TEST_ASSERT (sizeof (from_type) > sizeof (to_type));

    from_type const f =
      (std::numeric_limits<from_type>::max) ();  // Should be truncated.

    if (truncate_cast<to_type> (f) != (std::numeric_limits<to_type>::max) ())
      {
        success = false;

        ACE_ERROR ((LM_ERROR,
                    ACE_TEXT ("\tunsigned from_type / unsigned to_type ")
                    ACE_TEXT ("truncation test failed")));
      }
  }

  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("\t%s\n"),
              success
              ? ACE_TEXT ("PASSED")
              : ACE_TEXT ("FAILED")));

  return success;
}

/**
 * @struct Caller
 *
 * @brief Test method invocation functor.
 *
 * Test method invocation functor.
 */
template <typename T>
struct Caller
{
  using argument_type = T;
  using result_type = void;

  Caller () : success (true) {}

  /// Function call operator overload.
  void operator() (T f)
  {
    if (!f ())
    {
      success = false;
    }
  }

  /// Flag that indicates success of all tests.
  bool success;
};

int
run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Integer_Truncate_Test"));

  using test_func = bool (*)();

  static test_func const tests[] =
    {
      sizeof_from_lt_sizeof_to
      , sizeof_from_eq_sizeof_to
      , sizeof_from_gt_sizeof_to
    };

  static size_t const test_count = std::size (tests);

  // Have some fun with the STL.  :-)
  Caller<test_func> const c =
    std::for_each (tests,
                   tests + test_count,
                   Caller<test_func> ());

  ACE_END_TEST;

  return c.success ? 0 : -1;
}
