#include "ace/POSIX_Proactor.h"

#if defined (ACE_HAS_AIO_CALLS)

#if !defined (__ACE_INLINE__)
#include "ace/POSIX_Proactor.inl"
#endif /* __ACE_INLINE__ */

#include "ace/ACE.h"
#include "ace/Flag_Manip.h"
#include "ace/Task_T.h"
#include "ace/Log_Category.h"
#include "ace/Object_Manager.h"
#include "ace/OS_NS_sys_socket.h"
#include "ace/OS_NS_signal.h"
#include "ace/OS_NS_unistd.h"
#include <algorithm>
#include <chrono>
#include <memory>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_POSIX_Wakeup_Completion
 *
 * This result object is used by the @c end_event_loop of the
 * ACE_Proactor interface to wake up all the threads blocking
 * for completions.
 */
class ACE_POSIX_Wakeup_Completion : public ACE_POSIX_Asynch_Result
{
public:
  ACE_POSIX_Wakeup_Completion (ACE_Handler::Proxy_Ptr const &handler_proxy,
                               void const *act = nullptr,
                               ACE_HANDLE event = ACE_INVALID_HANDLE,
                               int priority = 0,
                               int signal_number = ACE_SIGRTMIN);
  ~ACE_POSIX_Wakeup_Completion () override;

  /// This method calls the @c handler's @c handle_wakeup method.
  void complete (size_t bytes_transferred = 0,
                         int success = 1,
                         void const *completion_key = nullptr,
                         u_long error = 0) override;
};

ACE_POSIX_Proactor::ACE_POSIX_Proactor ()
  :  os_id_ (ACE_OS_UNDEFINED)
{
#if defined(__OpenBSD)
  os_id_ = ACE_OS_OPENBSD; // set family
  // do the same

//#else defined (LINUX, __FreeBSD__ ...)
//setup here os_id_
#endif
}

ACE_POSIX_Proactor::~ACE_POSIX_Proactor ()
{
  this->close ();
}

int
ACE_POSIX_Proactor::close ()
{
  return 0;
}

int
ACE_POSIX_Proactor::register_handle (ACE_HANDLE handle,
                                     void const *completion_key)
{
  ACE_UNUSED_ARG (handle);
  ACE_UNUSED_ARG (completion_key);
  return 0;
}

int
ACE_POSIX_Proactor::wake_up_dispatch_threads ()
{
  return 0;
}

int
ACE_POSIX_Proactor::close_dispatch_threads (int)
{
  return 0;
}

size_t
ACE_POSIX_Proactor::number_of_threads () const
{
  // @@ Implement it.
  ACE_NOTSUP_RETURN (0);
}

void
ACE_POSIX_Proactor::number_of_threads (size_t threads)
{
  // @@ Implement it.
  ACE_UNUSED_ARG (threads);
}

ACE_HANDLE
ACE_POSIX_Proactor::get_handle () const
{
  return ACE_INVALID_HANDLE;
}

ACE_Asynch_Read_Stream_Impl *
ACE_POSIX_Proactor::create_asynch_read_stream ()
{
  ACE_Asynch_Read_Stream_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Read_Stream (this),
                  nullptr);
  return implementation;
}

ACE_Asynch_Read_Stream_Result_Impl *
ACE_POSIX_Proactor::create_asynch_read_stream_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE handle,
   ACE_Message_Block &message_block,
   size_t bytes_to_read,
   void const * act,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Read_Stream_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Read_Stream_Result (handler_proxy,
                                                       handle,
                                                       message_block,
                                                       bytes_to_read,
                                                       act,
                                                       event,
                                                       priority,
                                                       signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Write_Stream_Impl *
ACE_POSIX_Proactor::create_asynch_write_stream ()
{
  ACE_Asynch_Write_Stream_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Write_Stream (this),
                  nullptr);
  return implementation;
}

ACE_Asynch_Write_Stream_Result_Impl *
ACE_POSIX_Proactor::create_asynch_write_stream_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE handle,
   ACE_Message_Block &message_block,
   size_t bytes_to_write,
   void const * act,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Write_Stream_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Write_Stream_Result (handler_proxy,
                                                        handle,
                                                        message_block,
                                                        bytes_to_write,
                                                        act,
                                                        event,
                                                        priority,
                                                        signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Read_File_Impl *
ACE_POSIX_Proactor::create_asynch_read_file ()
{
  ACE_Asynch_Read_File_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Read_File (this),
                  nullptr);
  return  implementation;
}

ACE_Asynch_Read_File_Result_Impl *
ACE_POSIX_Proactor::create_asynch_read_file_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE handle,
   ACE_Message_Block &message_block,
   size_t bytes_to_read,
   void const * act,
   u_long offset,
   u_long offset_high,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Read_File_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Read_File_Result (handler_proxy,
                                                     handle,
                                                     message_block,
                                                     bytes_to_read,
                                                     act,
                                                     offset,
                                                     offset_high,
                                                     event,
                                                     priority,
                                                     signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Write_File_Impl *
ACE_POSIX_Proactor::create_asynch_write_file ()
{
  ACE_Asynch_Write_File_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Write_File (this),
                  nullptr);
  return  implementation;
}

ACE_Asynch_Write_File_Result_Impl *
ACE_POSIX_Proactor::create_asynch_write_file_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE handle,
   ACE_Message_Block &message_block,
   size_t bytes_to_write,
   void const * act,
   u_long offset,
   u_long offset_high,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Write_File_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Write_File_Result (handler_proxy,
                                                      handle,
                                                      message_block,
                                                      bytes_to_write,
                                                      act,
                                                      offset,
                                                      offset_high,
                                                      event,
                                                      priority,
                                                      signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Read_Dgram_Impl *
ACE_POSIX_Proactor::create_asynch_read_dgram ()
{
    ACE_Asynch_Read_Dgram_Impl *implementation {};
    ACE_NEW_RETURN (implementation,
                    ACE_POSIX_Asynch_Read_Dgram (this),
                    nullptr);
    return implementation;
}

ACE_Asynch_Read_Dgram_Result_Impl *
ACE_POSIX_Proactor::create_asynch_read_dgram_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE handle,
   ACE_Message_Block *message_block,
   size_t bytes_to_read,
   int flags,
   int protocol_family,
   void const * act,
   ACE_HANDLE event ,
   int priority ,
   int signal_number)
{
  ACE_Asynch_Read_Dgram_Result_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Read_Dgram_Result(handler_proxy,
                                                     handle,
                                                     message_block,
                                                     bytes_to_read,
                                                     flags,
                                                     protocol_family,
                                                     act,
                                                     event,
                                                     priority,
                                                     signal_number),
                  nullptr);

  return implementation;
}

ACE_Asynch_Write_Dgram_Impl *
ACE_POSIX_Proactor::create_asynch_write_dgram ()
{
        ACE_Asynch_Write_Dgram_Impl *implementation {};
        ACE_NEW_RETURN (implementation,
                        ACE_POSIX_Asynch_Write_Dgram (this),
                        nullptr);

    return implementation;
}

ACE_Asynch_Write_Dgram_Result_Impl *
ACE_POSIX_Proactor::create_asynch_write_dgram_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE handle,
   ACE_Message_Block *message_block,
   size_t bytes_to_write,
   int flags,
   void const * act,
   ACE_HANDLE event,
   int priority ,
   int signal_number)
{
  ACE_Asynch_Write_Dgram_Result_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Write_Dgram_Result(handler_proxy,
                                                      handle,
                                                      message_block,
                                                      bytes_to_write,
                                                      flags,
                                                      act,
                                                      event,
                                                      priority,
                                                      signal_number),
                  nullptr);

  return implementation;
}

ACE_Asynch_Accept_Impl *
ACE_POSIX_Proactor::create_asynch_accept ()
{
  ACE_Asynch_Accept_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Accept (this),
                  nullptr);

  return implementation;
}

