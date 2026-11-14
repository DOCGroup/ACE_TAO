/**
 *  @file test_wrapper.h
 *  @brief Header file for the DynAny basic test manager
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */
//=============================================================================

#if !defined (TEST_WRAPPER_H)
#define TEST_WRAPPER_H

template <class T>
class Test_Wrapper
{
public:
  typedef T TEST_OBJECT;

  Test_Wrapper (T *);
  ~Test_Wrapper ();
  Test_Wrapper (Test_Wrapper const&) = delete;
  Test_Wrapper (Test_Wrapper&&) = delete;
  Test_Wrapper& operator= (Test_Wrapper const&) = delete;
  Test_Wrapper& operator= (Test_Wrapper&&) = delete;

  /**
   * @brief Run the test.
   *
   * @return The number of errors detected.
   */
  int run_test ();

private:
  // This does all the work.
  TEST_OBJECT* test_object_;
};

#include "test_wrapper.cpp"

#endif /* TEST_WRAPPER_H */
