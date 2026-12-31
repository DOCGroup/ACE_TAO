#include "Signature.h"

Signature::Signature (ACE_CString const &name)
  :name_(name),
   ref_count_ (1),
   used_ (0)
{
}

void
Signature::used ()
{
  ++used_;
}

size_t
Signature::used_count () const
{
  return used_;
}

ACE_CString const &
Signature::name() const
{
  return name_;
}

Signature *
Signature::dup()
{
  ref_count_++;
  return this;
}

void
Signature::release()
{
  if (--ref_count_ == 0)
    delete this;
}

