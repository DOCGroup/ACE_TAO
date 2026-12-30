#include "Target.h"

Target::Target (CORBA::ORB_ptr orb, char const *name)
  : orb_ (CORBA::ORB::_duplicate (orb))
  , name_ (name)
{
}

char *
Target::name ()
{
  return CORBA::string_dup (this->name_.c_str ());
}

void
Target::shutdown ()
{
  this->orb_->shutdown (false);
}
