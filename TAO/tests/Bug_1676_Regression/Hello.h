
#ifndef HELLO_H
#define HELLO_H
#include /**/ "ace/pre.h"

#include "TestS.h"

/// Implement the Test::Hello interface
class Hello : public virtual POA_Test::Hello
{
public:
  /// Constructor
  Hello (CORBA::ORB_ptr orb);
  Hello (Hello const &) = delete;
  Hello &operator= (Hello const &) = delete;
  Hello (Hello &&) = delete;
  Hello &operator= (Hello &&) = delete;

  /// @name Skeleton methods
  /// @{
  ::Test::StringList *get_stringList () override;

  void get_stringList2 (::CORBA::Boolean initialize,
                        ::Test::StringList_out osl) override;

  void mod_stringList (::Test::StringList &iosl) override;

  void shutdown () override;
  /// @}

private:
  /// Use an ORB reference to convert strings to objects and shutdown
  /// the application.
  CORBA::ORB_var orb_;
};

#include /**/ "ace/post.h"
#endif /* HELLO_H */
