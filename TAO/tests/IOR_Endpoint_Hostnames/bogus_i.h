
#ifndef bogus_h
#define bogus_h
#include /**/ "ace/pre.h"

#include "bogusS.h"

class bogus
  : public virtual POA_Test::bogus
{
public:
  bogus ();
  ~bogus () override;

  void noop () override;
};

#include /**/ "ace/post.h"
#endif //bogus_h
