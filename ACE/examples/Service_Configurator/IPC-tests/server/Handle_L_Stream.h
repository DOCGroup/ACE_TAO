// Handle connections from local UNIX domain sockets.

#ifndef _HANDLE_L_STREAM_H
#define _HANDLE_L_STREAM_H

#include "ace/Service_Config.h"
#include "ace/Reactor.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Service_Types.h"
#include "ace/UNIX_Addr.h"
#include "ace/LSOCK_Acceptor.h"
#include "ace/svc_export.h"
#include <iterator>

#if !defined (ACE_LACKS_UNIX_DOMAIN_SOCKETS)

class ACE_Svc_Export Handle_L_Stream : public ACE_Service_Object, public ACE_LSOCK_Acceptor
{
public:
  Handle_L_Stream ();
  ~Handle_L_Stream ();
  Handle_L_Stream (Handle_L_Stream const &) = delete;
  Handle_L_Stream (Handle_L_Stream &&) = delete;
  Handle_L_Stream &operator= (Handle_L_Stream const &) = delete;
  Handle_L_Stream &operator= (Handle_L_Stream &&) = delete;
  int init (int argc, ACE_TCHAR *argv[]) override;
  int info (ACE_TCHAR **, size_t) const override;
  int fini () override;

private:
  int open (ACE_UNIX_Addr const &suas, int async = 0);
  ACE_HANDLE get_handle () const override;
  int handle_input (ACE_HANDLE fd) override;
  int handle_close (ACE_HANDLE fd, ACE_Reactor_Mask) override;

  ACE_TCHAR rendezvous[MAXPATHLEN + 1] {};
  static ACE_TCHAR const *DEFAULT_RENDEZVOUS;
  static char *login_name;
  static char login[ACE_MAX_USERID];
};

extern ACE_Service_Object_Type ls;

#if defined (__ACE_INLINE__)
#define ACE_INLINE inline
#include "Handle_L_Stream.inl"
#else
#define ACE_INLINE
#endif /* __ACE_INLINE__ */
#endif /* ACE_LACKS_UNIX_DOMAIN_SOCKETS */
#endif /* _HANDLE_L_STREAM_H */
