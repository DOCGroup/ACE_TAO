/* -*- C++ -*- */

//=============================================================================
/**
 *  @file    SL_Server.h
 *
 *  @author Douglas C. Schmidt
 */
//=============================================================================


#ifndef _SL_SERVER_H
#define _SL_SERVER_H

#include "Single_Lookup.h"

/**
 * @class SL_Server
 *
 * @brief Provides the server's single user lookup table abstraction.
 */
class SL_Server : public Single_Lookup
{
public:
  SL_Server (char const *packet);
  virtual Protocol_Record *insert (char const *key_name,
                                   int max_len = MAXUSERIDNAMELEN);
  virtual Protocol_Record *get_each_entry ();
};

#endif /* _SL_SERVER_H */
