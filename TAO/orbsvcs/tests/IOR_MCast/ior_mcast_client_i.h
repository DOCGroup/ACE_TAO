#if !defined (IOR_MCAST_CLIENT_I_H)
#define IOR_MCAST_CLIENT_I_H

#include "MCastC.h"
#include "ace/SString.h"

/// Obtains the server reference through a multicast IOR.
class ior_mcast_Client_i
{
 public:
  // = COnstructor and destructor.
  ior_mcast_Client_i ();
  ~ior_mcast_Client_i () = default;

  ior_mcast_Client_i (ior_mcast_Client_i const&) = delete;
  ior_mcast_Client_i (ior_mcast_Client_i&&) = delete;
  ior_mcast_Client_i& operator= (ior_mcast_Client_i const&) = delete;
  ior_mcast_Client_i& operator= (ior_mcast_Client_i&&) = delete;

  int run ();
  // Execute the client example code.

  int init (int& argc, ACE_TCHAR* argv[]);
  // Initialize the client communication endpoint with the server.

 private:
  // mcast_ior
  ACE_CString mcast_url_;
};

#endif /* IOR_MCAST_CLIENT_I_H */
