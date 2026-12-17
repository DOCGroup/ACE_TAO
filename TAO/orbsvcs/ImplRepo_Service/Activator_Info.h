#ifndef ACTIVATOR_INFO_H
#define ACTIVATOR_INFO_H

#include "ace/Bound_Ptr.h"
#include "ace/SString.h"

#include "ImR_ActivatorC.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

/**
* @brief Information about IMR registered Activators.
*/
struct Activator_Info
{
  Activator_Info ();
  Activator_Info (const Activator_Info& other);

  Activator_Info (ACE_CString const& aname,
    CORBA::Long atoken,
    ACE_CString const& aior,
    ImplementationRepository::Activator_ptr act =
    ImplementationRepository::Activator::_nil ());

  void clear ();

  /// Reset the connection portion
  void reset_runtime();

  ACE_CString name;
  CORBA::Long token {};
  ACE_CString ior;
  ImplementationRepository::Activator_var activator;
};

using Activator_Info_Ptr = ACE_Strong_Bound_Ptr<Activator_Info, ACE_Null_Mutex>;

#endif /* ACTIVATOR_INFO_H */
