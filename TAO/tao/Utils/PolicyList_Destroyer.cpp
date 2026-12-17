#include "tao/Utils/PolicyList_Destroyer.h"

#if !defined (__ACE_INLINE__)
# include "tao/Utils/PolicyList_Destroyer.inl"
#endif /* __ACE_INLINE__ */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO::Utils::PolicyList_Destroyer::~PolicyList_Destroyer () noexcept
{
  for (CORBA::ULong i {};
       i != length (); ++i)
    {
      CORBA::Policy_ptr const policy = (*this)[i];
      if (!CORBA::is_nil (policy))
        {
          try
            {
              policy->destroy ();
              (*this)[i] = CORBA::Policy::_nil ();
            }
          catch (...)
            {
            }
        }
    }
}

TAO_END_VERSIONED_NAMESPACE_DECL
