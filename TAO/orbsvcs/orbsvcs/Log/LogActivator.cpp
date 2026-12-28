#include "orbsvcs/Log/LogActivator.h"
#include <cstdlib>

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
#include "orbsvcs/Log/LogMgr_i.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_LogActivator::TAO_LogActivator (TAO_LogMgr_i &logmgr_i)
  : logmgr_i_ (logmgr_i)
{
}

TAO_LogActivator::~TAO_LogActivator ()
= default;

PortableServer::Servant
TAO_LogActivator::incarnate (PortableServer::ObjectId const & oid,
                             PortableServer::POA_ptr)
{
  CORBA::String_var poa_id = PortableServer::ObjectId_to_string (oid);

  DsLogAdmin::LogId const id = std::strtoul (poa_id.in (), nullptr, 0);

  if (!logmgr_i_.exists(id))
  {
    throw CORBA::OBJECT_NOT_EXIST ();
  }

  return logmgr_i_.create_log_servant (id);
}

void
TAO_LogActivator::etherealize (PortableServer::ObjectId const &,
                               PortableServer::POA_ptr,
                               PortableServer::Servant servant,
                               CORBA::Boolean,
                               CORBA::Boolean remaining_activations)
{
  if (!remaining_activations)
   {
     delete servant;
   }
}

TAO_END_VERSIONED_NAMESPACE_DECL

#endif