ACE_Asynch_Accept_Result_Impl *
ACE_POSIX_Proactor::create_asynch_accept_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE listen_handle,
   ACE_HANDLE accept_handle,
   ACE_Message_Block &message_block,
   size_t bytes_to_read,
   void const * act,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Accept_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Accept_Result (handler_proxy,
                                                  listen_handle,
                                                  accept_handle,
                                                  message_block,
                                                  bytes_to_read,
                                                  act,
                                                  event,
                                                  priority,
                                                  signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Connect_Impl *
ACE_POSIX_Proactor::create_asynch_connect ()
{
  ACE_Asynch_Connect_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Connect (this),
                  nullptr);

  return implementation;
}

ACE_Asynch_Connect_Result_Impl *
ACE_POSIX_Proactor::create_asynch_connect_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE connect_handle,
   void const * act,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Connect_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Connect_Result (handler_proxy,
                                                   connect_handle,
                                                   act,
                                                   event,
                                                   priority,
                                                   signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Transmit_File_Impl *
ACE_POSIX_Proactor::create_asynch_transmit_file ()
{
  ACE_Asynch_Transmit_File_Impl *implementation {};
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Transmit_File (this),
                  nullptr);
  return implementation;
}

ACE_Asynch_Transmit_File_Result_Impl *
ACE_POSIX_Proactor::create_asynch_transmit_file_result
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   ACE_HANDLE socket,
   ACE_HANDLE file,
   ACE_Asynch_Transmit_File::Header_And_Trailer *header_and_trailer,
   size_t bytes_to_write,
   u_long offset,
   u_long offset_high,
   size_t bytes_per_send,
   u_long flags,
   void const *act,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_Asynch_Transmit_File_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Transmit_File_Result (handler_proxy,
                                                         socket,
                                                         file,
                                                         header_and_trailer,
                                                         bytes_to_write,
                                                         offset,
                                                         offset_high,
                                                         bytes_per_send,
                                                         flags,
                                                         act,
                                                         event,
                                                         priority,
                                                         signal_number),
                  nullptr);
  return implementation;
}

ACE_Asynch_Result_Impl *
ACE_POSIX_Proactor::create_asynch_timer
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   void const *act,
   ACE_Time_Value const &tv,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  ACE_POSIX_Asynch_Timer *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Timer (handler_proxy,
                                          act,
                                          tv,
                                          event,
                                          priority,
                                          signal_number),
                  nullptr);
  return implementation;
}

void
ACE_POSIX_Proactor::application_specific_code (ACE_POSIX_Asynch_Result *asynch_result,
                                               size_t bytes_transferred,
                                               void const */* completion_key*/,
                                               u_long error)
{
  ACE_SEH_TRY
    {
      // Call completion hook
      asynch_result->complete (bytes_transferred,
                               error ? 0 : 1,
                               nullptr, // No completion key.
                               error);
    }
  ACE_SEH_FINALLY
    {
      // This is crucial to prevent memory leaks
      delete asynch_result;
    }
}

int
ACE_POSIX_Proactor::post_wakeup_completions (int how_many)
{
  ACE_POSIX_Wakeup_Completion *wakeup_completion {};

  for (int ci {}; ci < how_many; ++ci)
    {
      ACE_NEW_RETURN
        (wakeup_completion,
         ACE_POSIX_Wakeup_Completion (this->wakeup_handler_.proxy ()),
         -1);
      if (this->post_completion (wakeup_completion) == -1)
        {
          return -1;
        }
    }

  return 0;
}

ACE_POSIX_Proactor::Proactor_Type
ACE_POSIX_Proactor::get_impl_type ()
{
  return PROACTOR_POSIX;
}

/**
 * @class ACE_AIOCB_Notify_Pipe_Manager
 *
 * @brief This class manages the notify pipe of the AIOCB Proactor.
 *
 * This class acts as the Handler for the
 * @c Asynch_Read operations issued on the notify pipe. This
 * class is very useful in implementing @c Asynch_Accept operation
 * class for the @c AIOCB_Proactor. This is also useful for
 * implementing @c post_completion for @c AIOCB_Proactor.

 * @c AIOCB_Proactor class issues a @c Asynch_Read on
 * the pipe, using this class as the
 * Handler. <POSIX_Asynch_Result *>'s are sent through the
 * notify pipe. When <POSIX_Asynch_Result *>'s show up on the
 * notify pipe, the @c POSIX_AIOCB_Proactor dispatches the
 * completion of the @c Asynch_Read_Stream and calls the
 * @c handle_read_stream of this class. This class calls
 * @c complete on the <POSIX_Asynch_Result *> and thus calls the
 * application handler.
 * Handling the MessageBlock:
 * We give this message block to read the result pointer through
 * the notify pipe. We expect that to read 4 bytes from the
 * notify pipe, for each @c accept call. Before giving this
 * message block to another @c accept, we update @c wr_ptr and put
 * it in its initial position.
 */
class ACE_AIOCB_Notify_Pipe_Manager : public ACE_Handler
{
public:
  ACE_AIOCB_Notify_Pipe_Manager () = delete;
  /// Constructor. You need the posix proactor because you need to call
  /// @c application_specific_code
  ACE_AIOCB_Notify_Pipe_Manager (ACE_POSIX_AIOCB_Proactor *posix_aiocb_proactor);
  ~ACE_AIOCB_Notify_Pipe_Manager () override;

  /// Finish the internal read before releasing its message block.
  int stop ();

  int wake_for_close ();

  /// Send the result pointer through the notification pipe.
  int notify ();

  /// This is the call back method when @c Asynch_Read from the pipe is
  /// complete.
  void handle_read_stream (ACE_Asynch_Read_Stream::Result const &result) override;

private:
  /// The implementation proactor class.
  ACE_POSIX_AIOCB_Proactor  *posix_aiocb_proactor_;

  /// Message block to get ACE_POSIX_Asynch_Result pointer from the pipe.
  ACE_Message_Block message_block_;

  /// Pipe for the communication between Proactor and the
  /// Asynch_Accept/Asynch_Connect and other post_completions
  ACE_Pipe pipe_;

  /// To do asynch_read on the pipe.
  ACE_POSIX_Asynch_Read_Stream read_stream_;
};

ACE_AIOCB_Notify_Pipe_Manager::ACE_AIOCB_Notify_Pipe_Manager (ACE_POSIX_AIOCB_Proactor *posix_aiocb_proactor)
  : posix_aiocb_proactor_ (posix_aiocb_proactor),
    message_block_ (sizeof (2)),
    read_stream_ (posix_aiocb_proactor)
{
  // Open the pipe.
  if (this->pipe_.open () == -1)
    {
      ACELIB_ERROR ((LM_ERROR,
                     ACE_TEXT("%N:%l:%p\n"),
                     ACE_TEXT("ACE_AIOCB_Notify_Pipe_Manager::ACE_AIOCB_Notify_Pipe_Manager:")
                     ACE_TEXT("Open of pipe failed")));
    }

  // Set write side in NONBLOCK mode
  ACE::set_flags (this->pipe_.write_handle (), ACE_NONBLOCK);

  // Set read side in BLOCK mode
  ACE::clr_flags (this->pipe_.read_handle (), ACE_NONBLOCK);

  // Let AIOCB_Proactor know about our handle
  posix_aiocb_proactor_->set_notify_handle (this->pipe_.read_handle ());

  // Open the read stream.
  if (this->read_stream_.open (this->proxy (),
                               this->pipe_.read_handle (),
                               nullptr, // Completion Key
                               nullptr) // Proactor
      == -1)
    {
      ACELIB_ERROR ((LM_ERROR,
                  ACE_TEXT("%N:%l:%p\n"),
                  ACE_TEXT("ACE_AIOCB_Notify_Pipe_Manager::ACE_AIOCB_Notify_Pipe_Manager:")
                  ACE_TEXT("Open on Read Stream failed")));
    }

  // Issue an asynch_read on the read_stream of the notify pipe.
  if (this->read_stream_.read (this->message_block_,
                               1, // enough to read 1 byte
                               nullptr, // ACT
                               0) // Priority
      == -1)
    {
      ACELIB_ERROR ((LM_ERROR,
                  ACE_TEXT("%N:%l:%p\n"),
                  ACE_TEXT("ACE_AIOCB_Notify_Pipe_Manager::ACE_AIOCB_Notify_Pipe_Manager:")
                  ACE_TEXT("Read from pipe failed")));
    }
}

