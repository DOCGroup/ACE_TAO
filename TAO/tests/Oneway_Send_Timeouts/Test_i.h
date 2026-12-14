#ifndef _TEST_I_
#define _TEST_I_

#include "TestS.h"

class Test_i : public virtual POA_Test
{
public:
  Test_i (CORBA::ORB_ptr orb);
  ~Test_i () override;

  void sleep (CORBA::Long sec, CORBA::Long msec) override;

  void unsleep () override;

  void dummy_one_way (char const* msg) override;

  void dummy_two_way () override;

  void shutdown () override;

private:
  volatile bool sleep_;
  volatile bool unsleep_;
  volatile bool shutdown_;
  CORBA::ORB_var orb_;
};

#endif // _TEST_I_
