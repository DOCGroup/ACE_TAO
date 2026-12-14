//=============================================================================
/**
 * @file client_i.h
 *
 *  *
 * Header for the SSLIOP Callback test client callback implementation.
 *
 * @author Robert Martin <martin_r@ociweb.com>
 */
//=============================================================================

#ifndef CLIENT_I_H
#define CLIENT_I_H

#include "clientS.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "serverC.h"

class client_i
  : public virtual POA_client
{
public:
  client_i (server_ptr s);
  ~client_i () override;

  void test_reply (const char *msg) override;

private:
  server_var server_;
};

#endif  /* CLIENT_I_H */
