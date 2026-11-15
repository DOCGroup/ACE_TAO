/**
 *  @file test_i.h
 *  @author Balachandran Natarajan <bala@cs.wustl.edu>
 */
//=============================================================================

#ifndef TAO_SINGLE_READ_TEST_I_H
#define TAO_SINGLE_READ_TEST_I_H

#include "testS.h"

/**
 * @class test_i
 *
 * @brief Simple implementation.
 */
class test_i : public POA_test
{
public:
  test_i (CORBA::ORB_ptr orb, ACE_TString const& file_name);
  test_i (test_i const&) = delete;
  test_i (test_i&&) = delete;
  test_i& operator= (test_i const&) = delete;
  test_i& operator= (test_i&&) = delete;

  /// @name Test interface methods
  /// @{
  void method (CORBA::ULong request_number,
               test::data const&) override;

  void shutdown () override;
  /// @}

private:
  /// The ORB.
  CORBA::ORB_var orb_;

  CORBA::Boolean client_done_;

  const ACE_TCHAR *client_done_file_;
};

#endif /* TAO_SINGLE_READ_TEST_I_H*/
