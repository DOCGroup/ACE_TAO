#include "Activator_Info.h"

Activator_Info::Activator_Info () = default;

Activator_Info::Activator_Info (Activator_Info const &) = default;

Activator_Info::Activator_Info (ACE_CString const& aname,
                                CORBA::Long atoken,
                                ACE_CString const& aior,
                                ImplementationRepository::Activator_ptr act)
  : name (aname)
  , token (atoken)
  , ior (aior)
  , activator (ImplementationRepository::Activator::_duplicate (act))
{
}

void
Activator_Info::clear ()
{
  this->name = "";
  this->token = 0;
  this->ior = "";
  this->activator = ImplementationRepository::Activator::_nil ();
}

void
Activator_Info::reset_runtime ()
{
  this->ior = "";
  this->activator = ImplementationRepository::Activator::_nil ();
}
