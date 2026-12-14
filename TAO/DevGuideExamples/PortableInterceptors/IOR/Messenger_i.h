#ifndef MESSENGER_I_H_
#define MESSENGER_I_H_

#include "MessengerS.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

//Class Messenger_i
class  Messenger_i : public virtual POA_Messenger
{
 public:
  //Constructor
  Messenger_i ();

  //Destructor
  ~Messenger_i () override;


  void send_message (CORBA::OctetSeq const & user_name) override;
};


#endif /* MESSENGERI_H_  */
