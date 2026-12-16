#ifndef MESSENGERTASK_H
#define MESSENGERTASK_H

#include "tao/corba.h"
#include "ace/Task.h"

class MessengerTask : public ACE_Task_Base
{
public:
  MessengerTask ();
  int svc () override;

  void end();
private:
  CORBA::ORB_var orb_;
};

#endif
