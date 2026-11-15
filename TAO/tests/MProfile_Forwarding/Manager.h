#ifndef _MANAGER_H_
#define _MANAGER_H_

#include "Servant_Locator.h"

class Manager
{
  public:
  Manager ();
    Manager (Manager const &) = delete;
    Manager (Manager &&) = delete;
    Manager &operator= (Manager const &) = delete;
    Manager &operator= (Manager &&) = delete;

  // Ctor

  /// Initializes the ORB and POA.
  int init (int argc, ACE_TCHAR *argv[]);

  /// Activates the servant.
  int activate_servant ();

  int make_iors_register ();

  /// Runs the ORB event loop.
  int run ();

private:
  /// The ORB.
  CORBA::ORB_var orb_;

  /// The new POA.
  PortableServer::POA_var new_poa_var_;

  /// Non-owning alias; servant_locator_var_ holds the servant reference.
  Servant_Locator *servant_locator_ {};

  /// The servant locator reference.
  PortableServer::ServantLocator_var servant_locator_var_;

  CORBA::Object_var new_manager_ior_;
};
#endif /*_MANAGER_H_ */
