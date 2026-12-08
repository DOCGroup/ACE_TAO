#include "ace/FlReactor/FlReactor.h"

#include /**/ <FL/Fl.H>
#include <cstdint>
#include <memory>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

namespace
{
  // FLTK identifies file descriptors by int, while ACE_HANDLE is a
  // pointer on Windows.
  int
  to_fl_fd (ACE_HANDLE handle)
  {
#if defined (ACE_WIN32)
    return ACE_Utils::truncate_cast<int> (reinterpret_cast<intptr_t> (handle));
#else
    return handle;
#endif /* ACE_WIN32 */
  }

  ACE_HANDLE
  from_fl_fd (int fd)
  {
#if defined (ACE_WIN32)
    return reinterpret_cast<ACE_HANDLE> (static_cast<intptr_t> (fd));
#else
    return fd;
#endif /* ACE_WIN32 */
  }
}

ACE_ALLOC_HOOK_DEFINE (ACE_FlReactor)

// Must be called with lock held
ACE_FlReactor::ACE_FlReactor (size_t size,
                              bool restart,
                              ACE_Sig_Handler *h)
  : ACE_Select_Reactor (size, restart, h)
{
  // When the ACE_Select_Reactor is constructed it creates the notify
  // pipe and registers it with the register_handler_i() method. The
  // FlReactor overloads this method BUT because the
  // register_handler_i occurs when constructing the base class
  // ACE_Select_Reactor, the ACE_Select_Reactor register_handler_i()
  // is called not the FlReactor register_handler_i().  This means
  // that the notify pipe is registered with the ACE_Select_Reactor
  // event handling code not the FlReactor and so notfications don't
  // work.  To get around this we simply close and re-opened the
  // notification handler in the constructor of the FlReactor.

#if defined (ACE_MT_SAFE) && (ACE_MT_SAFE != 0)
  this->notify_handler_->close ();
  this->notify_handler_->open (this, nullptr, false);
#endif /* ACE_MT_SAFE */
}

ACE_FlReactor::~ACE_FlReactor () = default;

// This is just the <wait_for_multiple_events> from ace/Reactor.cpp
// but we use the Fl functions to wait for an event, not <select>

int
ACE_FlReactor::wait_for_multiple_events (ACE_Select_Reactor_Handle_Set &handle_set,
                                         ACE_Time_Value *max_wait_time)
{
  ACE_TRACE ("ACE_FlReactor::wait_for_multiple_events");
  int nfound {};

  do
    {
      max_wait_time = this->timer_queue_->calculate_timeout (max_wait_time);

      int const width = this->wait_set_.select_width ();
      handle_set.rd_mask_ = this->wait_set_.rd_mask_;
      handle_set.wr_mask_ = this->wait_set_.wr_mask_;
      handle_set.ex_mask_ = this->wait_set_.ex_mask_;

      // Check to make sure our handle's are all usable.
      ACE_Select_Reactor_Handle_Set temp_set = handle_set;

      ACE_Time_Value const zero (ACE_Time_Value::zero);
      if (ACE_OS::select (width,
                          temp_set.rd_mask_,
                          temp_set.wr_mask_,
                          temp_set.ex_mask_,
                          std::addressof (zero)) == -1)
        {
          return -1; // Bad file arguments...
        }

      // Instead of waiting using <select>, just use the Fl mechanism
      // to wait for one or more events...

      // Wait for something to happen.
      double t {};
      if (max_wait_time != nullptr)
        {
          t = max_wait_time->sec () + max_wait_time->usec () / 1000000.0F;
        }

      while (t > 0)
        {
          t = Fl::wait (t);
        }

      // Reset the width, in case it changed during the upcalls.
      int const updated_width = this->wait_set_.select_width ();

      // Now actually read the result needed by the <Select_Reactor>
      // using <select>.
      nfound = ACE_OS::select (updated_width,
                               handle_set.rd_mask_,
                               handle_set.wr_mask_,
                               handle_set.ex_mask_,
                               std::addressof (zero));
    } while (nfound == -1 && this->handle_error () > 0);

  if (nfound > 0)
    {
#if !defined (ACE_WIN32)
      handle_set.rd_mask_.sync (this->handler_rep_.max_handlep1 ());
      handle_set.wr_mask_.sync (this->handler_rep_.max_handlep1 ());
      handle_set.ex_mask_.sync (this->handler_rep_.max_handlep1 ());
#endif /* ACE_WIN32 */
    }
  return nfound; // Timed out or input available
}

