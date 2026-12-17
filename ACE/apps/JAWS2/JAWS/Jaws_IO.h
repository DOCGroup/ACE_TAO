/**
 *  @file Jaws_IO.h
 *  @author James Hu
 */

#ifndef JAWS_IO_H
#define JAWS_IO_H

#include "ace/ACE.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Asynch_IO.h"
#include "ace/SOCK_Stream.h"
#include "ace/Singleton.h"
#include "ace/Synch_Traits.h"

#include "JAWS/Export.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL
class ACE_Message_Block;
ACE_END_VERSIONED_NAMESPACE_DECL

class JAWS_IO_Handler;
class JAWS_IO_Acceptor;

/**
 * @class JAWS_IO
 *
 * @brief This class defines the abstract interface for an I/O class in
 * the context of Web-likes servers
 *
 * An I/O class should have the following interface. Derived
 * classes will define the exactly how the I/O will take place
 * (Asynchronous, Synchronous, Reactive)
 */
class JAWS_Export JAWS_IO
{
public:
  JAWS_IO ();
  virtual ~JAWS_IO ();
  JAWS_IO (JAWS_IO const &) = delete;
  JAWS_IO (JAWS_IO &&) = delete;
  JAWS_IO &operator= (JAWS_IO const &) = delete;
  JAWS_IO &operator= (JAWS_IO &&) = delete;

  //  void acceptor (JAWS_IO_Acceptor *acceptor);
  //  void handler (JAWS_IO_Handler *handler);
  //  void handle (ACE_HANDLE h);
  //  ACE_HANDLE handle ();

  // James, please add documentation here.

  /// accept a passive connection
  virtual void accept (JAWS_IO_Handler *ioh,
                       ACE_Message_Block *mb = nullptr,
                       unsigned int size = 0) = 0;

  /// read from the handle size bytes into the message block.
  virtual void read (JAWS_IO_Handler *ioh,
                     ACE_Message_Block *mb,
                     unsigned int size) = 0;

  /// send header, filename, trailer to the handle.
  virtual void transmit_file (JAWS_IO_Handler *ioh,
                              ACE_HANDLE file,
                              char const *header,
                              unsigned int header_size,
                              char const *trailer,
                              unsigned int trailer_size) = 0;

  /// send header, filename, trailer to the handle.
  virtual void transmit_file (JAWS_IO_Handler *ioh,
                              char const *filename,
                              char const *header,
                              unsigned int header_size,
                              char const *trailer,
                              unsigned int trailer_size) = 0;

  /// read data from the handle and store in filename.
  virtual void receive_file (JAWS_IO_Handler *ioh,
                             char const *filename,
                             void *initial_data,
                             unsigned int initial_data_length,
                             unsigned int entire_length) = 0;

  /// send a confirmation message to the handle.
  virtual void send_confirmation_message (JAWS_IO_Handler *ioh,
                                          char const *buffer,
                                          unsigned int length) = 0;

  /// send an error message to the handle.
  virtual void send_error_message (JAWS_IO_Handler *ioh,
                                   char const *buffer,
                                   unsigned int length) = 0;

protected:
  ACE_HANDLE handle_;
  /// Non-owning pointer to the active I/O handler.
  JAWS_IO_Handler *handler_;
  ACE_INET_Addr *inet_addr_;
  JAWS_IO_Acceptor *acceptor_;
};

/**
 * @class JAWS_Synch_IO
 *
 * @brief This class defines the interface for a Synchronous I/O class.
 */
class JAWS_Export JAWS_Synch_IO : public JAWS_IO
{
public:
  JAWS_Synch_IO ();
  ~JAWS_Synch_IO () override;
  JAWS_Synch_IO (JAWS_Synch_IO const &) = delete;
  JAWS_Synch_IO (JAWS_Synch_IO &&) = delete;
  JAWS_Synch_IO &operator= (JAWS_Synch_IO const &) = delete;
  JAWS_Synch_IO &operator= (JAWS_Synch_IO &&) = delete;

  void accept (JAWS_IO_Handler *ioh,
               ACE_Message_Block *mb = nullptr,
               unsigned int size = 0) override;

  void read (JAWS_IO_Handler *ioh,
             ACE_Message_Block *mb,
             unsigned int size) override;