ACE_AIOCB_Notify_Pipe_Manager::~ACE_AIOCB_Notify_Pipe_Manager ()
{
  this->pipe_.close ();
}

int
ACE_AIOCB_Notify_Pipe_Manager::stop ()
{
  this->read_stream_.cancel ();
  // Slot zero is reserved for the notification read. Cancellation can
  // leave a running read in progress. Supply its byte even on systems
  // where ACE_Pipe uses datagrams and closing the writer cannot signal EOF.
  int error {};
  aiocb *request;
  {
    ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, guard, this->posix_aiocb_proactor_->mutex_, -1));
    request = this->posix_aiocb_proactor_->aiocb_list_[0];
  }
  if (request != nullptr && ::aio_error (request) == EINPROGRESS)
    {
      error = this->wake_for_close ();

      while (::aio_error (request) == EINPROGRESS)
        {
          if (::aio_suspend (&request, 1, nullptr) == -1 && errno != EINTR)
            {
              if (error == 0)
                {
                  error = errno;
                }
              ACE_OS::sleep (ACE_Time_Value (0, 1000));
            }
        }
    }
  if (error != 0)
    {
      errno = error;
      return -1;
    }
  return 0;
}


int
ACE_AIOCB_Notify_Pipe_Manager::wake_for_close ()
{
  int status;
  do
    {
      status = this->notify ();
    }
  while (status == -1 && errno == EINTR);
  if (status == -1 && errno != EAGAIN && errno != EWOULDBLOCK)
    {
      int const error = errno;
      ACE_OS::shutdown (this->pipe_.read_handle (), ACE_SHUTDOWN_READ);
      this->pipe_.close_write ();
      return error;
    }
  return 0;
}

int
ACE_AIOCB_Notify_Pipe_Manager::notify ()
{
  // Send the result pointer through the pipe.
  char char_send {};
  ssize_t const ret_val = ACE::send (this->pipe_.write_handle (), &char_send, sizeof (char_send));

  if (ret_val < 0)
    {
      if (errno != EWOULDBLOCK)
        {
#if 0
          ACELIB_ERROR ((LM_ERROR,
                         ACE_TEXT ("(%P %t):%p\n"),
                         ACE_TEXT ("ACE_AIOCB_Notify_Pipe_Manager::notify")
                         ACE_TEXT ("Error:Writing on to notify pipe failed")));
#endif /* 0 */
      return -1;
    }
    }

  return 0;
}

void
ACE_AIOCB_Notify_Pipe_Manager::handle_read_stream
  (ACE_Asynch_Read_Stream::Result const & /*result*/)
{
  // 1. Start new read to avoid pipe overflow

  // Set the message block properly. Put the <wr_ptr> back in the
  // initial position.
  if (this->message_block_.length () > 0)
    {
      this->message_block_.wr_ptr (this->message_block_.rd_ptr ());
    }

  // One accept has completed. Issue a read to handle any
  // <post_completion>s in the future.
  if (-1 == this->read_stream_.read (this->message_block_,
                                     1,   // enough to read 1 byte
                                     nullptr,   // ACT
                                     0) && errno != ECANCELED)
    {
      ACELIB_ERROR ((LM_ERROR,
                ACE_TEXT ("%N:%l:(%P | %t):%p\n"),
                ACE_TEXT ("ACE_AIOCB_Notify_Pipe_Manager::handle_read_stream:")
                ACE_TEXT ("Read from pipe failed")));
    }

  // 2. Do the upcalls
  // this->posix_aiocb_proactor_->process_result_queue ();
}

// Public constructor for common use.
ACE_POSIX_AIOCB_Proactor::ACE_POSIX_AIOCB_Proactor (size_t max_aio_operations)
  : aiocb_notify_pipe_manager_ (nullptr),
    aiocb_list_ (nullptr),
    result_list_ (nullptr),
    aiocb_list_max_size_ (max_aio_operations),
    aiocb_list_cur_size_ (0),
    notify_pipe_read_handle_ (ACE_INVALID_HANDLE),
    num_deferred_aiocb_ (0),
    num_started_aio_ (0)
{
  // Check for correct value for max_aio_operations
  check_max_aio_num ();

  this->wait_list_.reserve (this->aiocb_list_max_size_);
  this->completed_.reserve (this->aiocb_list_max_size_);
  this->create_result_aiocb_list ();

  this->create_notify_manager ();

  // start pseudo-asynchronous accept task
  // one per all future acceptors
  this->get_asynch_pseudo_task().start ();
}

// Special protected constructor for ACE_SUN_Proactor
ACE_POSIX_AIOCB_Proactor::ACE_POSIX_AIOCB_Proactor (size_t max_aio_operations,
                                                    ACE_POSIX_Proactor::Proactor_Type)
  : aiocb_notify_pipe_manager_ (nullptr),
    aiocb_list_ (nullptr),
    result_list_ (nullptr),
    aiocb_list_max_size_ (max_aio_operations),
    aiocb_list_cur_size_ (0),
    notify_pipe_read_handle_ (ACE_INVALID_HANDLE),
    num_deferred_aiocb_ (0),
    num_started_aio_ (0)
{
  //check for correct value for max_aio_operations
  this->check_max_aio_num ();

  this->create_result_aiocb_list ();

  // @@ We should create Notify_Pipe_Manager in the derived class to
  // provide correct calls for virtual functions !!!
}

ACE_POSIX_AIOCB_Proactor::~ACE_POSIX_AIOCB_Proactor ()
{
  this->close();
}

ACE_POSIX_Proactor::Proactor_Type
ACE_POSIX_AIOCB_Proactor::get_impl_type ()
{
  return PROACTOR_AIOCB;
}

int
ACE_POSIX_AIOCB_Proactor::close ()
{
  int notify_error {};
  {
    ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, guard, this->mutex_, -1));
    if (!this->closing_ && this->notify_on_submission_)
      {
        notify_error = this->aiocb_notify_pipe_manager_->wake_for_close ();
      }
    this->closing_ = true;
  }
  ACE_MT (std::lock_guard<std::timed_mutex> waiter (this->wait_lock_);)
  this->get_asynch_pseudo_task ().stop ();

  if (this->aiocb_notify_pipe_manager_ != nullptr
      && this->aiocb_notify_pipe_manager_->stop () == -1)
    {
      notify_error = errno;
    }

  this->clear_result_queue ();
  ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, guard, this->mutex_, -1));
  int const result = this->delete_result_aiocb_list ();
  this->delete_notify_manager ();
  if (notify_error != 0)
    {
      errno = notify_error;
      return -1;
    }
  return result;
}

void ACE_POSIX_AIOCB_Proactor::set_notify_handle (ACE_HANDLE h)
{
  notify_pipe_read_handle_ = h;
}

int ACE_POSIX_AIOCB_Proactor::create_result_aiocb_list ()
{
  if (aiocb_list_ != nullptr)
    {
      return 0;
    }

  ACE_NEW_RETURN (aiocb_list_, aiocb *[aiocb_list_max_size_], -1);

  ACE_NEW_RETURN (result_list_,
                  ACE_POSIX_Asynch_Result *[aiocb_list_max_size_],
                  -1);

  // Initialize the array.
  for (size_t ai {}; ai < this->aiocb_list_max_size_; ++ai)
    {
      aiocb_list_[ai] = nullptr;
      result_list_[ai] = nullptr;
    }

  return 0;
}

