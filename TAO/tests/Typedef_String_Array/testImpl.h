#include "testS.h"

class TestImpl : public POA_SimpleStrings
{
public:
  TestImpl(CORBA::ORB_ptr orb);

  void get_strings (ArrayOfString_out strings) override;

private:
  CORBA::ORB_var orb_;
};
