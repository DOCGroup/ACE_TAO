/**
 *  @file Time_Value_Test.cpp
 *
 *    @brief This is a simple test of ACE_Time_Value.  No command line arguments
 *    are needed to run the test.
 *
 *  @author Prashant Jain <pjain@cs.wustl.edu> and David Levine <levine@cs.wustl.edu>
 */

// Note, for this test the config.h file *must* come first!
#include "ace/config-all.h"

#include "test_config.h"
#include "ace/ACE.h"
#include "ace/Time_Value.h"
#include "ace/Date_Time.h"
#include <cmath>
#include <limits>
#include <sstream>
#include <type_traits>

int timeval_test_func (ACE_Time_Value const *timeout)
{
  int ret = 0;
  timeval timeval_test;

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Start test ACE_Time_Value to timeval conversion\n")));

  if (timeout)
    {
      timeval_test = *timeout;
    }

  if (timeval_test.tv_sec != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("timeval.tv_sec should be zero not %:\n"),
                  timeval_test.tv_sec));
      ++ret;
    }
  if (timeval_test.tv_usec != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("timeval.tv_usec should be zero not %q\n"),
                  static_cast<ACE_INT64> (timeval_test.tv_usec)));
      ++ret;
    }

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Finished test ACE_Time_Value to timeval conversion\n")));

  return ret;
}

// Test whether ACE_Time_Value is stored correctly for the specified year month
int test_year_month (ACE_Time_Value const &time, long year, long month)
{
  int ret = 0;

  ACE_Date_Time const dt (time);
  if (dt.year () != year)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("time year should be %Ld not %Ld\n"),
                  year,
                  dt.year ()));
      ++ret;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("time year is correct, it is %Ld\n"),
                  dt.year ()));
    }
  if (dt.month () != month)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("time month should be %Ld not %Ld\n"),
                  month,
                  dt.month ()));
      ++ret;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("time month is correct, it is %Ld\n"),
                  dt.month ()));
    }

  return ret;
}

