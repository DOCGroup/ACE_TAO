#include "Hello.h"
#include "ace/OS_NS_unistd.h"

Hello::Hello (CORBA::ORB_ptr orb)
  : orb_ (CORBA::ORB::_duplicate (orb))
{
}

void
Hello::raise_failure ()
{
  throw Test::Failure ("deferred user exception");
}

void
Hello::delay (CORBA::ULong msec)
{
  ACE_Time_Value tv;
  tv.msec (static_cast<long> (msec));
  ACE_OS::sleep (tv);
}

void
Hello::shutdown ()
{
  this->orb_->shutdown (false);
}
