#ifndef MESSENGERHANDLER_H
#define MESSENGERHANDLER_H

#include "MessengerS.h"

class  MessengerHandler : public virtual POA_AMI_MessengerHandler
{
public:
  //Constructor
  MessengerHandler (CORBA::ORB_ptr orb);

  //Destructor
  ~MessengerHandler () override;

void send_message (
    CORBA::Boolean ami_return_val,
    char const * message,
    CORBA::Long time
  ) override;

void send_message_excep (
    Messaging::ExceptionHolder * excep_holder
  ) override;


  int message_was_sent()
  {
    return time_ > 0;
  }

private:
  CORBA::Long time_;
  CORBA::ORB_var orb_;
};

#endif