int
run_main (int, ACE_TCHAR *[])
{
  int ret = 0;

  ACE_START_TEST (ACE_TEXT ("Time_Value_Test"));

  ACE_Time_Value tv1;
  ACE_Time_Value tv2 (2);
  ACE_Time_Value const tv3 (100U);
  ACE_Time_Value const tv4 (1, 1000000);
  ACE_Time_Value const tv5 (2UL);
  ACE_Time_Value const tv6 (1, -1000000);
  ACE_Time_Value const tv7 (static_cast<long> (2.0));

  // Beware!  2.5 gets truncated to 2!
  // NOTE:  this is intended to show what happens with
  // ACE_Time_Value (2.5).  Some compilers, such as g++ 2.7.2.3,
  // actually warn about it without the case.
  ACE_Time_Value const tv8 (static_cast <long> (2.5));

  ACE_Time_Value first;
  ACE_Time_Value const last(ACE_Time_Value::max_time);
  first = last;
  ACE_TEST_ASSERT (first == last);

  // Test assignment operator, tv9 and tv6 must be the same after this
  ACE_Time_Value tv9;
  tv9 = tv6;

  ACE_TEST_ASSERT (tv1 == ACE_Time_Value (0));
  ACE_TEST_ASSERT (tv2 < tv3);
  ACE_TEST_ASSERT (tv2 <= tv2);
  ACE_TEST_ASSERT (tv2 >= tv4);
  ACE_TEST_ASSERT (tv5 >= tv6);
  ACE_TEST_ASSERT (tv2 == ACE_Time_Value (1, 1000000));
  ACE_TEST_ASSERT (tv5 == tv4);
  ACE_TEST_ASSERT (tv2 == tv4);
  ACE_TEST_ASSERT (tv1 != tv2);
  ACE_TEST_ASSERT (tv6 == tv1);
  ACE_TEST_ASSERT (tv5 == tv7);
  ACE_TEST_ASSERT (tv7 == tv8); // That's right!  See above . . .
  ACE_TEST_ASSERT (tv9 == tv6);

  ACE_Time_Value const tv10 (1);

  ACE_TEST_ASSERT (tv10.sec() == 1);

  // test multiplication by double
  // test simple multiplication
  tv1.set (1, 1);
  tv2.set (2, 2);
  tv1 *= 2.0;
  ACE_TEST_ASSERT (tv1 == tv2);
  tv1.set (1, 1);
  tv2.set (static_cast<time_t> (-2), static_cast<suseconds_t> (-2));
  tv1 *= -2.0;
  ACE_TEST_ASSERT (tv1 == tv2);

  for (suseconds_t const sign : {-1, 1})
    {
      tv1.set (0, sign);
      tv1 *= 0.5;
      ACE_TEST_ASSERT (tv1 == ACE_Time_Value (0, sign));
      tv1 *= 0.25;
      ACE_TEST_ASSERT (tv1 == ACE_Time_Value::zero);
    }

  // test usec shift
  tv1.set (1, 999999);
  tv2.set (19, 999990);
  tv1 *= 10.0;
  ACE_TEST_ASSERT ( tv1 == tv2);
  tv1.set (1, 999999);
  tv2.set (static_cast<time_t> (-19), -999990);
  tv1 *= -10.0;
  ACE_TEST_ASSERT (tv1 == tv2);

  tv1.set ((std::numeric_limits<time_t>::max) (), 1);
  tv2 = tv1;
  tv1 *= 1.0;
  ACE_TEST_ASSERT (tv1 == tv2);

  // The first value above the time_t range is an exact power of two.
  double const past_max = std::ldexp (1.0, std::numeric_limits<time_t>::digits);
  tv1.set (1, 0);
  tv1 *= past_max;
  ACE_TEST_ASSERT (tv1 == ACE_Time_Value::max_time);
  tv1.set (0, 500000);
  tv1 *= 2.0 * past_max;
  ACE_TEST_ASSERT (tv1 == ACE_Time_Value::max_time);

  // Test correct msec() convert; also checks for compile error reported in
  // Bugzilla 3336.
  ACE_Time_Value msec_test (42, 555000);
  ACE_UINT64 ms = 0;
  msec_test.msec (ms);
  if (ms != 42555)
    {
       ACE_ERROR ((LM_ERROR,
                     ACE_TEXT ("msec test failed: %Q should be 42555\n"),
                     ms));
       ++ret;
    }

  ms = 0;
  ms = msec_test.get_msec ();
  if (ms != 42555)
    {
       ACE_ERROR ((LM_ERROR,
                     ACE_TEXT ("get_msec test failed: %Q should be 42555\n"),
                     ms));
       ++ret;
    }
  ACE_Time_Value const msec_test2 (42, 555000);
  ms = 0;
  msec_test2.msec (ms);
  if (ms != 42555)
    {
       ACE_ERROR ((LM_ERROR,
                     ACE_TEXT ("msec const test failed: %Q should be 42555\n"),
                     ms));
       ++ret;
    }

  // Test setting double values
  ACE_Time_Value const d1(10, 500000);
  ACE_Time_Value d2;
  d2.set(10.5);

  ACE_Time_Value const d3(-10, -500000);
  ACE_Time_Value d4;
  d4.set(-10.5);

  ACE_TEST_ASSERT (d1 == d2);
  ACE_TEST_ASSERT (d3 == d4);
  ACE_TEST_ASSERT (d1 + d3 == ACE_Time_Value::zero);
  ACE_TEST_ASSERT (d3 + d1 == ACE_Time_Value::zero);
  ACE_TEST_ASSERT (d2 + d4 == ACE_Time_Value::zero);
  ACE_TEST_ASSERT (d4 + d2 == ACE_Time_Value::zero);
  ACE_TEST_ASSERT (ACE_Time_Value::zero - d1 == d3);
  ACE_TEST_ASSERT (ACE_Time_Value::zero - d3 == d1);
  ACE_TEST_ASSERT (ACE_Time_Value::zero - d2 == d4);
  ACE_TEST_ASSERT (ACE_Time_Value::zero - d4 == d2);

  ACE_Time_Value d5;
  d5.set(DBL_MAX);
  ACE_TEST_ASSERT (d5 == ACE_Time_Value::max_time);
  ACE_TEST_ASSERT (ACE_Time_Value::max_time.sec () != 0);
  ACE_TEST_ASSERT (ACE_Time_Value::max_time.usec () != -1);

  constexpr suseconds_t min_usec = (std::numeric_limits<suseconds_t>::min) ();
  if constexpr (std::is_signed_v<time_t> &&
                std::numeric_limits<time_t>::digits >= std::numeric_limits<suseconds_t>::digits)
    {
      ACE_Time_Value const normalized (0, min_usec);
      ACE_TEST_ASSERT (normalized.sec () == static_cast<time_t> (min_usec / ACE_ONE_SECOND_IN_USECS));
      ACE_TEST_ASSERT (normalized.usec () == min_usec % ACE_ONE_SECOND_IN_USECS);
    }

  // Test performance of normalize()
  ACE_Time_Value v1((std::numeric_limits<time_t>::max) (),
                    (std::numeric_limits<suseconds_t>::max) ());
  ACE_Time_Value v2((std::numeric_limits<time_t>::min) (),
                   (std::numeric_limits<suseconds_t>::min) ());
  ACE_Time_Value v3((std::numeric_limits<time_t>::max) (),
                    (std::numeric_limits<suseconds_t>::min) ());
  ACE_Time_Value v4((std::numeric_limits<time_t>::min) (),
                    (std::numeric_limits<suseconds_t>::max) ());

  v1.set((std::numeric_limits<time_t>::max) (),
         (std::numeric_limits<suseconds_t>::max) ());
  v2.set((std::numeric_limits<time_t>::min) (),
         (std::numeric_limits<suseconds_t>::min) ());
  v3.set((std::numeric_limits<time_t>::max) (),
         (std::numeric_limits<suseconds_t>::min) ());
  v4.set((std::numeric_limits<time_t>::min) (),
         (std::numeric_limits<suseconds_t>::max) ());

  v1.set(DBL_MAX);

  // Test setting from ACE_UINT64
  ms = 42555;
  ACE_Time_Value msec_test3;
  msec_test3.set_msec (ms);
  if (msec_test3.sec () != 42)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("set_msec test failed: %: secs should be 42\n"),
                  msec_test3.sec ()));
      ++ret;
    }
  if (msec_test3.usec () != 555000)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("set_msec test failed: %q usecs should be 555000\n"),
                  static_cast<ACE_INT64> (msec_test3.usec ())));
      ++ret;
    }

  std::ostringstream ost;
  ost << ACE_Time_Value(1);
  ACE_TEST_ASSERT( ost.str() == "1" );
  ost.str("");
  ost << ACE_Time_Value(1,1);
  ACE_TEST_ASSERT( ost.str() == "1.000001" );
  ost.str("");
  ost << ACE_Time_Value(static_cast<time_t>(-1),-1);
  ACE_TEST_ASSERT( ost.str() == "-1.000001" );
  ost.str("");
  ost << ACE_Time_Value(0,1);
  ACE_TEST_ASSERT( ost.str() == "0.000001" );
  ost.str("");
  ost << ACE_Time_Value(0,-1);
  ACE_TEST_ASSERT( ost.str() == "-0.000001" );
  ost.str("");
  ost << ACE_Time_Value();
  ACE_TEST_ASSERT( ost.str() == "0" );

  if (sizeof(time_t) < 8)
    {
      if (std::is_signed_v<time_t>)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("time_t is 32bit signed, this platform will have problems after 2038\n")));
          ++ret;
        }
      else
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("time_t is 32bit unsigned, this platform will have problems after 2106\n")));
        }
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("time_t is at least 64bit, this platform will not have problems after 2038\n")));
    }

  ret += timeval_test_func (&ACE_Time_Value::zero);

  // Test whether some times in the past and the future are correctly converted to year/month, no need to check
  // day/time as that could be challenging due to timezones.
  ACE_Time_Value const dt20250726 (static_cast<time_t> (1753519444));
  ret += test_year_month (dt20250726, 2025, 7);
  ACE_Time_Value const dt20370726 (static_cast<time_t> (2132203444));
  ret += test_year_month (dt20370726, 2037, 7);
  ACE_Time_Value const dt20570726 (static_cast<time_t> (2763355444));
  ret += test_year_month (dt20570726, 2057, 7);
  ACE_END_TEST;

  return ret;
}
