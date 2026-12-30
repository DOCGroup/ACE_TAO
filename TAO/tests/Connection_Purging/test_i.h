#ifndef TEST_I_H
#define TEST_I_H
#include /**/ "ace/pre.h"

#include "testS.h"

class test_i
  : public virtual POA_test
{
public:
  test_i & operator= (test_i const &) = delete;
  test_i & operator= (test_i &&) = delete;
  // = The skeleton methods
  void send_stuff (char const * string) override;

private:
};

#include /**/ "ace/post.h"
#endif /* TEST_I_H */
