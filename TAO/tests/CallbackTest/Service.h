#ifndef CALLBACK_SERVICE_H
#define CALLBACK_SERVICE_H
#include /**/ "ace/pre.h"

#include "TestS.h"

/// Implement the Test::Service interface
class Service
  : public virtual POA_Test::Service
{
public:
  explicit Service (CORBA::ORB_ptr orb);

  Service (Service const &) = delete;
  Service (Service &&) = delete;
  Service &operator= (Service const &) = delete;
  Service &operator= (Service &&) = delete;

  /// Dump the results.
  /**
   * In case of failure this exposes any incomplete runs.
   */
  void dump_results ();

  /// @name Skeleton methods
  /// @{
  void run_test (Test::Callback_ptr callback) override;
  /// @}

private:
  /// Call the are_you_there callback multiple times.
  /**
   * @return Number of exceptions raised
   */
  int call_are_you_there (Test::Callback_ptr callback);

  /// Call the test_oneway method mutiple times.
  /**
   * @return Number of exceptions raised
   */
  int call_test_oneway (Test::Callback_ptr callback);

private:
  /// Count the number of tests executed
  int test_count_ {};

  /// Use an ORB reference to shutdown the application.
  CORBA::ORB_var orb_;
};

#include /**/ "ace/post.h"
#endif /* CALLBACK_SERVICE_H */
