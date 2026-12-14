//=============================================================================
/**
 *  @file    PM_Client.h
 *
 *  @author Douglas C. Schmidt
 */
//=============================================================================


#ifndef _PM_CLIENT_H
#define _PM_CLIENT_H

#include "Protocol_Manager.h"

/**
 * @class PM_Client
 *
 * @brief Provides the client side of the friend manager lookup table abstraction.
 */
class PM_Client : public Protocol_Manager
{
public:
  PM_Client ();
  ~PM_Client () override;

  int encode (char *packet, int &total_bytes) override = 0;
  int decode (char *packet, int &total_bytes) override = 0;
  virtual void process ();

protected:
  int max_key_length;

  virtual char *handle_protocol_entries (char const *cp,
                                         char const *key_name1,
                                         char const *key_name2 = 0);

  Protocol_Record *insert_protocol_info (Protocol_Record &protocol_record) override;
};

#endif /* _PM_CLIENT_H */

