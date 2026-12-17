// Handles UNIX datagram messages from local host.

#ifndef _HANDLE_L_CODGRAM_H
#define _HANDLE_L_CODGRAM_H

#include "ace/Service_Config.h"
#include "ace/Reactor.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Service_Types.h"
#include "ace/LSOCK_CODgram.h"
#include "ace/UNIX_Addr.h"
#include "ace/svc_export.h"
#include <iterator>

#if !defined (ACE_LACKS_UNIX_DOMAIN_SOCKETS)

class ACE_Svc_Export Handle_L_CODgram : public ACE_Service_Object, public ACE_LSOCK_CODgram
{
public:
  Handle_L_CODgram ();
  Handle_L_CODgram (Handle_L_CODgram const &) = delete;
  Handle_L_CODgram (Handle_L_CODgram &&) = delete;
  Handle_L_CODgram &operator= (Handle_L_CODgram const &) = delete;
  Handle_L_CODgram &operator= (Handle_L_CODgram &&) = delete;
  int init (int argc, ACE_TCHAR *argv[]) override;
  int info (ACE_TCHAR **, size_t) const override;
  int fini () override;

public:
  int open (ACE_UNIX_Addr const &suad, int async = 0);
  ACE_HANDLE get_handle () const override;
  int handle_input (ACE_HANDLE) override;
  int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override;

  ACE_TCHAR rendezvous[MAXPATHLEN + 1] {};
  static ACE_TCHAR const *DEFAULT_RENDEZVOUS;
};

extern ACE_Service_Object_Type lc;

#if defined (__ACE_INLINE__)
#define ACE_INLINE inline
#include "Handle_L_CODgram.inl"
#else
#define ACE_INLINE
#endif /* __ACE_INLINE__ */

#endif /* ACE_LACKS_UNIX_DOMAIN_SOCKETS */
#endif /* _HANDLE_L_CODGRAM_H */
