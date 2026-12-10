#include "ace/FlReactor/FlReactor.h"

#include /**/ <FL/Fl.H>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_ALLOC_HOOK_DEFINE (ACE_FlReactor)

namespace
{
  ACE_Reactor_Mask
  active_mask (ACE_Select_Reactor_Handle_Set const &set, ACE_HANDLE handle)
  {
    ACE_Reactor_Mask mask = ACE_Event_Handler::NULL_MASK;
    if (set.rd_mask_.is_set (handle))
      mask |= ACE_Event_Handler::READ_MASK;
    if (set.wr_mask_.is_set (handle))
      mask |= ACE_Event_Handler::WRITE_MASK;
    if (set.ex_mask_.is_set (handle))
      mask |= ACE_Event_Handler::EXCEPT_MASK;
    return mask;
  }

  int
  fl_events (ACE_Reactor_Mask mask)
  {
    int events {};
    if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::READ_MASK))
      events |= FL_READ;
    if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::WRITE_MASK))
      events |= FL_WRITE;
    if (ACE_BIT_ENABLED (mask, ACE_Event_Handler::EXCEPT_MASK))
      events |= FL_EXCEPT;
    return events;
  }
}

// Must be called with lock held
ACE_FlReactor::ACE_FlReactor (size_t size,
                              bool restart,
                              ACE_Sig_Handler *h)
  : ACE_Select_Reactor (size, restart, h)
{
  // The base constructor registers the notification pipe before virtual
  // calls can reach our bit_ops(). Install its existing read watch now.
  ACE_Handle_Set_Iterator iter (this->wait_set_.rd_mask_);
  for (ACE_HANDLE handle = iter (); handle != ACE_INVALID_HANDLE; handle = iter ())
    {
      this->update_watch (handle, 0, ACE_Event_Handler::READ_MASK);
    }
}

ACE_FlReactor::~ACE_FlReactor ()
{
  // Unbind while bit_ops() can still remove our FLTK callbacks.
  this->close ();
}

// This is just the <wait_for_multiple_events> from ace/Reactor.cpp
// but we use the Fl functions to wait for an event, not <select>

int
ACE_FlReactor::wait_for_multiple_events (ACE_Select_Reactor_Handle_Set &handle_set,
                                         ACE_Time_Value *max_wait_time)
{
  ACE_TRACE ("ACE_FlReactor::wait_for_multiple_events");
  int nfound;

  do
    {
      max_wait_time = this->timer_queue_->calculate_timeout (max_wait_time);

      int width = this->wait_set_.select_width ();
      handle_set.rd_mask_ = this->wait_set_.rd_mask_;
      handle_set.wr_mask_ = this->wait_set_.wr_mask_;
      handle_set.ex_mask_ = this->wait_set_.ex_mask_;

      // Check to make sure our handle's are all usable.
      ACE_Select_Reactor_Handle_Set temp_set = handle_set;

      ACE_Time_Value zero = ACE_Time_Value::zero;
      if (ACE_OS::select (width,
                          temp_set.rd_mask_,
                          temp_set.wr_mask_,
                          temp_set.ex_mask_,
                          &zero) == -1)
        return -1; // Bad file arguments...

      // FLTK uses 1e20 seconds for an indefinite wait. The no-argument
      // overload returns immediately when there are no windows.
      double const timeout = max_wait_time == nullptr ? 1e20 :
        max_wait_time->sec () + max_wait_time->usec () / 1000000.0;
      Fl::wait (timeout);

      // The upcalls may have registered or removed handles. Poll the
      // current interest set, so a removed (possibly closed) handle is
      // not passed to select() and a newly registered one is not missed.
      handle_set = this->wait_set_;
      width = handle_set.select_width ();

      // Now actually read the result needed by the <Select_Reactor>
      // using <select>.
      zero = ACE_Time_Value::zero;
      nfound = ACE_OS::select (width,
                               handle_set.rd_mask_,
                               handle_set.wr_mask_,
                               handle_set.ex_mask_,
                               &zero);
    } while (nfound == -1 && this->handle_error () > 0);

  if (nfound > 0)
    {
#if !defined (ACE_WIN32)
      handle_set.rd_mask_.sync (this->wait_set_.select_width ());
      handle_set.wr_mask_.sync (this->wait_set_.select_width ());
      handle_set.ex_mask_.sync (this->wait_set_.select_width ());
#endif /* ACE_WIN32 */
    }
  return nfound; // Timed out or input available
}

template <typename FD> void
ACE_FlReactor::fl_io_proc (FD fd, void* reactor)
{
  ACE_FlReactor *self = static_cast<ACE_FlReactor *> (reactor);
#if defined (ACE_WIN32)
  ACE_HANDLE const handle = reinterpret_cast<ACE_HANDLE> (static_cast<ACE_SOCKET> (fd));
#else
  ACE_HANDLE const handle = fd;
#endif

  // my copy isn't const.
  ACE_Time_Value zero = ACE_Time_Value::zero;

  ACE_Select_Reactor_Handle_Set wait_set;

  // Deal with one file event.

  // - read which kind of event
  if (self->wait_set_.rd_mask_.is_set (handle))
    wait_set.rd_mask_.set_bit (handle);
  if (self->wait_set_.wr_mask_.is_set (handle))
    wait_set.wr_mask_.set_bit (handle);
  if (self->wait_set_.ex_mask_.is_set (handle))
    wait_set.ex_mask_.set_bit (handle);

  int result = ACE_OS::select (wait_set.select_width (),
                               wait_set.rd_mask_,
                               wait_set.wr_mask_,
                               wait_set.ex_mask_, &zero);

  ACE_Select_Reactor_Handle_Set dispatch_set;

  // - Use only that one file event (removes events for other files).
  if (result > 0)
    {
      if (wait_set.rd_mask_.is_set (handle))
        dispatch_set.rd_mask_.set_bit (handle);
      if (wait_set.wr_mask_.is_set (handle))
        dispatch_set.wr_mask_.set_bit (handle);
      if (wait_set.ex_mask_.is_set (handle))
        dispatch_set.ex_mask_.set_bit (handle);

      self->dispatch (1, dispatch_set);
    }
}

