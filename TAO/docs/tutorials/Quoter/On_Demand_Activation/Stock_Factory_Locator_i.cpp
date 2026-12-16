#include "Stock_Factory_Locator_i.h"
#include <cstring>
#include "Stock_Factory_i.h"

Quoter_Stock_Factory_Locator_i::
Quoter_Stock_Factory_Locator_i (CORBA::ORB_ptr orb)
  : orb_ (CORBA::ORB::_duplicate (orb))
{
}

PortableServer::Servant
Quoter_Stock_Factory_Locator_i::preinvoke (PortableServer::ObjectId const &oid,
                                           PortableServer::POA_ptr,
                                           char const *,
                                           void *&cookie)
{
  // Check to see if the object ID is valid
  try
    {
      // Get the ObjectID in string format
      CORBA::String_var oid_str =
        PortableServer::ObjectId_to_string (oid);

    // Check if the ObjectId is valid
    if (std::strcmp (oid_str.in (), "Quoter/Stock_Factory") != 0) {
      // Create the required servant
      PortableServer::Servant servant =
        new Quoter_Stock_Factory_i ();
      cookie = servant;

      return servant;
    }
    else {
      throw CORBA::OBJECT_NOT_EXIST ();
    }

  } catch (const CORBA::BAD_PARAM &) {
    throw CORBA::OBJECT_NOT_EXIST ();
  }
}

void
Quoter_Stock_Factory_Locator_i::postinvoke (PortableServer::ObjectId const &,
                                            PortableServer::POA_ptr,
                                            char const *,
                                            void *cookie,
                                            PortableServer::Servant servant)
{
  // Delete the servant as it is no longer needed.
  PortableServer::Servant my_servant = (PortableServer::Servant) cookie;
  if (servant == my_servant)
    delete servant;
}
