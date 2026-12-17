#ifndef LONGUPCALLS_CONTROLLER_H
#define LONGUPCALLS_CONTROLLER_H

#include "TestS.h"

class Controller
  : public virtual POA_Test::Controller
{
public:
  Controller ();
  Controller (Controller const &) = delete;
  Controller (Controller &&) = delete;
  Controller & operator= (Controller const &) = delete;
  Controller & operator= (Controller &&) = delete;
  // Constructor

  /// Print the results and any errors.
  void dump_results ();
  // Print out the results and any errors

  /// @name Skeleton methods
  /// @{
  void worker_started () override;
  void worker_finished () override;
  /// @}

private:
  TAO_SYNCH_MUTEX mutex_;
  CORBA::ULong start_count_ {};
  CORBA::ULong finish_count_ {};
};

#endif /* LONGUPCALLS_CONTROLLER_H */