void
ACE_FlReactor::fl_io_proc (int const fd, void *const reactor)
{
  ACE_FlReactor *const self = static_cast<ACE_FlReactor *> (reactor);
  ACE_HANDLE const handle = from_fl_fd (fd);

  ACE_Time_Value const zero (ACE_Time_Value::zero);

  ACE_Select_Reactor_Handle_Set wait_set;

  // Deal with one file event.

  // - read which kind of event
  if (self->wait_set_.rd_mask_.is_set_checked (handle) == 1)
    {
      (void) wait_set.rd_mask_.set_bit_checked (handle);
    }
  if (self->wait_set_.wr_mask_.is_set_checked (handle) == 1)
    {
      (void) wait_set.wr_mask_.set_bit_checked (handle);
    }
  if (self->wait_set_.ex_mask_.is_set_checked (handle) == 1)
    {
      (void) wait_set.ex_mask_.set_bit_checked (handle);
    }

  ACE_Select_Reactor_Handle_Set dispatch_set;

  // - Use only that one file event (removes events for other files).
  if (ACE_OS::select (wait_set.select_width (),
                      wait_set.rd_mask_,
                      wait_set.wr_mask_,
                      wait_set.ex_mask_,
                      std::addressof (zero)) > 0)
    {
      if (wait_set.rd_mask_.is_set_checked (handle) == 1)
        {
          (void) dispatch_set.rd_mask_.set_bit_checked (handle);
        }
      if (wait_set.wr_mask_.is_set_checked (handle) == 1)
        {
          (void) dispatch_set.wr_mask_.set_bit_checked (handle);
        }
      if (wait_set.ex_mask_.is_set_checked (handle) == 1)
        {
          (void) dispatch_set.ex_mask_.set_bit_checked (handle);
        }

      self->dispatch (1, dispatch_set);
    }
}

void
ACE_FlReactor::fl_timeout_proc (void *const reactor)
{
  ACE_FlReactor *const self = static_cast<ACE_FlReactor *> (reactor);

  // Deal with any timer events
  ACE_Select_Reactor_Handle_Set handle_set;
  self->dispatch (0, handle_set);
  self->reset_timeout ();
}

int
ACE_FlReactor::register_handler_i (ACE_HANDLE handle,
                                   ACE_Event_Handler *handler,
                                   ACE_Reactor_Mask mask)
{
  ACE_TRACE ("ACE_FlReactor::register_handler_i");

  if (ACE_Select_Reactor::register_handler_i (handle,
                                               handler,
                                               mask) == -1)
    {
      return -1;
    }

  int condition {};

  if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::READ_MASK))
    {
      ACE_SET_BITS (condition, FL_READ);
    }
  if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::WRITE_MASK))
    {
      ACE_SET_BITS (condition, FL_WRITE);
    }
  if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::EXCEPT_MASK))
    {
      ACE_SET_BITS (condition, FL_EXCEPT);
    }
  if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::ACCEPT_MASK))
    {
      ACE_SET_BITS (condition, FL_READ);
    }
  if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::CONNECT_MASK))
    {
      ACE_SET_BITS (condition, FL_WRITE); // connected, you may write
      ACE_SET_BITS (condition, FL_READ);  // connected, you have data/err
    }

  if (condition != 0)
    {
      Fl::add_fd (to_fl_fd (handle),
                  condition,
                  ACE_FlReactor::fl_io_proc,
                  this);
    }
  return 0;
}

