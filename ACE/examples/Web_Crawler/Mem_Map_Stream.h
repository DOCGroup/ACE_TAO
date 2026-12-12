/* -*- C++ -*- */

//=============================================================================
/**
 *  @file    Mem_Map_Stream.h
 *
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */
//=============================================================================


#ifndef _MEM_MAP_STREAM_H
#define _MEM_MAP_STREAM_H
#include /**/ "ace/pre.h"

#include "ace/SOCK_Stream.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */


#include "ace/Mem_Map.h"
#include "ace/SOCK_Connector.h"
#include "ace/Connector.h"
#include "ace/Svc_Handler.h"
#include "ace/Strategies_T.h"

/**
 * @class Mem_Map_Stream
 *
 * @brief Provides a memory-mapped stream abstraction to simplify parsing
 * of tokens.
 *
 * This class makes it possible to treat an connection as a stream
 * of bytes, similar to the C library stdio streams.  The contents
 * of the connection are buffered incrementally in a memory-mapped
 * file.  This class maintains pointers to two positions in the
 * stream:
 * 1. The @c recv position, which keeps track of the beginning of a
 * token that is in the stream.
 * 2. The @c get position, which moves along character-by-character
 * until the end of the token is reached.
 * Once a token has been located, it can be extracted from the
 * stream by calling the @c recv.  The length of the token, i.e.,
 * the @a recv_len, is the length in bytes between the @c get
 * position and the @c recv position.  Once the token has been
 * extracted, the @c recv and @c get positions can be updated by the
 * @c seek method.
 */
class Mem_Map_Stream
{
public:
  using Svc_Handler = ACE_Svc_Handler<ACE_SOCK_STREAM, ACE_NULL_SYNCH>;

  using STRAT_CONNECTOR = ACE_Strategy_Connector<Svc_Handler, ACE_SOCK_CONNECTOR>;

  /// Initialize this object.
  virtual int open (STRAT_CONNECTOR *connector,
                    const ACE_INET_Addr &);

  virtual ~Mem_Map_Stream ();

  /// @name Accessor
  /// @{

  /// Returns the underlying @c ACE_SOCK_Stream.
  ACE_SOCK_Stream &stream ();

  /// @}

  /// @name I/O methods
  /// @{

  /// Send @a size bytes in @a buf to the connected peer.  This is a
  /// completely unbuffered call.
  virtual ssize_t send_n (const void *buf,
                          size_t size,
                          ACE_Time_Value *tv = 0);

  /**
   * Return the next character in the stream and advance the @c get
   * position.  Returns EOF when the @c get position reaches the end of
   * the HTTP stream.
   */
  virtual int get_char ();

  /**
   * Returns a pointer to array of at most @a len characters starting
   * at the @c recv position.  If the @c recv position + @a len extends
   * past the EOF then @a len is set to the number of characters
   * between the @c recv position and the EOF and both the @c get and
   * @c recv positions are advanced by @a len.  Returns 0 if the @c recv
   * position is at the EOF.
   */
  virtual const char *recv (size_t &len);

  /// Returns a pointer to array of characters starting at the @c recv
  /// position.
  virtual const char *recv () const;

  /// Returns the length in bytes between the @c get position and the
  /// @c recv position.
  virtual size_t recv_len () const;

  /**
   * Resets the @c get and @c recv positions to the beginning of the
   * stream.  This works since all the data has been cached in the
   * memory-mapped backing store.
   */
  virtual int rewind ();

  /**
   * Returns the nth character @a offset from the @c get position in the
   * stream without advancing the @c get position.  Automatically
   * extends the backing store if necessary.  Returns EOF if @a offset
   * is past the end of the stream.
   */
  virtual int peek_char (size_t offset);

  /**
   * Return a pointer to an array of @a size characters starting at
   * @a offset characters from the @c get position in the stream without
   * advancing the @c get position.  Automatically extends the backing
   * store if necessary.  Returns 0 if @a offset or <offset + size> is
   * past the end of the stream.
   */
  virtual const char *peek_str (size_t offset, size_t size);

  /**
   * Sets the @c get and @c recv positions as follows:
   *    o If @a whence is @c SEEK_SET, the positions are set to @a offset
   *      bytes from the start of the stream.
   *
   *    o  If @a whence is @c SEEK_CUR, the positions are set to the
   *       current @c get position plus @a offset.
   *
   *    o  If @a whence is @c SEEK_END, the positions are set to the size
   *       of the stream plus @a offset.
   */
  virtual ACE_OFF_T seek (ACE_OFF_T offset, int whence = SEEK_CUR);

  /// Returns 1 if we're at the end of the HTTP stream, else 0.
  virtual int eof () const;


  /*
  typedef ACE_NOOP_Creation_Strategy<Svc_Handler>
  NULL_CREATION_STRATEGY;
  typedef ACE_NOOP_Concurrency_Strategy<Svc_Handler>
  NULL_ACTIVATION_STRATEGY;
  typedef ACE_Cached_Connect_Strategy<Svc_Handler,
                                    ACE_SOCK_CONNECTOR,
                                    ACE_SYNCH_NULL_MUTEX>
                                    CACHED_CONNECT_STRATEGY;*/

  Svc_Handler *svc_handler ();

  /// @}

private:
  /**
   * Grow the file by reading another chunk from the HTTP socket and
   * extend the mapping to cover this chunk.  Returns -1 on failure or
   * EOF, else 0.
   */
  int grow_file_and_remap ();

  //ACE_SOCK_Stream stream_;

  /**
   * Connection to peer. The granularity is at the Svc_Handler level.
   * The Svc_Handler has an SOCK_Stream.
   * Configure the Strategy Connector with a strategy that caches
   * connection.
   */
  Svc_Handler *svc_handler_;
  /*
  NULL_CREATION_STRATEGY creation_strategy_;
  NULL_ACTIVATION_STRATEGY activation_strategy_;
  CACHED_CONNECT_STRATEGY caching_connect_strategy_;

  STRAT_CONNECTOR *strat_connector_;  */

  /// Memory-mapped file that we're iterating over.
  ACE_Mem_Map mem_map_;

  /// Pointer to the address where the next <recv> method will start.
  char *recv_pos_;

  /// Pointer to the address where the next @c get_char method will
  /// start.
  char *get_pos_;

  /// Address at the end of the file mapping.
  char *end_of_mapping_plus1_;
};

#include /**/ "ace/post.h"
#endif /* _MEM_MAP_STREAM_H */
