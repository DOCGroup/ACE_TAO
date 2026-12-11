/* -*- C++ -*- */

//=============================================================================
/**
 *  @file    SL_Client.h
 *
 *  @author Douglas C. Schmidt
 */
//=============================================================================


#ifndef _SL_CLIENT_H
#define _SL_CLIENT_H

#include "Single_Lookup.h"

/**
 * @class SL_Client
 *
 * @brief Provides the client's single user lookup table abstraction.
 */
class SL_Client : public Single_Lookup
{
public:
  SL_Client (char const *key_name);
  virtual Protocol_Record *insert (char const *key_name,
                                   int max_len = MAXUSERIDNAMELEN);
};

#endif /* _SL_CLIENT_H */
