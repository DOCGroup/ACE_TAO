#include "tao/PortableServer/POAManagerFactory.h"
#include "tao/PortableServer/POAManager.h"

#include "ace/CORBA_macros.h"

#include <cstring>

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_POAManager_Factory::TAO_POAManager_Factory (TAO_Object_Adapter &object_adapter) :
  object_adapter_ (object_adapter)
{
}

TAO_POAManager_Factory::~TAO_POAManager_Factory ()
{
  this->remove_all_poamanagers ();
}

::PortableServer::POAManager_ptr
TAO_POAManager_Factory::create_POAManager (
  char const *id,
  const ::CORBA::PolicyList & policies)
{
  // Validate the policy.
  TAO_POA_Policy_Set tao_policies (TAO_POA_Policy_Set (this->object_adapter_.default_poa_policies ()));

  // Merge policies from the ORB level.
  this->object_adapter_.validator ().merge_policies (tao_policies.policies ());

  // Merge in any policies that the user may have specified.
  tao_policies.merge_policies (policies);

  // If any of the policy objects specified are not valid for the ORB
  // implementation, if conflicting policy objects are specified, or
  // if any of the specified policy objects require prior
  // administrative action that has not been performed, an
  // InvalidPolicy exception is raised containing the index in the
  // policies parameter value of the first offending policy object.
  tao_policies.validate_policies (this->object_adapter_.validator (),
                                  this->object_adapter_.orb_core ());

  if (id != nullptr)
    {
      PortableServer::POAManager_var const existing = this->find (id);
      if (!CORBA::is_nil (existing.in ()))
        {
          throw PortableServer::POAManagerFactory::ManagerAlreadyExists ();
        }
    }

  PortableServer::POAManager_var poamanager;
  ACE_NEW_THROW_EX (poamanager,
                    TAO_POA_Manager (this->object_adapter_, id, policies, this),
                    CORBA::NO_MEMORY (CORBA::SystemException::_tao_minor_code (0, ENOMEM),
                                      CORBA::COMPLETED_NO));
  if (this->register_poamanager (poamanager.in ()) == -1)
    {
      throw CORBA::NO_MEMORY (CORBA::SystemException::_tao_minor_code (0, ENOMEM), CORBA::COMPLETED_NO);
    }

  return poamanager._retn ();
}

::PortableServer::POAManagerFactory::POAManagerSeq *
TAO_POAManager_Factory::list ()
{
  ::PortableServer::POAManagerFactory::POAManagerSeq_var poamanagers;
  CORBA::ULong const number_of_poamanagers = static_cast <CORBA::ULong>
                                              (this->poamanager_set_.size ());
  ACE_NEW_THROW_EX (poamanagers,
                    PortableServer::POAManagerFactory::POAManagerSeq (
                      number_of_poamanagers),
                    CORBA::NO_MEMORY ());

  poamanagers->length (number_of_poamanagers);

  CORBA::ULong index {};
  for (PortableServer::POAManager_ptr manager : this->poamanager_set_)
    {
      poamanagers[index++] = PortableServer::POAManager::_duplicate (manager);
    }

  return poamanagers._retn ();
}

::PortableServer::POAManager_ptr
TAO_POAManager_Factory::find (char const *id)
{
  for (PortableServer::POAManager_ptr manager : this->poamanager_set_)
    {
      CORBA::String_var const manager_id = manager->get_id ();
      if (std::strcmp (id, manager_id.in ()) == 0)
        {
          return PortableServer::POAManager::_duplicate (manager);
        }
    }

  return PortableServer::POAManager::_nil ();
}

void
TAO_POAManager_Factory::remove_all_poamanagers ()
{
  for (PortableServer::POAManager_ptr manager : this->poamanager_set_)
    {
      CORBA::release (manager);
    }
  this->poamanager_set_.reset ();
}

int
TAO_POAManager_Factory::remove_poamanager (
  ::PortableServer::POAManager_ptr poamanager)
{
  int const retval = this->poamanager_set_.remove (poamanager);

  if (retval == 0)
    {
      CORBA::release (poamanager);
    }

  return retval;
}

int
TAO_POAManager_Factory::register_poamanager (
  ::PortableServer::POAManager_ptr poamanager)
{
  PortableServer::POAManager_var owner = PortableServer::POAManager::_duplicate (poamanager);
  int const result = this->poamanager_set_.insert (owner.in ());
  if (result == 0)
    {
      owner._retn ();
    }
  return result;
}

TAO_END_VERSIONED_NAMESPACE_DECL

#endif