int ACE_POSIX_AIOCB_Proactor::delete_result_aiocb_list ()
{
  if (aiocb_list_ == nullptr)  // already deleted
    {
    return 0;
    }

  size_t ai;

  // Try to cancel all uncompleted operations; POSIX systems may have
  // hidden system threads that still can work with our aiocbs!
  for (ai = 0; ai < aiocb_list_max_size_; ++ai)
    {
    if (this->aiocb_list_[ai] != nullptr)  // active operation
        {
      this->cancel_aiocb (result_list_[ai]);
        }
    }

  int num_pending {};

  for (ai = 0; ai < aiocb_list_max_size_; ++ai)
    {
      if (this->aiocb_list_[ai] == nullptr ) //  not active operation
        {
        continue;
        }

      // Get the error and return status of the aio_ operation.
      int error_status {};
      size_t transfer_count {};
      int const flg_completed = this->get_result_status (result_list_[ai], error_status, transfer_count);

      //don't delete uncompleted AIOCB's
      if (flg_completed == 0)  // not completed !!!
        {
          ++num_pending;
#if 0
          char * errtxt = ACE_OS::strerror (error_status);
          if (errtxt == 0)
              errtxt ="?????????";

          char * op = (aiocb_list_[ai]->aio_lio_opcode == LIO_WRITE )?
            "WRITE":"READ" ;

          ACELIB_ERROR ((LM_ERROR,
                      ACE_TEXT("slot=%d op=%s status=%d xfercnt=%d %s\n"),
                      ai,
                      op,
                      error_status,
                      transfer_count,
                      errtxt));
#endif /* 0 */
        }
      else // completed , OK
        {
          delete this->result_list_[ai];
          this->result_list_[ai] = nullptr;
          this->aiocb_list_[ai] = nullptr;
        }
    }

  // If it is not possible cancel some operation (num_pending > 0 ),
  // we can do only one thing -report about this
  // and complain about POSIX implementation.
  // We know that we have memory leaks, but it is better than
  // segmentation fault!
  ACELIB_DEBUG
    ((LM_DEBUG,
      ACE_TEXT("ACE_POSIX_AIOCB_Proactor::delete_result_aiocb_list\n")
      ACE_TEXT(" number pending AIO=%d\n"),
      num_pending));

  delete [] this->aiocb_list_;
  this->aiocb_list_ = nullptr;

  delete [] this->result_list_;
  this->result_list_ = nullptr;

  return (num_pending == 0 ? 0 : -1);
  // ?? or just always return 0;
}

void ACE_POSIX_AIOCB_Proactor::check_max_aio_num ()
{
#if !defined (ACE_ANDROID)
  // Android API 23 introduced a define _POSIX_AIO_MAX 1 which gets used by _SC_AIO_MAX.
  // Previously, without the define, the value returned was -1, which got ignored.
  // Officially, the Android OS does not support AIO so if ACE_HAS_AIO_CALLS is defined
  // then a 3rd party library must be in use and this check is invalid.

  long const max_os_aio_num = ACE_OS::sysconf (_SC_AIO_MAX);

  // Define max limit AIO's for concrete OS
  // -1 means that there is no limit, but it is not true
  // (example, SunOS 5.6)

  if (max_os_aio_num > 0 &&
      aiocb_list_max_size_ > (unsigned long) max_os_aio_num)
  {
    aiocb_list_max_size_ = max_os_aio_num;
  }
#endif

#if defined (__FreeBSD__)
  long max_os_listio_num = ACE_OS::sysconf (_SC_AIO_LISTIO_MAX);
  if (max_os_listio_num > 0
      && aiocb_list_max_size_ > (unsigned long) max_os_listio_num)
    aiocb_list_max_size_ = max_os_listio_num;
#endif /* __FreeBSD__ */

  // check for user-defined value
  // ACE_AIO_MAX_SIZE if defined in POSIX_Proactor.h

  if (aiocb_list_max_size_ <= 0
     || aiocb_list_max_size_ > ACE_AIO_MAX_SIZE)
  {
    aiocb_list_max_size_ = ACE_AIO_MAX_SIZE;
  }

  // check for max number files to open

  int max_num_files = ACE::max_handles ();

  if (max_num_files > 0
      && aiocb_list_max_size_ > (unsigned long) max_num_files)
    {
      ACE::set_handle_limit (aiocb_list_max_size_);

      max_num_files = ACE::max_handles ();
    }

  if (max_num_files > 0
      && aiocb_list_max_size_ > (unsigned long) max_num_files)
  {
    aiocb_list_max_size_ = (unsigned long) max_num_files;
  }

  ACELIB_DEBUG ((LM_DEBUG,
             "(%P | %t) ACE_POSIX_AIOCB_Proactor::Max Number of AIOs=%B\n",
              aiocb_list_max_size_));
}

void
ACE_POSIX_AIOCB_Proactor::create_notify_manager ()
{
  // Remember! this issues a Asynch_Read
  // on the notify pipe for doing the Asynch_Accept/Connect.

  if (aiocb_notify_pipe_manager_ == nullptr)
    {
      ACE_NEW (aiocb_notify_pipe_manager_,
               ACE_AIOCB_Notify_Pipe_Manager (this));
    }
}

void
ACE_POSIX_AIOCB_Proactor::delete_notify_manager ()
{
  // We are responsible for delete as all pointers set to 0 after
  // delete, it is save to delete twice
  delete aiocb_notify_pipe_manager_;
  aiocb_notify_pipe_manager_ = nullptr;
}

int
ACE_POSIX_AIOCB_Proactor::handle_events (ACE_Time_Value &wait_time)
{
  // Decrement <wait_time> with the amount of time spent in the method
  ACE_Countdown_Time const countdown (std::addressof (wait_time));
  return this->handle_events_i (wait_time.msec ());
}

int
ACE_POSIX_AIOCB_Proactor::handle_events ()
{
  return this->handle_events_i (ACE_INFINITE);
}

int
ACE_POSIX_AIOCB_Proactor::notify_completion(int  sig_num)
{
  ACE_UNUSED_ARG (sig_num);

  return this->aiocb_notify_pipe_manager_->notify ();
}

int
ACE_POSIX_AIOCB_Proactor::post_completion (ACE_POSIX_Asynch_Result *result)
{
  ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, ace_mon, this->mutex_, -1));

  if (this->closing_)
    {
      errno = ECANCELED;
      return -1;
    }
  int ret_val = this->putq_result (result);

  return ret_val;
}

int
ACE_POSIX_AIOCB_Proactor::putq_result (ACE_POSIX_Asynch_Result *result)
{
  // this protected method should be called with locked mutex_
  // we can't use GUARD as Proactor uses non-recursive mutex

  if (!result)
    {
      return -1;
    }

  int const sig_num = result->signal_number ();
  int const ret_val = this->result_queue_.enqueue_tail (result);

  if (ret_val == -1)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                            "%N:%l:ACE_POSIX_AIOCB_Proactor::putq_result failed\n"),
                           -1);
    }

  this->notify_completion (sig_num);

  return 0;
}

ACE_POSIX_Asynch_Result * ACE_POSIX_AIOCB_Proactor::getq_result ()
{
  ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, ace_mon, this->mutex_, nullptr));

  ACE_POSIX_Asynch_Result* result {};

  if (!this->completed_.empty ())
    {
      result = this->completed_.back ();
      this->completed_.pop_back ();
      return result;
    }
  if (this->result_queue_.dequeue_head (result) != 0)
    {
      return nullptr;
    }

