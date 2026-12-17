/**
 *  @file Basic_Logging_Service.h
 *
 *  @brief Front End of the Telecom Log Service
 *  Basic_Logging_Service
 *
 *  @author D A Hanvey (d.hanvey@qub.ac.uk)
 */

#ifndef BASIC_LOGGING_SERVICE_H
#define BASIC_LOGGING_SERVICE_H

#include "ace/Task.h"
#include "orbsvcs/CosNamingC.h"
#include "orbsvcs/DsLogAdminC.h"
#include "orbsvcs/Log/BasicLogFactory_i.h"

/// Implements the Basic Telecom Log Service.
class Basic_Logging_Service
  : public ACE_Task_Base
{

public:
  Basic_Logging_Service ();
  // Constructor.

  ~Basic_Logging_Service () override;
  // Destructor.

  Basic_Logging_Service (Basic_Logging_Service const &) = delete;
  Basic_Logging_Service (Basic_Logging_Service &&) = delete;
  Basic_Logging_Service &operator= (Basic_Logging_Service const &) = delete;
  Basic_Logging_Service &operator= (Basic_Logging_Service &&) = delete;

  /// Initializes the Telecom Log Service.
  /// @return 0 on success, -1 on error.
  int init (int argc, ACE_TCHAR * argv[]) override;
  // Initializes the Telecom Log Service.
  // Returns 0 on success, -1 on error.

  /// Runs the Telecom Log Service.
  /// @return 0 on success, -1 on error.
  int run ();
  // Run the Telecom Log Service.
  // Returns 0 on success, -1 on error.

  /// Shuts down the Telecom Log Service.
  void shutdown ();
  // Shutdown the Telecom Log Service.
  // Returns 0 on success, -1 on error.

protected:
  /// Initializes the ORB.
  void init_ORB (int & argc, ACE_TCHAR * argv []);

  /// Parses the command-line arguments.
  int parse_args (int argc, ACE_TCHAR * argv []);
  // Parses the command line arguments.

  /// Resolves the naming service.
  void resolve_naming_service ();

  /// Runs worker threads.
  int svc () override;

  // = Data members
  TAO_BasicLogFactory_i basic_log_factory_;

  /// The ORB used by this service.
  CORBA::ORB_var orb_;
  // The ORB that we use.

  /// The root POA.
  PortableServer::POA_var poa_;
  // Reference to the root poa.

  /// A naming context.
  CosNaming::NamingContext_var naming_;

  ACE_CString service_name_;
  // The name we use to bind with the NameService

  ACE_TCHAR const * ior_file_name_;
  // The name of the file where we output the factory IOR.

  ACE_TCHAR const * pid_file_name_;
  // The name of the file where we output the process id.

  bool bind_to_naming_service_;
  // If true, bind to naming service

  int nthreads_;
  // Number of worker threads.
};
#endif /* BASIC_LOGGING_SERVICE_H */
