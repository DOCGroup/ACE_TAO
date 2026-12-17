#include "ace/Event_Handler.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Reactor.h"
#include "ace/Naming_Context.h"

class Dump_Restore : public ACE_Event_Handler
{
public:
  enum Operation_Type
    {
      BIND,
      UNBIND,
      REBIND
    };
  /// Initializes name options and the naming context.
  Dump_Restore (int argc, ACE_TCHAR *argv[]);
  // Initialize name options and naming context
  ~Dump_Restore ();
  Dump_Restore (Dump_Restore const &) = delete;
  Dump_Restore (Dump_Restore &&) = delete;
  Dump_Restore &operator= (Dump_Restore const &) = delete;
  Dump_Restore &operator= (Dump_Restore &&) = delete;

  /// Handles user-entered commands.
  int handle_input (ACE_HANDLE handle) override;
  // Handle user entered commands

  void dump ();

private:
  ACE_TCHAR hostname_[MAXHOSTNAMELEN + 1];
  // Cache the hostname and port number for remote case

  /// Displays the user menu.
  void display_menu ();

  /// Selects the PROC_LOCAL naming context.
  int set_proc_local ();

  /// Selects the NODE_LOCAL naming context.
  int set_node_local ();

  /// Selects the NET_LOCAL naming context for a host and port.
  int set_host (ACE_TCHAR const *hostname,
                int port);

  /// Exits the application gracefully.
  int quit ();

  int populate (Dump_Restore::Operation_Type op);

  int doit (Dump_Restore::Operation_Type op,
            const char *name,
            const char *value,
            const char *type = "");
  int bind (const char *key,
            const char *value,
            const char *type = "");
  int unbind (const char *key);
  int rebind (const char *key,
              const char *value,
              const char *type = "");

  char filename_[MAXPATHLEN + 1];
  char dump_filename_[MAXPATHLEN + 1];

  u_short port_ {};
  // port server is listening on

  ACE_Naming_Context *ns_context_;
  // Current naming context

  ACE_Naming_Context::Context_Scope_Type ns_scope_;
  // Defines the scope of the naming context

  FILE *infile_;
  // input file

  /// Borrowed from ns_context_.
  ACE_Name_Options *name_options_ {};
  // Name Options associated with the Naming Context
};
