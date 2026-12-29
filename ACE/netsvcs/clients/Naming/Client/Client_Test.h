#include "ace/Event_Handler.h"
#include "ace/Naming_Context.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

class Client_Test : public ACE_Event_Handler
{
public:
  Client_Test ();
  Client_Test (Client_Test const &) = delete;
  Client_Test (Client_Test &&) = delete;
  Client_Test &operator= (Client_Test const &) = delete;
  Client_Test &operator= (Client_Test &&) = delete;

  /// Caches the reactor and registers this object with it.
  int open ();

  /// Closes things down and frees resources.
  int close ();

  /// Handles user-entered commands.
  int handle_input (ACE_HANDLE handle) override;

  /// Prints the available name options.
  void list_options ();

  int bind (char const *key,
            char const *value,
            char const *type = "");
  // Bind a key to a value

  int unbind (char const *key);
  // Unbind a name binding

  int rebind (char const *key,
              char const *value,
              char const *type = "");
  // Rebind a name binding

  int find (char const *key);
  // Find the value associated with a key

  int list_names (char const *pattern);
  // Find all names that match pattern

  int list_values (char const *pattern);
  // Find all values that match pattern

  int list_types (char const *pattern);
  // Find all types that match pattern

  int list_name_entries (char const *pattern);
  // Find all names that match pattern

  int list_value_entries (char const *pattern);
  // Find all values that match pattern

  int list_type_entries (char const *pattern);
  // Find all types that match pattern

private:
  ACE_Name_Options *name_options_ {};
  // Name Options associated with the Naming Context

  /// Displays the user menu.
  void display_menu ();

  /// Selects the PROC_LOCAL naming context.
  int set_proc_local ();
  // Set options to use PROC_LOCAL naming context

  /// Selects the NODE_LOCAL naming context.
  int set_node_local ();
  // Set options to use NODE_LOCAL naming context

  int set_host (char const *hostname, int port);
  // Set options to use NET_LOCAL naming context specifying host name
  // and port number
};