//  don't waste time if queue is empty - it is normal
//  or check queue size before dequeue_head
//    ACELIB_ERROR_RETURN ((LM_ERROR,
//                       ACE_TEXT("%N:%l:(%P | %t):%p\n"),
//                       ACE_TEXT("ACE_POSIX_AIOCB_Proactor::getq_result failed")),
//                      0);

  return result;
}

int ACE_POSIX_AIOCB_Proactor::clear_result_queue ()
{
  int ret_val {};
  ACE_POSIX_Asynch_Result* result {};

  while ((result = this->getq_result ()) != nullptr)
    {
      delete result;
      ++ret_val;
    }

  return ret_val;
}

int ACE_POSIX_AIOCB_Proactor::process_result_queue ()
{
  int ret_val {};
  ACE_POSIX_Asynch_Result* result {};

  while ((result = this->getq_result ()) != nullptr)
    {
      this->application_specific_code
            (result,
             result->bytes_transferred(), // 0, No bytes transferred.
             nullptr,  // No completion key.
             result->error());   //0, No error.

      ++ret_val;
    }

  return ret_val;
}

int
ACE_POSIX_AIOCB_Proactor::handle_events_i (u_long milli_seconds)
{
  ACE_MT (std::unique_lock<std::timed_mutex> waiter (this->wait_lock_, std::defer_lock);)
  timespec timeout {};
  if (milli_seconds == ACE_INFINITE)
    {
      ACE_MT (waiter.lock ());
    }
  else
    {
      ACE_Time_Value remaining;
      remaining.set_msec (milli_seconds);
      ACE_Countdown_Time countdown (&remaining);
#if defined (ACE_MT_SAFE) && ACE_MT_SAFE != 0
      if (!waiter.try_lock_for (std::chrono::milliseconds (milli_seconds)))
        {
          return 0;
        }
#endif
      countdown.update ();
      timeout = remaining;
    }

  {
    ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, guard, this->mutex_, -1));
    if (this->closing_)
      {
        errno = ECANCELED;
        return -1;
      }
    if (!this->completed_.empty ())
      {
        ACE_MT (guard.release ());
        ACE_MT (waiter.unlock ());
        return this->process_result_queue () > 0;
      }
    this->wait_list_.clear ();
    for (size_t i {}; i < this->aiocb_list_max_size_; ++i)
      {
        if (this->aiocb_list_[i] != nullptr)
          {
            this->wait_list_.push_back (this->aiocb_list_[i]);
          }
      }
    this->notify_on_submission_ = true;
  }

  int const status = ::aio_suspend (this->wait_list_.data (),
                                    static_cast<int> (this->wait_list_.size ()),
                                    milli_seconds == ACE_INFINITE ? nullptr : &timeout);
  int const wait_error = status == -1 ? errno : 0;
  ACE_POSIX_Asynch_Result *notification {};
  {
    ACE_MT (ACE_GUARD_RETURN (ACE_SYNCH_MUTEX, guard, this->mutex_, -1));
    this->notify_on_submission_ = false;
    if (this->closing_)
      {
        errno = ECANCELED;
        return -1;
      }
    if (status == 0)
      {
        size_t index {};
        size_t count = this->aiocb_list_max_size_;
        while (count != 0)
          {
            int error {};
            size_t transferred {};
            ACE_POSIX_Asynch_Result *result = this->find_completed_aio_i (error, transferred, index, count);
            if (result == nullptr)
              {
                break;
              }
            result->set_bytes_transferred (transferred);
            result->set_error (error);
            if (result->aio_fildes == this->notify_pipe_read_handle_)
              {
                notification = result;
              }
            else
              {
                this->completed_.push_back (result);
              }
          }
        std::reverse (this->completed_.begin (), this->completed_.end ());
      }
  }

  int dispatched {};
  if (notification != nullptr)
    {
      // Rearm the internal read before releasing the snapshot to another worker.
      this->application_specific_code (notification, notification->bytes_transferred (),
                                       nullptr, notification->error ());
      ++dispatched;
    }
  ACE_MT (waiter.unlock ());
  dispatched += this->process_result_queue ();
  if (wait_error != 0 && wait_error != EAGAIN && wait_error != EINTR)
    {
      errno = wait_error;
      ACELIB_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("%N:%l:(%P|%t)::%p\n"),
                            ACE_TEXT ("handle_events: aio_suspend failed")), -1);
    }
  return dispatched > 0 ? 1 : 0;
}

int
ACE_POSIX_AIOCB_Proactor::get_result_status (ACE_POSIX_Asynch_Result *asynch_result,
                                             int &error_status,
                                             size_t &transfer_count)
{
  transfer_count = 0;

  // Get the error status of the aio_ operation.
  // The following aio_ptr anathema is required to work around a bug in an over-aggressive
  // optimizer in GCC 4.1.2.
  aiocb *aio_ptr (asynch_result);
  error_status  = aio_error (aio_ptr);
  if (error_status == EINPROGRESS)
    {
      return 0;  // not completed
    }

  ssize_t const op_return = aio_return (aio_ptr);
  if (op_return > 0)
    {
      transfer_count = static_cast<size_t> (op_return);
    }
  // else transfer_count is already 0, error_status reports the error.
  return 1; // completed
}

ACE_POSIX_Asynch_Result *
ACE_POSIX_AIOCB_Proactor::find_completed_aio (int &error_status,
                                              size_t &transfer_count,
                                              size_t &index,
                                              size_t &count)
{
  // parameter index defines initial slot to scan
  // parameter count tells us how many slots should we scan

  ACE_MT (ACE_GUARD_RETURN (ACE_Thread_Mutex, ace_mon, this->mutex_, nullptr));

  return this->find_completed_aio_i (error_status, transfer_count, index, count);
}

ACE_POSIX_Asynch_Result *
ACE_POSIX_AIOCB_Proactor::find_completed_aio_i (int &error_status, size_t &transfer_count,
                                                size_t &index, size_t &count)
{
  ACE_POSIX_Asynch_Result *asynch_result {};

  if (num_started_aio_ == 0)  // save time
    {
    return nullptr;
    }

  for (; count > 0; index++ , count--)
    {
      if (index >= aiocb_list_max_size_) // like a wheel
        {
        index = 0;
        }

      if (aiocb_list_[index] == nullptr) // Dont process null blocks.
        {
        continue;
        }

      if (0 != this->get_result_status (result_list_[index],
                                        error_status,
                                        transfer_count))  // completed
        {
        break;
        }
    } // end for

  if (count == 0) // all processed , nothing found
    {
    return nullptr;
    }
  asynch_result = result_list_[index];

  aiocb_list_[index] = nullptr;
  result_list_[index] = nullptr;
  --aiocb_list_cur_size_;

  num_started_aio_--;  // decrement count active aios
  index++;             // for next iteration
  count--;             // for next iteration

  this->start_deferred_aio ();
  //make attempt to start deferred AIO
  //It is safe as we are protected by mutex_

  return asynch_result;
}

