#ifndef MESSENGERI_H_
#define MESSENGERI_H_

#include "MessengerS.h"
#include "tao/LocalObject.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

//Class Messenger_i
class  Messenger_i : public virtual Messenger,
         public virtual ::CORBA::LocalObject
{
public:
  //Constructor
  Messenger_i ();

  //Destructor
  ~Messenger_i () override;

CORBA::Boolean send_message (
    const char * user_name,
    const char * subject,
    char *& message
  ) override;
};

#endif /* MESSENGERI_H_  */
