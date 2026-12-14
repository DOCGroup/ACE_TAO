#ifndef TAO_TEST_I_H
#define TAO_TEST_I_H

#include "testS.h"

class foo_i : public virtual POA_foo
{
  char * foo_op (const char * inarg) override;

  char * base_op (const char * inarg) override;
};

class passer_i : public virtual POA_passer
{
public:
  passer_i (CORBA::ORB_ptr orb, PortableServer::POA_ptr poa);

  void pass_ops (base_out outarg) override;

  void pass_state (base_out outarg) override;

  void pass_nil (base_out outarg) override;

  void shutdown () override;
private:
  CORBA::ORB_var orb_;
  PortableServer::POA_var poa_;
};

#endif /* TAO_TEST_I_H */
