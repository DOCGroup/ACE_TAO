#ifndef CLIENT_LEAKS_STARTUP_CALLBACK_H
#define CLIENT_LEAKS_STARTUP_CALLBACK_H
#include /**/ "ace/pre.h"

#include "TestS.h"

/// Implement the Test::Startup_Callback interface
class Startup_Callback
  : public virtual POA_Test::Startup_Callback
{
public:
  Startup_Callback () = default;
  Startup_Callback (Startup_Callback const &) = delete;
  Startup_Callback (Startup_Callback &&) = delete;
  Startup_Callback &operator= (Startup_Callback const &) = delete;
  Startup_Callback &operator= (Startup_Callback &&) = delete;

  /// Return 1 if the process has started, or 0 otherwise.
  /**
   * If the process has started then @c the_process returns the object
   * reference for the new process
   */
  bool process_has_started (Test::Process_out the_process);

  /// @name Skeleton methods
  /// @{
  void started (Test::Process_ptr the_process) override;
  /// @}

private:
  /// Synchronize changes to the internal data
  TAO_SYNCH_MUTEX mutex_;

  /// Store the process.
  Test::Process_var process_;
};

#include /**/ "ace/post.h"
#endif /* CLIENT_LEAKS_STARTUP_CALLBACK_H */