  void transmit_file (JAWS_IO_Handler *ioh,
                      ACE_HANDLE handle,
                      char const *header,
                      unsigned int header_size,
                      char const *trailer,
                      unsigned int trailer_size) override;

  void transmit_file (JAWS_IO_Handler *ioh,
                      char const *filename,
                      char const *header,
                      unsigned int header_size,
                      char const *trailer,
                      unsigned int trailer_size) override;

  void receive_file (JAWS_IO_Handler *ioh,
                     char const *filename,
                     void *initial_data,
                     unsigned int initial_data_length,
                     unsigned int entire_length) override;

  void send_confirmation_message (JAWS_IO_Handler *ioh,
                                  char const *buffer,
                                  unsigned int length) override;

  void send_error_message (JAWS_IO_Handler *ioh,
                           char const *buffer,
                           unsigned int length) override;

protected:
  virtual void send_message (JAWS_IO_Handler *ioh,
                             char const *buffer,
                             unsigned int length);
};

using JAWS_Synch_IO_Singleton = ACE_Singleton<JAWS_Synch_IO, ACE_SYNCH_MUTEX>;

/// Available on asynchronous I/O-capable systems.
#if defined (ACE_HAS_WIN32_OVERLAPPED_IO) || defined (ACE_HAS_AIO_CALLS)

/**
 * @class JAWS_Asynch_IO
 *
 * @brief This class defines the interface for a Asynchronous I/O class.
 */
class JAWS_Export JAWS_Asynch_IO : public JAWS_IO
{
public:
  JAWS_Asynch_IO ();
  ~JAWS_Asynch_IO () override;
  JAWS_Asynch_IO (JAWS_Asynch_IO const &) = delete;
  JAWS_Asynch_IO (JAWS_Asynch_IO &&) = delete;
  JAWS_Asynch_IO &operator= (JAWS_Asynch_IO const &) = delete;
  JAWS_Asynch_IO &operator= (JAWS_Asynch_IO &&) = delete;

  void accept (JAWS_IO_Handler *ioh,
               ACE_Message_Block *mb = nullptr,
               unsigned int size = 0) override;

  void read (JAWS_IO_Handler *ioh,
             ACE_Message_Block *mb,
             unsigned int size) override;

  void transmit_file (JAWS_IO_Handler *ioh,
                      ACE_HANDLE handle,
                      char const *header,
                      unsigned int header_size,
                      char const *trailer,
                      unsigned int trailer_size) override;

  void transmit_file (JAWS_IO_Handler *ioh,
                      char const *filename,
                      char const *header,
                      unsigned int header_size,
                      char const *trailer,
                      unsigned int trailer_size) override;

  void receive_file (JAWS_IO_Handler *ioh,
                     char const *filename,
                     void *initial_data,
                     unsigned int initial_data_length,
                     unsigned int entire_length) override;

  void send_confirmation_message (JAWS_IO_Handler *ioh,
                                  char const *buffer,
                                  unsigned int length) override;

  void send_error_message (JAWS_IO_Handler *ioh,
                           char const *buffer,
                           unsigned int length) override;

#ifdef ACE_LYNXOS_MAJOR
#ifdef ERROR_MESSAGE
#undef ERROR_MESSAGE
#endif /* ERROR_MESSAGE */
#endif /* ACE_LYNXOS_MAJOR */

  enum Message_Types
  {
    CONFIRMATION,
    ERROR_MESSAGE
  };

protected:
  virtual void send_message (JAWS_IO_Handler *ioh,
                             char const *buffer,
                             unsigned int length,
                             long act);
};

using JAWS_Asynch_IO_Singleton = ACE_Singleton<JAWS_Asynch_IO, ACE_SYNCH_MUTEX>;

/**
 * @class JAWS_Asynch2_IO
 This version of Asynch_IO has a do nothing accept() implementation.
 */
class JAWS_Export JAWS_Asynch2_IO : public JAWS_Asynch_IO
{
public:
  /// does nothing
  virtual void accept (JAWS_IO_Handler *ioh,
                       ACE_Message_Block *mb = nullptr,
                       unsigned int size = 0);
};

using JAWS_Asynch2_IO_Singleton = ACE_Singleton<JAWS_Asynch2_IO, ACE_SYNCH_MUTEX>;

#endif /* ACE_HAS_WIN32_OVERLAPPED_IO || ACE_HAS_AIO_CALLS */

#endif /* JAWS_IO_H */
