/*
** Copyright 2001 Addison Wesley. All Rights Reserved.
*/

#ifndef _REACTIVE_LOGGING_SERVER_EX_H
#define _REACTIVE_LOGGING_SERVER_EX_H

#include <new>
#include "ace/ACE.h"
#include "ace/FILE_IO.h"
#include "ace/Handle_Set.h"
#include "ace/Hash_Map_Manager.h"
#include "ace/INET_Addr.h"
#include "ace/Log_Record.h"
#include "ace/SOCK_Acceptor.h"
#include "ace/SOCK_Stream.h"
#include "Logging_Server.h"
#include "Logging_Handler.h"
#include "ace/Null_Mutex.h"
#include "ace/os_include/os_fcntl.h"

using LOG_MAP = ACE_Hash_Map_Manager<ACE_HANDLE, ACE_FILE_IO *, ACE_Null_Mutex>;

class Reactive_Logging_Server_Ex : public Logging_Server
{
protected:
  // Associate an active handle to an <ACE_FILE_IO> pointer.
  LOG_MAP log_map_;

  // Keep track of acceptor socket and all the connected
  // stream socket handles.
  ACE_Handle_Set master_handle_set_;

  // Keep track of read handles marked as active by <select>.
  ACE_Handle_Set active_read_handles_;

  virtual int open (u_short port) {
    if (Logging_Server::open (port) == -1
        || master_handle_set_.set_bit_checked (acceptor ().get_handle ()) == -1)
      return -1;
    return acceptor ().enable (ACE_NONBLOCK);
  }

  virtual int wait_for_multiple_events () {
    active_read_handles_ = master_handle_set_;
    return ACE::select (active_read_handles_.select_width (), active_read_handles_);
  }

  virtual int handle_connections () {
    ACE_SOCK_Stream logging_peer;

    while (acceptor ().accept (logging_peer) != -1) {
      ACE_HANDLE const handle = logging_peer.get_handle ();
      if (master_handle_set_.set_bit_checked (handle) == -1) {
        logging_peer.close ();
        continue;
      }

      // Use the client's hostname as the logfile name.
      ACE_FILE_IO *log_file = new (std::nothrow) ACE_FILE_IO;
      if (log_file == nullptr || make_log_file (*log_file, &logging_peer) == -1
          || log_map_.bind (handle, log_file) != 0) {
        if (log_file != nullptr && log_file->get_handle () != ACE_INVALID_HANDLE)
          log_file->close ();
        delete log_file;
        master_handle_set_.clr_bit (handle);
        logging_peer.close ();
      }
    }
    active_read_handles_.clr_bit (acceptor ().get_handle ());
    return 0;
  }

  virtual int handle_data (ACE_SOCK_Stream *) {
    ACE_Handle_Set_Iterator peer_iterator (active_read_handles_);

    for (ACE_HANDLE handle;
         (handle = peer_iterator ()) != ACE_INVALID_HANDLE;
         ) {
      ACE_FILE_IO *log_file = 0;
      log_map_.find (handle, log_file);
      Logging_Handler logging_handler (*log_file, handle);

      if (logging_handler.log_record () == -1) {
        logging_handler.close ();
        master_handle_set_.clr_bit (handle);
        log_map_.unbind (handle);
        log_file->close ();
        delete log_file;
      }
    }
    return 0;
  }
};

#endif /* _REACTIVE_LOGGING_SERVER_EX_H */
