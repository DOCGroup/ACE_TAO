#ifndef CPP_CONNECTOR_H
#define CPP_CONNECTOR_H

#include "ace/Service_Config.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Connector.h"
#include "ace/Svc_Handler.h"
#include "ace/Sig_Adapter.h"

/**
 * Communicates with a server using a state machine to track interaction
 * with the user and server.
 */
template <typename PEER_STREAM>
class Peer_Handler : public ACE_Svc_Handler<PEER_STREAM, ACE_SYNCH>
{
public:
  Peer_Handler (ACE_Reactor *r = 0);

  virtual int open (void * = 0);
  // Activate the handler when connection is established.

  virtual int close (u_long flags = 0);
  // Called on failed connection attempt.

  // = Demultiplexing hooks.
  virtual int handle_output (ACE_HANDLE);
  virtual int handle_input (ACE_HANDLE);
  virtual int handle_close (ACE_HANDLE,
                            ACE_Reactor_Mask mask);
  virtual int handle_signal (int signum,
                             siginfo_t * = 0,
                             ucontext_t * = 0);
  virtual int handle_timeout (ACE_Time_Value const &time,
                              void const *);
protected:
  /// @name State handlers
  /// @{
  int uninitialized ();
  int connected ();
  int stdio ();
  /// @}

  /// Tracks the current state handler.
  int (Peer_Handler<PEER_STREAM>::*action_) ();
  // Keeps track of which state we are in.
};

/// Illustrates the ACE_Connector interface.
template <typename SVC_HANDLER, typename PEER_CONNECTOR>
class IPC_Client : public ACE_Connector<SVC_HANDLER, PEER_CONNECTOR>
{
  // = TITLE
  //   This class illustrates how the <ACE_Connector> works.
public:
  IPC_Client ();
  // Constructor.

  ~IPC_Client ();
  // Destructor.

  // = Dynamic linking hooks.
  virtual int init (int argc, ACE_TCHAR *argv[]);
  // Initialize the IPC client.

  virtual int fini ();
  // Destroy the IPC client.

  virtual int svc ();

private:
  using inherited = ACE_Connector<SVC_HANDLER, PEER_CONNECTOR>;

  /// Options for the active connection factory.
  ACE_Synch_Options options_;
  // Options for the active connection factory.

  /// Tracks shutdown after receipt of SIGINT.
  ACE_Sig_Adapter done_handler_;
  // Keeps track of when we shut down due to receipt of the SIGINT
  // signal.
};

#include "CPP-connector.cpp"

#endif /* CPP_CONNECTOR_H */
