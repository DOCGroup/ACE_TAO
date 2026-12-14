//=============================================================================
/**
 *  @file     Servant_Locator.h
 *
 *   Defines a ServantLocator class, used with a POA having a
 *   NON_RETAIN policy
 *
 *  @author  Irfan Pyarali
 */
//=============================================================================


#include "tao/PortableServer/PortableServer.h"
#include "tao/PortableServer/ServantLocatorC.h"
#include "tao/LocalObject.h"

#include "tao/ORB.h"

/// This class is used by a POA with USE_SERVANT_MANAGER and NON_RETAIN policy.
class ServantLocator :
  public virtual PortableServer::ServantLocator,
  public virtual ::CORBA::LocalObject

{
  // = TITLE
  //   This class is used by a POA with USE_SERVANT_MANAGER and
  //   NON_RETAIN policy.
public:
  /// constructor
  ServantLocator (CORBA::ORB_ptr orb);

  /// This method is invoked by a POA whenever it receives a request
  /// for test object that is not currently active.
  PortableServer::Servant preinvoke (const PortableServer::ObjectId &oid,
                                             PortableServer::POA_ptr adapter,
                                             const char *operation,
                                             PortableServer::ServantLocator::Cookie &the_cookie) override;

  /// This method is invoked whenever a test servant completes a
  /// request.
  void postinvoke (const PortableServer::ObjectId &oid,
                           PortableServer::POA_ptr adapter,
                           const char *operation,
                           PortableServer::ServantLocator::Cookie the_cookie,
                           PortableServer::Servant the_servant) override;

private:
  CORBA::ORB_var orb_;
};