int
ACE_POSIX_AIOCB_Proactor::start_aio (ACE_POSIX_Asynch_Result *result,
                                     ACE_POSIX_Proactor::Opcode op)
{
  ACE_TRACE ("ACE_POSIX_AIOCB_Proactor::start_aio");

  ACE_MT (ACE_GUARD_RETURN (ACE_Thread_Mutex, ace_mon, this->mutex_, -1));

  if (this->closing_)
    {
      errno = ECANCELED;
      return -1;
    }
  int ret_val = (aiocb_list_cur_size_ >= aiocb_list_max_size_) ? -1 : 0;

  if (result == nullptr) // Just check the status of the list
    {
    return ret_val;
    }

  // Save operation code in the aiocb
  switch (op)
    {
    case ACE_POSIX_Proactor::ACE_OPCODE_READ:
      result->aio_lio_opcode = LIO_READ;
      break;

    case ACE_POSIX_Proactor::ACE_OPCODE_WRITE:
      result->aio_lio_opcode = LIO_WRITE;
      break;

    default:
      ACELIB_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("%N:%l:(%P|%t)::")
                         ACE_TEXT ("start_aio: Invalid op code %d\n"),
                         op),
                        -1);
    }

  if (ret_val != 0)   // No free slot
    {
      errno = EAGAIN;
      return -1;
    }

  // Find a free slot and store.

  ssize_t const slot = allocate_aio_slot (result);

  if (slot < 0)
    {
      return -1;
    }

  size_t const index = static_cast<size_t> (slot);

  result_list_[index] = result;   //Store result ptr anyway
  ++aiocb_list_cur_size_;

  ret_val = start_aio_i (result);
  switch (ret_val)
    {
    case 0:     // started OK
      aiocb_list_[index] = result;
      if (this->notify_on_submission_)
        {
          // The active snapshot predates this submission. Wake its pipe read
          // so the next wait includes the new request.
          int notified;
          do
            {
              notified = this->aiocb_notify_pipe_manager_->notify ();
            }
          while (notified == -1 && errno == EINTR);
          if (notified == 0 || errno == EAGAIN || errno == EWOULDBLOCK)
            {
              this->notify_on_submission_ = false;
            }
        }
      return 0;

    case 1:     // OS AIO queue overflow
      num_deferred_aiocb_ ++;
      return 0;

    default:    // Invalid request, there is no point
      break;    // to start it later
    }

  result_list_[index] = nullptr;
  --aiocb_list_cur_size_;
  return -1;
}

ssize_t
ACE_POSIX_AIOCB_Proactor::allocate_aio_slot (ACE_POSIX_Asynch_Result *result)
{
  size_t i {};

  // we reserve zero slot for ACE_AIOCB_Notify_Pipe_Manager
  // so make check for ACE_AIOCB_Notify_Pipe_Manager request

  if (notify_pipe_read_handle_ == result->aio_fildes) // Notify_Pipe ?
    {                                       // should be free,
      if (result_list_[i] != nullptr)           // only 1 request
        {                                   // is allowed
          errno   = EAGAIN;
          ACELIB_ERROR_RETURN ((LM_ERROR,
                     "%N:%l:(%P | %t)::\n"
                     "ACE_POSIX_AIOCB_Proactor::allocate_aio_slot:"
                     "internal Proactor error 0\n"),
                     -1);
        }
    }
  else  //try to find free slot as usual, but starting from 1
    {
      for (i= 1; i < this->aiocb_list_max_size_; ++i)
        {
        if (result_list_[i] == nullptr)
          {
            break;
          }
    }
    }

  if (i >= this->aiocb_list_max_size_)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                           "%N:%l:(%P | %t)::\n"
                           "ACE_POSIX_AIOCB_Proactor::allocate_aio_slot:"
                           "internal Proactor error 1\n"),
                           -1);
    }

  //setup OS notification methods for this aio
  result->aio_sigevent.sigev_notify = SIGEV_NONE;

  return static_cast<ssize_t> (i);
}

// start_aio_i  has new return codes
//     0    AIO was started successfully
//     1    AIO was not started, OS AIO queue overflow
//     -1   AIO was not started, other errors

int
ACE_POSIX_AIOCB_Proactor::start_aio_i (ACE_POSIX_Asynch_Result *result)
{
  ACE_TRACE ("ACE_POSIX_AIOCB_Proactor::start_aio_i");

  int ret_val;
  ACE_TCHAR const *ptype {};

  // Start IO
  // The following aio_ptr anathema is required to work around a bug in
  // the optimizer for GCC 4.1.2
  aiocb * aio_ptr (result);
  switch (result->aio_lio_opcode )
    {
    case LIO_READ :
      ptype = ACE_TEXT ("read ");
      ret_val = aio_read (aio_ptr);
      break;
    case LIO_WRITE :
      ptype = ACE_TEXT ("write");
      ret_val = aio_write (aio_ptr);
      break;
    default:
      ptype = ACE_TEXT ("?????");
      ret_val = -1;
      break;
    }

  if (ret_val == 0)
    {
      ++this->num_started_aio_;
    }
  else // if (ret_val == -1)
    {
      if (errno == EAGAIN || errno == ENOMEM)  //Ok, it will be deferred AIO
        {
        ret_val = 1;
        }
      else
        {
          ACELIB_ERROR ((LM_ERROR,
                         ACE_TEXT ("%N:%l:(%P | %t)::start_aio_i: aio_%s %p\n"),
                         ptype,
                         ACE_TEXT ("queueing failed")));
        }
    }

  return ret_val;
}

int
ACE_POSIX_AIOCB_Proactor::start_deferred_aio ()
{
  ACE_TRACE ("ACE_POSIX_AIOCB_Proactor::start_deferred_aio");

  // This protected method is called from
  // find_completed_aio after any AIO completion
  // We should call this method always with locked
  // ACE_POSIX_AIOCB_Proactor::mutex_
  //
  // It tries to start the first deferred AIO
  // if such exists

  if (num_deferred_aiocb_ == 0)
    {
      return 0;  //  nothing to do
    }

  size_t i {};

  for (i= 0; i < this->aiocb_list_max_size_; ++i)
    {
    if (result_list_[i] !=nullptr       // check for
       && aiocb_list_[i]  ==nullptr)     // deferred AIO
        {
      break;
        }
    }

  if (i >= this->aiocb_list_max_size_)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                           "%N:%l:(%P | %t)::\n"
                           "start_deferred_aio:"
                           "internal Proactor error 3\n"),
                           -1);
    }

  ACE_POSIX_Asynch_Result *result = result_list_[i];

  int const ret_val = start_aio_i (result);

  switch (ret_val)
    {
    case 0 :    //started OK , decrement count of deferred AIOs
      aiocb_list_[i] = result;
      num_deferred_aiocb_ --;
      return 0;

    case 1 :
      return 0;  //try again later

    default :     // Invalid Parameters , should never be
      break;
    }

  //AL notify  user

  result_list_[i] = nullptr;
  --aiocb_list_cur_size_;

  --num_deferred_aiocb_;

  result->set_error (errno);
  result->set_bytes_transferred (0);
  this->putq_result (result);  // we are with locked mutex_ here !

  return -1;
}

int
ACE_POSIX_AIOCB_Proactor::cancel_aio (ACE_HANDLE handle)
{
  // This new method should be called from
  // ACE_POSIX_Asynch_Operation instead of usual ::aio_cancel
  // It scans the result_list_ and defines all AIO requests
  // that were issued for handle "handle"
  //
  // For all deferred AIO requests with handle "handle"
  // it removes its from the lists and notifies user
  //
  // For all running AIO requests with handle "handle"
  // it calls ::aio_cancel. According to the POSIX standards
  // we will receive ECANCELED  for all ::aio_canceled AIO requests
  // later on return from ::aio_suspend

  ACE_TRACE ("ACE_POSIX_AIOCB_Proactor::cancel_aio");

  int    num_total {};
  int    num_cancelled {};

  {
    ACE_MT (ACE_GUARD_RETURN (ACE_Thread_Mutex, ace_mon, this->mutex_, -1));

    if (this->aiocb_list_ == nullptr)
      {
        return 1;
      }
    size_t ai = 0;

    for (ai = 0; ai < this->aiocb_list_max_size_; ++ai)
      {
        if (this->result_list_[ai] == nullptr)    // Skip empty slot
          {
          continue;
          }

        if (this->result_list_[ai]->aio_fildes != handle)  // Not ours
          {
          continue;
          }

        ++num_total;

        ACE_POSIX_Asynch_Result *asynch_result = this->result_list_[ai];

        if (this->aiocb_list_[ai] == nullptr)  // Canceling a deferred operation
          {
            ++num_cancelled;
            --this->num_deferred_aiocb_;

            this->aiocb_list_[ai] = nullptr;
            this->result_list_[ai] = nullptr;
            --this->aiocb_list_cur_size_;

            asynch_result->set_error (ECANCELED);
            asynch_result->set_bytes_transferred (0);
            this->putq_result (asynch_result);
            // we are with locked mutex_ here !
          }
        else      // Cancel started aio
          {
            int const rc_cancel = this->cancel_aiocb (asynch_result);

            if (rc_cancel == 0)    //notification in the future
              num_cancelled++;     //it is OS responsiblity
          }
      }
  } // release mutex_

  if (num_total == 0)
    {
      return 1;  // ALLDONE
    }

  if (num_cancelled == num_total)
    {
      return 0;  // CANCELLED
    }

  return 2; // NOT CANCELLED
}

