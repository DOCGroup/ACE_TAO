// Main driver program for the event server example.

#include "ace/OS_main.h"
#include "ace/Service_Config.h"
#include "ace/OS_NS_unistd.h"
#include "Options.h"
#include "Consumer_Router.h"
#include "Event_Analyzer.h"
#include "Supplier_Router.h"
#include "ace/Sig_Adapter.h"
#include "ace/Stream.h"

// Typedef these components to handle multi-threading correctly.
using MT_Stream = ACE_Stream<ACE_SYNCH>;
using MT_Module = ACE_Module<ACE_SYNCH>;

static void end_reactor_event_loop (int, siginfo_t *, ucontext_t *)
{
  ACE_Reactor::end_event_loop ();
}

/**
 * @class Event_Server
 * @brief Runs the Event Server and handles clean shutdown.
 *
 * In addition to packaging the Event Server components, this class handles
 * SIGINT and terminates the application. The process can also be stopped by
 * typing any character on standard input. Inheriting from ACE_Sig_Adapter
 * lets it stop the ACE_Reactor cleanly when SIGINT is received.
 */
class Event_Server : public ACE_Sig_Adapter
{
public:
  Event_Server ();
  Event_Server (Event_Server const &) = delete;
  Event_Server (Event_Server &&) = delete;
  Event_Server &operator= (Event_Server const &) = delete;
  Event_Server &operator= (Event_Server &&) = delete;
  // Constructor.

  /// Run the event loop for the Event Server.
  int svc ();
  // Run the event-loop for the event server.

private:
  /// Handle input when the user types something on stdin to stop the program.
  int handle_input (ACE_HANDLE handle) override;
  // Hook method called back when a user types something into the
  // STDIN in order to shut down the program.

  /// Set up the modules in the stream.
  int configure_stream ();

  /// Set the high and low queue watermarks.
  int set_watermarks ();

  /// Run the Event Server event loop.
  int run_event_loop ();

  /// Stream containing the Event Server modules.
  MT_Stream event_server_;
};

Event_Server::Event_Server ()
  : ACE_Sig_Adapter (end_reactor_event_loop)
  // Shutdown the <ACE_Reactor>'s event loop when a SIGINT is
  // received.
{
  // Register to trap STDIN from the user.
  if (ACE_Event_Handler::register_stdin_handler (this,
                                                 ACE_Reactor::instance (),
                                                 ACE_Thread_Manager::instance ()) == -1)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("register_stdin_handler")));
    }
  // Register to trap the SIGINT signal.
  else if (ACE_Reactor::instance ()->register_handler
           (SIGINT, this) == -1)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("register_handler")));
    }
}

int
Event_Server::handle_input (ACE_HANDLE)
{
  // This code here will make sure we actually wait for the user to
  // type something. On platforms like Win32, <handle_input> is called
  // prematurely (even when there is no data).
  char temp_buffer [BUFSIZ];

  ssize_t n = ACE_OS::read (ACE_STDIN,
                            temp_buffer,
                            sizeof (temp_buffer));
  // This ought to be > 0, otherwise something very strange has
  // happened!!
  ACE_ASSERT (n > 0);
  ACE_UNUSED_ARG (n); // To avoid compile warning with ACE_NDEBUG.

  Options::instance ()->stop_timer ();

  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("(%t) closing down the test\n")));
  Options::instance ()->print_results ();

  ACE_Reactor::instance ()->end_reactor_event_loop ();
  return -1;
}

