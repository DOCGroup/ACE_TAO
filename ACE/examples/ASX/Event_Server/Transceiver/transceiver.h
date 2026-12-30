#ifndef ACE_TRANSCEIVER_H
#define ACE_TRANSCEIVER_H

#include "ace/SOCK_Stream.h"
#include "ace/Svc_Handler.h"

/**
 * @class Event_Transceiver
 * @brief Sends and receives messages through the event server.
 *
 * This class acts as both a consumer and supplier of events.
 */
class Event_Transceiver : public ACE_Svc_Handler<ACE_SOCK_STREAM, ACE_NULL_SYNCH>
{
public:
  /// Perform the actual initialization.
  Event_Transceiver (int argc, ACE_TCHAR *argv[]);

  // No-op constructor (required by the <ACE_Connector>).
  Event_Transceiver () = default;
  Event_Transceiver (Event_Transceiver const &) = delete;
  Event_Transceiver (Event_Transceiver &&) = delete;
  Event_Transceiver &operator= (Event_Transceiver const &) = delete;
  Event_Transceiver &operator= (Event_Transceiver &&) = delete;

  // = Svc_Handler hook called by the <ACE_Connector>.
  // Initialize the transceiver when we are connected.
  int open (void *) override;

  // = Demultplexing hooks from the <ACE_Reactor>.
  // Receive data from STDIN or socket.
  int handle_input (ACE_HANDLE) override;

  /// Close down via SIGINT.
  int handle_signal (int signum, siginfo_t *, ucontext_t *) override;

  /// Close down the event loop.
  int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override;

private:
  // Reads data from socket and writes to ACE_STDOUT.
  int receiver ();

  /// Write data from ACE_STDIN to the socket.
  int transmitter ();

  /// Parse the command-line arguments.
  int parse_args (int argc, ACE_TCHAR *argv[]);

  // Port number of event server.
  u_short port_number_;

  // Name of event server.
  ACE_TCHAR const *host_name_;

  // Are we playing the Consumer or Supplier role?
  ACE_TCHAR const *role_;
};

#endif /* ACE_TRANSCEIVER_H */