int
ACE_FlReactor::register_handler_i (ACE_Handle_Set const &handles,
                                   ACE_Event_Handler *handler,
                                   ACE_Reactor_Mask mask)
{
  return ACE_Select_Reactor::register_handler_i (handles,
                                                 handler,
                                                 mask);
}

int
ACE_FlReactor::remove_handler_i (ACE_HANDLE handle,
                                 ACE_Reactor_Mask mask)
{
  ACE_TRACE ("ACE_FlReactor::remove_handler_i");

  // In the registration phase we registered first with
  // ACE_Select_Reactor and then with X.  Now we are now doing things
  // in reverse order.

  // First clean up the corresponding FL input handler.
  Fl::remove_fd (to_fl_fd (handle));

  // Now let the reactor do its work.
  return ACE_Select_Reactor::remove_handler_i (handle,
                                               mask);
}

int
ACE_FlReactor::remove_handler_i (ACE_Handle_Set const &handles,
                                 ACE_Reactor_Mask mask)
{
  return ACE_Select_Reactor::remove_handler_i (handles,
                                               mask);
}

// The following function ensures there's an Fl timeout for the first
// timeout in the Reactor's Timer_Queue.

void
ACE_FlReactor::reset_timeout ()
{
  ACE_Time_Value const *const max_wait_time =
    this->timer_queue_->calculate_timeout (nullptr);
  if (max_wait_time != nullptr)
    {
      float const timeout = max_wait_time->sec ()
        + max_wait_time->usec () / 1000000.0F;
      Fl::add_timeout (timeout,
                       ACE_FlReactor::fl_timeout_proc,
                       this);
    }
}

int
ACE_FlReactor::reset_timer_interval
  (long timer_id,
   ACE_Time_Value const &interval)
{
  ACE_TRACE ("ACE_FlReactor::reset_timer_interval");
  ACE_MT (ACE_GUARD_RETURN (ACE_Select_Reactor_Token, ace_mon, this->token_, -1));

  int const result =
    ACE_Select_Reactor::reset_timer_interval (timer_id,
                                              interval);

  if (result == -1)
    {
      return -1;
    }

  this->reset_timeout ();
  return result;
}

long
ACE_FlReactor::schedule_timer (ACE_Event_Handler *event_handler,
                               void const *arg,
                               ACE_Time_Value const &delay,
                               ACE_Time_Value const &interval)
{
  ACE_TRACE ("ACE_FlReactor::schedule_timer");
  ACE_MT (ACE_GUARD_RETURN (ACE_Select_Reactor_Token, ace_mon, this->token_, -1));

  long const result = ACE_Select_Reactor::schedule_timer (event_handler,
                                                         arg,
                                                         delay,
                                                         interval);
  if (result == -1)
    {
      return -1;
    }

  this->reset_timeout ();
  return result;
}

int
ACE_FlReactor::cancel_timer (ACE_Event_Handler *handler,
                             int dont_call_handle_close)
{
  ACE_TRACE ("ACE_FlReactor::cancel_timer");

  if (ACE_Select_Reactor::cancel_timer (handler,
                                        dont_call_handle_close) == -1)
    {
      return -1;
    }

  this->reset_timeout ();
  return 0;
}

int
ACE_FlReactor::cancel_timer (long timer_id,
                             void const **arg,
                             int dont_call_handle_close)
{
  ACE_TRACE ("ACE_FlReactor::cancel_timer");

  if (ACE_Select_Reactor::cancel_timer (timer_id,
                                        arg,
                                        dont_call_handle_close) == -1)
    {
      return -1;
    }

  this->reset_timeout ();
  return 0;
}

ACE_END_VERSIONED_NAMESPACE_DECL
