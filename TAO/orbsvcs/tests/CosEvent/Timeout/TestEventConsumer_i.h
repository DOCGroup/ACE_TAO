#ifndef TestEventConsumer_i_h_
#define TestEventConsumer_i_h_

#include "orbsvcs/CosEventCommS.h"

#include "ace/Task.h"
#include "ace/Condition_T.h"

class TestEventConsumer_i : public virtual POA_CosEventComm::PushConsumer
{
public:
  TestEventConsumer_i (CORBA::ORB_ptr orb, bool hang);
  TestEventConsumer_i (TestEventConsumer_i const &) = delete;
  TestEventConsumer_i (TestEventConsumer_i &&) = delete;
  TestEventConsumer_i &operator= (TestEventConsumer_i const &) = delete;
  TestEventConsumer_i &operator= (TestEventConsumer_i &&) = delete;

  // Override operations from PushConsumer interface.
  void push (CORBA::Any const &data) override;

  void disconnect_push_consumer () override;

  void activate ();

  struct ORB_task : ACE_Task_Base
  {
    ORB_task (CORBA::ORB_ptr orb) : orb_ (CORBA::ORB::_duplicate (orb))
    {}
    ORB_task (ORB_task const &) = delete;
    ORB_task (ORB_task &&) = delete;
    ORB_task &operator= (ORB_task const &) = delete;
    ORB_task &operator= (ORB_task &&) = delete;

    CORBA::ORB_var orb_;

    int svc () override;
  };

private:
  CORBA::ORB_var orb_;
  bool const hang_;
  unsigned count_ {};
  ORB_task orbtask_;

  TAO_SYNCH_MUTEX mtx_;
  ACE_Condition<TAO_SYNCH_MUTEX> cond_;
  bool shutdown_ {};
};

#endif
