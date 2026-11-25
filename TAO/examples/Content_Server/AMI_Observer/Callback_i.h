
/**
 *  @file Callback_i.h
 *   @brief Header file for the Web_Server::Callback implementation.
 *  @author  Ossama Othman <ossama@uci.edu>
 */
//=============================================================================

#ifndef CALLBACK_I_H
#define CALLBACK_I_H

#include "ace/FILE_Addr.h"
#include "ace/FILE_IO.h"
#include "Push_Web_ServerS.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

/// @brief Implements the Web_Server::Callback interface.
///
/// A @c Callback object implements the Observer pattern. It simply
/// "watches" while the Content Server pushes chunks of data to it. Once the
/// Content Server pushes the last chunk of data, the @c Callback object spawns
/// an external viewer to display the pushed data based on the data content
/// type returned by the Iterator_Factory::register_callback() method.
///
/// Since the server pushes data to the @c Callback object asynchronously, and
/// since instances of this @c Callback class are registered with the Content
/// Server asynchronously, there is no guarantee that the metadata containing
/// the content type will arrive before the content of the file. As such, this
/// class atomically sets and checks the flags that provide the current
/// condition of the metadata and content, in case two concurrently running
/// threads attempt to update the state contained within a given @c Callback
/// object.
class Callback_i :
  public virtual POA_Web_Server::Callback
{
  /// Dummy friend class declaration to quiet down a warning.
  friend class Callback_i_Friend;

public:
  Callback_i (int *request_count);
  Callback_i (Callback_i const&) = delete;
  Callback_i (Callback_i&&) = delete;
  Callback_i& operator= (Callback_i const&) = delete;
  Callback_i& operator= (Callback_i&&) = delete;

  explicit Callback_i (std::atomic<int>& request_count);

  /// This operation returns the next @a chunk of the file starting at
  /// the file offset.  If there are no more bindings, false is returned.
  void next_chunk (Web_Server::Chunk_Type const& chunk,
                   CORBA::Boolean last_chunk) override;

  /// Set metadata associated with received data.
  void metadata (Web_Server::Metadata_Type const& metadata);

private:
  /// Destructor must be private to ensure that this object is
  /// allocated on the heap.
  ~Callback_i () override;

  /// Returns one if the metadata was received, and zero otherwise.
  int metadata_received ();

  /// Returns one if the entire content was received, and zero
  /// otherwise.
  int content_received ();

  /// Get the name of the viewer associated with the file being
  /// retrieved.
  int get_viewer (char *viewer, size_t length);

  /// Spawn an external view to display the retrieved file.
  int spawn_viewer ();

private:
  /// Deactivate this Callback servant.
  void deactivate ();

private:
  /// The Addr corresponding to the retrieved file.
  ACE_FILE_Addr file_;

  /// The object that provides all file related IO operations
  /// (e.g. read, write, etc).
  ACE_FILE_IO file_io_;

  /// Reference to this Reply Handler's self.
  Web_Server::AMI_CallbackHandler_var ami_handler_;

  /// The metadata associated with the file being retrieved from the
  /// web server.
  Web_Server::Metadata_Type metadata_;

  /// Flag that indicates entire data content has been received.
  int last_chunk_;

  /// Lock used to prevent race conditions when checking to see if
  /// metadata or entire content has been received.
  TAO_SYNCH_MUTEX lock_;

  /**
   * Pointer to external status monitoring variable. The contents (not
   * the pointer itself) of the <pending_data> parameter will be
   * decremented when file retrieval has completed.
   */
  int *request_count_;
};

#endif  /* CALLBACK_I_H */