void
ACE_FlReactor::fl_timeout_proc (void* reactor)
{
  ACE_FlReactor *self = static_cast<ACE_FlReactor *> (reactor);

  // Deal with any timer events
  ACE_Select_Reactor_Handle_Set handle_set;
  self->dispatch (0, handle_set);
  self->reset_timeout ();
}


void
ACE_FlReactor::update_watch (ACE_HANDLE handle, ACE_Reactor_Mask previous, ACE_Reactor_Mask current)
{
  if (previous == current)
    return;

#if defined (ACE_WIN32)
  ACE_SOCKET const fd = reinterpret_cast<ACE_SOCKET> (handle);
#else
  ACE_HANDLE const fd = handle;
#endif
  if (previous != 0)
    Fl::remove_fd (fd, fl_events (previous));
  if (current != 0)
    Fl::add_fd (fd, fl_events (current), ACE_FlReactor::fl_io_proc, this);
}

int
ACE_FlReactor::bit_ops (ACE_HANDLE handle, ACE_Reactor_Mask mask,
                        ACE_Select_Reactor_Handle_Set &sets, int ops)
{
  int const previous = ACE_Select_Reactor::bit_ops (handle, mask, sets, ops);
  if (previous != -1 && ops != ACE_Reactor::GET_MASK && &sets == &this->wait_set_)
    this->update_watch (handle, previous, active_mask (sets, handle));
  return previous;
}

int
ACE_FlReactor::suspend_i (ACE_HANDLE handle)
{
  if (this->handler_rep_.find (handle) == nullptr)
    return -1;

  ACE_Reactor_Mask const previous = active_mask (this->wait_set_, handle);
  int const result = ACE_Select_Reactor::suspend_i (handle);
  if (result == 0)
    this->update_watch (handle, previous, 0);
  return result;
}

int
ACE_FlReactor::resume_i (ACE_HANDLE handle)
{
  if (!this->is_suspended_i (handle))
    return ACE_Select_Reactor::resume_i (handle);

  int const result = ACE_Select_Reactor::resume_i (handle);
  if (result == 0)
    this->update_watch (handle, 0, active_mask (this->wait_set_, handle));
  return result;
}

// The following function ensures there's an Fl timeout for the first
// timeout in the Reactor's Timer_Queue.

void
ACE_FlReactor::reset_timeout ()
{
  ACE_Time_Value *max_wait_time =
    this->timer_queue_->calculate_timeout (0);

  if (max_wait_time != 0)
    {
      float t = max_wait_time->sec ()
        + max_wait_time->usec () / 1000000.0F;
      Fl::add_timeout (t,
                       ACE_FlReactor::fl_timeout_proc,
                       this);
    }
}

int
ACE_FlReactor::reset_timer_interval
  (long timer_id,
   const ACE_Time_Value &interval)
{
  ACE_TRACE ("ACE_FlReactor::reset_timer_interval");
  ACE_MT (ACE_GUARD_RETURN (ACE_Select_Reactor_Token, ace_mon, this->token_, -1));

  int const result =
    ACE_Select_Reactor::reset_timer_interval (timer_id,
                                              interval);

  if (result == -1)
    return -1;
  else
    {
      this->reset_timeout ();
      return result;
    }
}

long
ACE_FlReactor::schedule_timer (ACE_Event_Handler *event_handler,
                               const void *arg,
                const ACE_Time_Value &delay,
                               const ACE_Time_Value &interval)
{
  ACE_TRACE ("ACE_FlReactor::schedule_timer");
  ACE_MT (ACE_GUARD_RETURN (ACE_Select_Reactor_Token, ace_mon, this->token_, -1));

  long result = ACE_Select_Reactor::schedule_timer (event_handler,
                                                    arg,
                                                    delay,
                                                    interval);
  if (result == -1)
    return -1;
  else
    {
      this->reset_timeout ();
      return result;
    }
}

int
ACE_FlReactor::cancel_timer (ACE_Event_Handler *handler,
                             int dont_call_handle_close)
{
  ACE_TRACE ("ACE_FlReactor::cancel_timer");

  if (ACE_Select_Reactor::cancel_timer (handler,
                                        dont_call_handle_close) == -1)
    return -1;
  else
    {
      this->reset_timeout ();
      return 0;
    }
}

int
ACE_FlReactor::cancel_timer (long timer_id,
                             const void **arg,
                             int dont_call_handle_close)
{
  ACE_TRACE ("ACE_FlReactor::cancel_timer");

  if (ACE_Select_Reactor::cancel_timer (timer_id,
                                        arg,
                                        dont_call_handle_close) == -1)
    return -1;
  else
    {
      this->reset_timeout ();
      return 0;
    }
}

ACE_END_VERSIONED_NAMESPACE_DECL
