/* -*- C++ -*-  */

#ifndef MESSENGERI_H_
#define MESSENGERI_H_

#include "MessengerS.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

// Class Messenger_i
class Messenger_i : public virtual POA_Messenger
{
public:
  // Constructor
  Messenger_i (CORBA::ORB_var orb);

  // Destructor
  virtual ~Messenger_i ();

  virtual CORBA::Boolean send_message ( char const * user_name,
                                        char const * subject,
                                        char *& message);

  virtual CORBA::Boolean call_message (char const * user_name);

  virtual void shutdown ();

private:
  CORBA::ORB_var orb_;
};

#endif /* MESSENGERI_H_  */
