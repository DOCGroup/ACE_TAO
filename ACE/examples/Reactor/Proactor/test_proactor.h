/*
**
*/

#ifndef _TEST_PROACTOR_H
#define _TEST_PROACTOR_H

#include "ace/Asynch_IO.h"

/**
 * @brief Receives network data and writes it to a file.
 *
 * ACE_Asynch_Acceptor creates this class when a new connection arrives.
 */
class Receiver : public ACE_Service_Handler
{
  // = TITLE
  //     The class will be created by <ACE_Asynch_Acceptor> when new
  //     connections arrive.  This class will then receive data from
  //     the network connection and dump it to a file.
public:
  Receiver ();
  ~Receiver () override;

  void open (ACE_HANDLE handle,
                     ACE_Message_Block &message_block) override;
  // This is called after the new connection has been accepted.

protected:
  // These methods are called by the framework

  void handle_read_stream (const ACE_Asynch_Read_Stream::Result &result) override;
  // This is called when asynchronous <read> operation from the socket
  // complete.

  void handle_write_file (const ACE_Asynch_Write_File::Result &result) override;
  // This is called when an asynchronous <write> to the file
  // completes.

private:
  int initiate_read_stream ();

  /// Asynchronous reader for the socket.
  ACE_Asynch_Read_Stream rs_;

  /// File receiving the data.
  ACE_HANDLE dump_file_;

  /// Asynchronous writer for the file.
  ACE_Asynch_Write_File wf_;

  /// Current offset in the output file.
  u_long file_offset_;

  /// Handle for I/O with the remote peer.
  ACE_HANDLE handle_;
};

#endif /* _TEST_PROACTOR_H */
