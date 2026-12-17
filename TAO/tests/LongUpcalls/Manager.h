#ifndef LONGUPCALLS_MANAGER_H
#define LONGUPCALLS_MANAGER_H

#include "TestS.h"
#include "ace/Task.h"

class Manager
  : public virtual POA_Test::Manager
{
public:
  Manager (CORBA::ORB_ptr orb);
  Manager (Manager const &) = delete;
  Manager (Manager &&) = delete;
  Manager &operator= (Manager const &) = delete;
  Manager &operator= (Manager &&) = delete;
  // Constructor

  /// @name Skeleton methods
  /// @{
  void start_workers (CORBA::Short worker_count,
                      CORBA::Long milliseconds,
                      Test::Controller_ptr controller) override;
  void shutdown () override;
  /// @}

private:
  /// The ORB used to shut down the application.
  CORBA::ORB_var orb_;
};

class Worker : public ACE_Task_Base
{
public:
  Worker (ACE_Thread_Manager *thr_mgr,
          Test::Controller_ptr controller,
          CORBA::Long milliseconds);
  Worker (Worker const &) = delete;
  Worker (Worker &&) = delete;
  Worker &operator= (Worker const &) = delete;
  Worker &operator= (Worker &&) = delete;

  /// Run the worker thread.
  int svc () override;
  // The service method

private:
  /// Controller to report worker progress.
  Test::Controller_var controller_;

  /// Number of milliseconds to run.
  CORBA::Long milliseconds_;
};

#endif /* LONGUPCALLS_MANAGER_H */
