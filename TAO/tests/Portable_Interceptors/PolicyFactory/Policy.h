//=============================================================================
/**
 * @file Policy.h
 *
 * Implementation header for the test Policy.
 *
 * @author Ossama Othman <ossama@dre.vanderbilt.edu>
 */
//=============================================================================

#ifndef POLICY_H
#define POLICY_H

#include "testC.h"
#include "tao/LocalObject.h"

/**
 * @class Policy
 *
 * @brief Implementation of the Test::Policy interface.
 *
 * This policy merely returns the value that was passed to it when it
 * was constructed.
 */
class Policy
  : public virtual Test::Policy,
    public virtual ::CORBA::LocalObject
{
public:
  /// Constructor.
  Policy (CORBA::ULong val);

  /// Test method defined in test IDL.
  CORBA::ULong value () override;

  CORBA::PolicyType policy_type () override;

  CORBA::Policy_ptr copy () override;

  void destroy () override;

protected:
  /// Destructor.
  /**
   * Protected destructor to enforce proper memory management through
   * the reference counting mechanism.
   */
  ~Policy () override;

private:
  /// Pseudo-reference to the ORB.
  CORBA::ULong const value_;
};

#endif  /* POLICY_H */