int
ACE_POSIX_AIOCB_Proactor::cancel_aiocb (ACE_POSIX_Asynch_Result * result)
{
  // This method is called from cancel_aio
  // to cancel a previously submitted AIO request
  int rc = ::aio_cancel (result->aio_fildes, result);

  // Check the return value and return 0/1/2 appropriately.
  if (rc == AIO_CANCELED)
    {
      return 0;
    }
  else if (rc == AIO_ALLDONE)
    {
      return 1;
    }
  else // (rc == AIO_NOTCANCELED)
    {
    return 2;
}
}

#if defined(ACE_HAS_POSIX_REALTIME_SIGNALS)

ACE_POSIX_SIG_Proactor::ACE_POSIX_SIG_Proactor (size_t max_aio_operations)
  :  ACE_POSIX_AIOCB_Proactor (max_aio_operations,
                               ACE_POSIX_Proactor::PROACTOR_SIG)
{
  // Set up the mask used to block while waiting for SIGRTMIN. Add it
  // to this thread's signal mask and set the process signal action to
  // pass signal information when requested.

  // Clear the signal set.
  ACE_OS::sigemptyset (&this->RT_completion_signals_);

  // Add the signal number to the signal set.
  if (ACE_OS::sigaddset (&this->RT_completion_signals_, ACE_SIGRTMIN) == -1)
    {
      ACELIB_ERROR ((LM_ERROR, ACE_TEXT ("ACE_POSIX_SIG_Proactor: %p\n"),
                     ACE_TEXT ("sigaddset")));
    }
  this->block_signals ();
  // Set up the signal action for SIGRTMIN.
  this->setup_signal_handler (ACE_SIGRTMIN);

  // we do not have to create notify manager
  // but we should start pseudo-asynchronous accept task
  // one per all future acceptors

  this->get_asynch_pseudo_task().start ();
  return;
}

ACE_POSIX_SIG_Proactor::ACE_POSIX_SIG_Proactor (sigset_t const signal_set,
                                                size_t max_aio_operations)
  :  ACE_POSIX_AIOCB_Proactor (max_aio_operations,
                               ACE_POSIX_Proactor::PROACTOR_SIG)
{
  // Keep the signal set with the Proactor, mask its signals, and set
  // up the process signal actions.

  // Empty the signal set first.
  if (sigemptyset (&this->RT_completion_signals_) == -1)
    {
      ACELIB_ERROR ((LM_ERROR,
                     ACE_TEXT("Error:(%P | %t):%p\n"),
                     ACE_TEXT("sigemptyset failed")));
    }

  // For each signal number present in the <signal_set>, add it to
  // the signal set we use, and also set up its process signal action
  // to allow signal info to be passed into sigwait/sigtimedwait.
  int member {};
  for (int si = ACE_SIGRTMIN; si <= ACE_SIGRTMAX; ++si)
    {
      member = sigismember (&signal_set,
                            si);
      if (member == -1)
        {
          ACELIB_ERROR ((LM_ERROR,
                         ACE_TEXT("%N:%l:(%P | %t)::%p\n"),
                         ACE_TEXT("ACE_POSIX_SIG_Proactor::ACE_POSIX_SIG_Proactor:")
                         ACE_TEXT("sigismember failed")));
        }
      else if (member == 1)
        {
          sigaddset (&this->RT_completion_signals_, si);
          this->setup_signal_handler (si);
        }
    }

  // Mask all the signals.
  this->block_signals ();

  // we do not have to create notify manager
  // but we should start pseudo-asynchronous accept task
  // one per all future acceptors

  this->get_asynch_pseudo_task().start ();
  return;
}

ACE_POSIX_SIG_Proactor::~ACE_POSIX_SIG_Proactor ()
{
  this->close ();

  // @@ Enable the masked signals again.
}

ACE_POSIX_Proactor::Proactor_Type
ACE_POSIX_SIG_Proactor::get_impl_type ()
{
  return PROACTOR_SIG;
}

int
ACE_POSIX_SIG_Proactor::handle_events (ACE_Time_Value &wait_time)
{
  // Decrement <wait_time> with the amount of time spent in the method
  ACE_Countdown_Time const countdown (std::addressof (wait_time));
  return this->handle_events_i (std::addressof (wait_time));
}

int
ACE_POSIX_SIG_Proactor::handle_events ()
{
  return this->handle_events_i (nullptr);
}

int
ACE_POSIX_SIG_Proactor::notify_completion (int sig_num)
{
  // Get this process id.
  pid_t const pid = ACE_OS::getpid ();
  if (pid == (pid_t) -1)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                           ACE_TEXT("Error:%N:%l(%P | %t):%p"),
                           ACE_TEXT("<getpid> failed")),
                           -1);
    }

  // Set the signal information.
  sigval value {};
#if defined (ACE_HAS_SIGVAL_SIGVAL_INT)
  value.sigval_int = -1;
#else
  value.sival_int = -1;
#endif /* ACE_HAS_SIGVAL_SIGVAL_INT */

  // Queue the signal.
  if (sigqueue (pid, sig_num, value) == 0)
    {
      return 0;
    }

  if (errno != EAGAIN)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                            ACE_TEXT("Error:%N:%l:(%P | %t):%p\n"),
                            ACE_TEXT("<sigqueue> failed")),
                            -1);
    }
  return -1;
}

ACE_Asynch_Result_Impl *
ACE_POSIX_SIG_Proactor::create_asynch_timer
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   void const *act,
   ACE_Time_Value const &tv,
   ACE_HANDLE event,
   int priority,
   int signal_number)
{
  int is_member {};

  // Fix the signal number.
  if (signal_number == -1)
    {
      int si;
      for (si = ACE_SIGRTMAX;
           (is_member == 0) && (si >= ACE_SIGRTMIN);
           --si)
        {
          is_member = sigismember (&this->RT_completion_signals_,
                                   si);
          if (is_member == -1)
            {
              ACELIB_ERROR_RETURN ((LM_ERROR,
                                    "%N:%l:(%P | %t)::%s\n",
                                    "ACE_POSIX_SIG_Proactor::create_asynch_timer:"
                                    "sigismember failed"),
                                   0);
            }
        }

      if (is_member == 0)
        {
          ACELIB_ERROR_RETURN ((LM_ERROR,
                                "Error:%N:%l:(%P | %t)::%s\n",
                                "ACE_POSIX_SIG_Proactor::ACE_POSIX_SIG_Proactor:"
                                "Signal mask set empty"),
                               0);
        }
      else
        {
        // + 1 to nullify loop increment.
        signal_number = si + 1;
    }
    }

  ACE_Asynch_Result_Impl *implementation;
  ACE_NEW_RETURN (implementation,
                  ACE_POSIX_Asynch_Timer (handler_proxy,
                                          act,
                                          tv,
                                          event,
                                          priority,
                                          signal_number),
                  nullptr);
  return implementation;
}

#if 0
static void
sig_handler (int sig_num, siginfo_t *, ucontext_t *)
{
  // Should never be called
  ACELIB_DEBUG ((LM_DEBUG,
              "%N:%l:(%P | %t)::sig_handler received signal: %d\n",
               sig_num));
}
#endif /*if 0*/

