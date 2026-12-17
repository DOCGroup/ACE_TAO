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

  // Initialize the ORB, POA etc.

  int init_register_name_service ();
  // Initialize the Name service, tegister the combined IOR with it

  int activate_servant ();

  int make_iors_register ();

  /// Runs the ORB event loop.
  int run ();
  // Run the  ORB event loop..
 private:
  CORBA::ORB_var orb_;

  /// The new POA.
  PortableServer::POA_var new_poa_var_;
  // The new poa that is created..

  /// Non-owning alias; servant_locator_var_ holds the servant reference.
  Servant_Locator *servant_locator_ {};
  // Our servant locator

  /// The servant locator reference.
  PortableServer::ServantLocator_var servant_locator_var_;

  CORBA::Object_var new_manager_ior_;
};
#endif /*_MANAGER_H_ */