int
Event_Server::configure_stream ()
{
  Peer_Router_Context *src {};
  // Create the <Supplier_Router>'s routing context.  This contains a
  // context shared by both the write-side and read-side of the
  // <Supplier_Router> Module; the router tasks manage its lifetime through
  // the context's explicit reference count.
  ACE_NEW_RETURN (src,
                  Peer_Router_Context (Options::instance ()->supplier_port ()),
                  -1);

  MT_Module *srm {};
  // ACE_Module owns both tasks with its default M_DELETE policy.
  ACE_NEW_RETURN (srm,
                  MT_Module
                  (ACE_TEXT ("Supplier_Router"),
                   new Supplier_Router (src),
                   new Supplier_Router (src)),
                  -1);

  MT_Module *eam {};
  // Create the <Event_Analyzer> module.
  ACE_NEW_RETURN (eam,
                  MT_Module
                  (ACE_TEXT ("Event_Analyzer"),
                   new Event_Analyzer,
                   new Event_Analyzer),
                  -1);

  Peer_Router_Context *crc {};
  // Create the <Consumer_Router>'s routing context.  This contains a
  // context shared by both the write-side and read-side of the
  // <Consumer_Router> Module; the router tasks manage its lifetime through
  // the context's explicit reference count.
  ACE_NEW_RETURN (crc,
                  Peer_Router_Context (Options::instance ()->consumer_port ()),
                  -1);

  MT_Module *crm {};
  // Create the <Consumer_Router> module.
  ACE_NEW_RETURN (crm,
                  MT_Module
                  (ACE_TEXT ("Consumer_Router"),
                   new Consumer_Router (crc),
                   new Consumer_Router (crc)),
                  -1);

  // Push the Modules onto the event_server stream.

  if (this->event_server_.push (srm) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("%p\n"),
                         ACE_TEXT ("push (Supplier_Router)")),
                        -1);
    }
  else if (this->event_server_.push (eam) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("%p\n"),
                         ACE_TEXT ("push (Event_Analyzer)")),
                        -1);
    }
  else if (this->event_server_.push (crm) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("%p\n"),
                         ACE_TEXT ("push (Consumer_Router)")),
                        -1);
    }
  return 0;
}

int
Event_Server::set_watermarks ()
{
  // Set the high and low water marks appropriately.  The water marks
  // control how much data can be buffered before the queues are
  // considered "full."
  size_t wm = Options::instance ()->low_water_mark ();

  if (this->event_server_.control (ACE_IO_Cntl_Msg::SET_LWM,
                                   &wm) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("%p\n"),
                         ACE_TEXT ("push (setting low watermark)")),
                        -1);
    }

  wm = Options::instance ()->high_water_mark ();
  if (this->event_server_.control (ACE_IO_Cntl_Msg::SET_HWM,
                                   &wm) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("%p\n"),
                         ACE_TEXT ("push (setting high watermark)")),
                        -1);
    }
  return 0;
}

int
Event_Server::run_event_loop ()
{
  // Begin the timer.
  Options::instance ()->start_timer ();

  // Perform the main event loop waiting for the user to type ^C or to
  // enter a line on the ACE_STDIN.

  ACE_Reactor::instance ()->run_reactor_event_loop ();

  // Close down the stream and call the <close> hooks on all the
  // <ACE_Task>s in the various Modules in the Stream.
  this->event_server_.close ();

  // Wait for the threads in the <Consumer_Router> and
  // <Supplier_Router> to exit.
  return ACE_Thread_Manager::instance ()->wait ();
}

int
Event_Server::svc ()
{
  if (this->configure_stream () == -1)
    {
      return -1;
    }
  else if (this->set_watermarks () == -1)
    {
      return -1;
    }
  else if (this->run_event_loop () == -1)
    {
      return -1;
    }
  else
    {
      return 0;
    }
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
#if defined (ACE_HAS_THREADS)
  Options::instance ()->parse_args (argc, argv);

  // Initialize the <Event_Server>.
  Event_Server event_server;

  // Run the event server's event-loop.
  int const result = event_server.svc ();

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("exiting main\n")));

  return result;
#else
  ACE_UNUSED_ARG (argc);
  ACE_UNUSED_ARG (argv);
  ACE_ERROR_RETURN ((LM_ERROR,
                     ACE_TEXT ("threads not supported on this platform\n")),
                    1);
#endif /* ACE_HAS_THREADS */
}
