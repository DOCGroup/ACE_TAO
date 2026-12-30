#ifndef TARGET_H
#define TARGET_H
#include /**/ "ace/pre.h"

#include "TestS.h"
#include <string>

/// Implement the Test::Target interface
class Target
  : public virtual POA_Test::Target
{
public:
  Target (CORBA::ORB_ptr orb, char const *name);

  // = The skeleton methods
  char * name () override;

  void shutdown () override;

private:
  /// Use an ORB reference to shutdown the application.
  CORBA::ORB_var orb_;

  /// Name returned by name().
  std::string const name_;
};

#include /**/ "ace/post.h"
#endif /* TARGET_H */