int
ACE_POSIX_SIG_Proactor::setup_signal_handler (int signal_number) const
{
  // Set up the specified signal so that signal information will be
  // passed to sigwaitinfo/sigtimedwait. Don't change the default
  // signal handler - having a handler and waiting for the signal can
  // produce undefined behavior.

  // But can not use SIG_DFL
  // With SIG_DFL after delivering the first signal
  // SIG_DFL handler resets  SA_SIGINFO flags
  // and we will lose all information sig_info
  // At least all SunOS have such behavior
#if 0
  struct sigaction reaction;
  sigemptyset (&reaction.sa_mask);   // Nothing else to mask.
  reaction.sa_flags = SA_SIGINFO;    // Realtime flag.
  reaction.sa_sigaction = ACE_SIGNAL_C_FUNC (sig_handler); // (SIG_DFL);
  int sigaction_return = ACE_OS::sigaction (signal_number, &reaction, 0);
  if (sigaction_return == -1)
    ACELIB_ERROR_RETURN ((LM_ERROR,
                       ACE_TEXT("Error:%p\n"),
                       ACE_TEXT("Proactor couldnt do sigaction for the RT SIGNAL")),
                      -1);
#else
  ACE_UNUSED_ARG(signal_number);
#endif
  return 0;
}

int
ACE_POSIX_SIG_Proactor::block_signals () const
{
  return ACE_OS::pthread_sigmask (SIG_BLOCK, &this->RT_completion_signals_, nullptr);
}

ssize_t
ACE_POSIX_SIG_Proactor::allocate_aio_slot (ACE_POSIX_Asynch_Result *result)
{
  size_t i {};

  //try to find free slot as usual, starting from 0
  for (i = 0; i < this->aiocb_list_max_size_; ++i)
    {
    if (result_list_[i] == nullptr)
      {
        break;
      }
    }

  if (i >= this->aiocb_list_max_size_)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                           "%N:%l:(%P | %t)::\n"
                           "ACE_POSIX_SIG_Proactor::allocate_aio_slot "
                           "internal Proactor error 1\n"),
                           -1);
    }

  // setup OS notification methods for this aio
  // store index!!, not pointer in signal info
  result->aio_sigevent.sigev_notify = SIGEV_SIGNAL;
  result->aio_sigevent.sigev_signo = result->signal_number ();
#if defined (ACE_HAS_SIGVAL_SIGVAL_INT)
  result->aio_sigevent.sigev_value.sigval_int = static_cast<int> (i);
#else
  result->aio_sigevent.sigev_value.sival_int = static_cast<int> (i);
#endif /* ACE_HAS_SIGVAL_SIGVAL_INT */

  return static_cast<ssize_t> (i);
}

int
ACE_POSIX_SIG_Proactor::handle_events_i (ACE_Time_Value const *timeout)
{
  int result_sigwait {};
  siginfo_t sig_info;

  do
    {
      // Wait for the signals.
      if (timeout == nullptr)
        {
          result_sigwait = ACE_OS::sigwaitinfo (&this->RT_completion_signals_,
                                                &sig_info);
        }
      else
        {
          result_sigwait = ACE_OS::sigtimedwait (&this->RT_completion_signals_,
                                                 &sig_info,
                                                 timeout);
          if (result_sigwait == -1 && errno == EAGAIN)
            {
              return 0;
            }
        }
    }
  while (result_sigwait == -1 && errno == EINTR);

  if (result_sigwait == -1)  // Not a timeout, not EINTR: tell caller of error
    {
    return -1;
    }

  // Decide what to do. We always check the completion queue since it's an
  // easy, quick check. What is decided here is whether to check for
  // I/O completions and, if so, how completely to scan.
  int flg_aio {};           // 1 if AIO Completion possible

  size_t index {};          // start index to scan aiocb list
  size_t count = 1;          // max number of aiocbs to scan
  int error_status {};
  size_t transfer_count {};

  if (sig_info.si_code == SI_ASYNCIO)
    {
      flg_aio = 1;  // AIO signal received
      // define index to start
      // nothing will happen if it contains garbage
#if defined (ACE_HAS_SIGVAL_SIGVAL_INT)
      index = static_cast<size_t> (sig_info.si_value.sigval_int);
#else
      index = static_cast<size_t> (sig_info.si_value.sival_int);
#endif /* ACE_HAS_SIGVAL_SIGVAL_INT */
    }
  else if (sig_info.si_code != SI_QUEUE)
    {
      // Unknown signal code.
      // may some other third-party libraries could send it
      // or message queue could also generate it !
      // So print the message and check our completions
      ACELIB_ERROR ((LM_DEBUG,
                  ACE_TEXT ("%N:%l:(%P | %t): ")
                  ACE_TEXT ("ACE_POSIX_SIG_Proactor::handle_events: ")
                  ACE_TEXT ("Unexpected signal code (%d) returned ")
                  ACE_TEXT ("from sigwait; expecting %d\n"),
                  result_sigwait, sig_info.si_code));
      flg_aio = 1;
    }

  int ret_aio {};
  int ret_que {};

  if (flg_aio)
    {
    for (;; ++ret_aio)
      {
          ACE_POSIX_Asynch_Result *asynch_result = find_completed_aio (error_status, transfer_count, index, count);

        if (asynch_result == nullptr)
          {
            break;
          }

          // Call the application code.
        this->application_specific_code (asynch_result,
                                         transfer_count,
                                         nullptr,             // No completion key.
                                         error_status); // Error
      }
    }

  // process post_completed results
  ret_que = this->process_result_queue ();

  // Uncomment this  if you want to test
  // and research the behavior of you system
#if 0
  ACELIB_DEBUG ((LM_DEBUG,
              "(%t) NumAIO=%d NumQueue=%d\n",
              ret_aio, ret_que));
#endif

  return ret_aio + ret_que > 0 ? 1 : 0;
}

#endif /* ACE_HAS_POSIX_REALTIME_SIGNALS */

ACE_POSIX_Asynch_Timer::ACE_POSIX_Asynch_Timer
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   void const *act,
   ACE_Time_Value const &tv,
   ACE_HANDLE event,
   int priority,
   int signal_number)
  : ACE_POSIX_Asynch_Result
     (handler_proxy, act, event, 0, 0, priority, signal_number),
    time_ (tv)
{
}

void
ACE_POSIX_Asynch_Timer::complete (size_t       /* bytes_transferred */,
                                  int          /* success */,
                                  void const * /* completion_key */,
                                  u_long       /* error */)
{
  ACE_Handler *handler = this->handler_proxy_.get ()->handler ();
  if (handler != nullptr)
    {
      handler->handle_time_out (this->time_, this->act ());
    }
}

ACE_POSIX_Wakeup_Completion::ACE_POSIX_Wakeup_Completion
  (ACE_Handler::Proxy_Ptr const &handler_proxy,
   void const *act,
   ACE_HANDLE event,
   int priority,
   int signal_number)
  : ACE_Asynch_Result_Impl (),
    ACE_POSIX_Asynch_Result (handler_proxy,
                             act,
                             event,
                             0,
                             0,
                             priority,
                             signal_number)
{
}

ACE_POSIX_Wakeup_Completion::~ACE_POSIX_Wakeup_Completion () = default;

void
ACE_POSIX_Wakeup_Completion::complete (size_t       /* bytes_transferred */,
                                       int          /* success */,
                                       void const * /* completion_key */,
                                       u_long       /*  error */)
{
  ACE_Handler *handler = this->handler_proxy_.get ()->handler ();
  if (handler != nullptr)
    {
      handler->handle_wakeup ();
    }
}

ACE_END_VERSIONED_NAMESPACE_DECL

#endif /* ACE_HAS_AIO_CALLS */
