#include "testS.h"

class client_i : public POA_client
{
public:
  client_i (bool const quiet, server_ptr const s);
  client_i (client_i const &) = delete;
  client_i (client_i &&) = delete;
  client_i &operator= (client_i const &) = delete;
  client_i &operator= (client_i &&) = delete;

  void ping (CORBA::UShort time_to_live) override;

private:
  bool quiet_ {};
  // Be quiet.

  /// Pointer to the server.
  server_var server_ {};
  // Pointer to server.
};
