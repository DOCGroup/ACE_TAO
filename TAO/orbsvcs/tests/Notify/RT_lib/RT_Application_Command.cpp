#include "RT_Application_Command.h"

#include "../lib/LookupManager.h"
#include "RT_Priority_Mapping.h"

TAO_Notify_Tests_RT_Application_Command::TAO_Notify_Tests_RT_Application_Command () = default;

TAO_Notify_Tests_RT_Application_Command::~TAO_Notify_Tests_RT_Application_Command () = default;

void
TAO_Notify_Tests_RT_Application_Command::handle_init ()
{
  // Call the Base class.
  TAO_Notify_Tests_Application_Command::handle_init ();

  CORBA::ORB_var orb;

  LOOKUP_MANAGER->resolve (orb);

  // LookupManager keeps this mapping as a non-owning pointer until test shutdown.
  TAO_Notify_Tests_RT_Priority_Mapping* mapping = new TAO_Notify_Tests_RT_Priority_Mapping ();

  mapping->init (orb.in ());

  LOOKUP_MANAGER->_register (mapping);
}
