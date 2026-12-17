#include "ace/FlReactor/FlReactor.h"
#include "ace/Auto_IncDec_T.h"
#include "ace/Countdown_Time.h"

#include /**/ <FL/Fl.H>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_ALLOC_HOOK_DEFINE (ACE_FlReactor)

namespace
{
  void end_timer_poll (void *reactor);

  // An idle callback makes the native wait poll. If a modal loop keeps
  // running, remove the callback on its next iteration so it can sleep.
  void poll_after_timer (void *reactor)
  {
    Fl::add_timeout (0, end_timer_poll, reactor);
  }

  void end_timer_poll (void *reactor)
  {
    Fl::remove_idle (poll_after_timer, reactor);
    Fl::remove_timeout (end_timer_poll, reactor);
  }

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

int
ACE_FlReactor::close ()
{
  ACE_MT (ACE_GUARD_RETURN (ACE_Select_Reactor_Token, guard, this->token_, -1));
  int const result = ACE_Select_Reactor::close ();
  if (result == -1)
    return -1;

  // A scheduled wakeup need not have an entry in the handler repository.
  // Remove any interests left over after the registered handlers unbind.
  this->remove_watches (this->wait_set_.rd_mask_, ACE_Event_Handler::READ_MASK);
  this->remove_watches (this->wait_set_.wr_mask_, ACE_Event_Handler::WRITE_MASK);
  this->remove_watches (this->wait_set_.ex_mask_, ACE_Event_Handler::EXCEPT_MASK);
  Fl::remove_timeout (ACE_FlReactor::fl_timeout_proc, this);
  end_timer_poll (this);
  this->timeout_needs_rearm_ = false;
  return 0;
}

// This is just the <wait_for_multiple_events> from ace/Reactor.cpp
// but we use the Fl functions to wait for an event, not <select>

int
ACE_FlReactor::wait_for_multiple_events (ACE_Select_Reactor_Handle_Set &handle_set,
                                         ACE_Time_Value *max_wait_time)
{
  ACE_TRACE ("ACE_FlReactor::wait_for_multiple_events");
  // handle_events() updates the caller's timeout. Use a separate budget
  // here so interrupted waits retry only for the time still available.
  ACE_Time_Value remaining;
  if (max_wait_time != nullptr)
    remaining = *max_wait_time;
  ACE_Time_Value * const budget = max_wait_time == nullptr ? nullptr : &remaining;
  ACE_Countdown_Time countdown (budget);
  int nfound {};

  do
    {
      if (nfound == -1)
        {
          countdown.update ();
          if (budget != nullptr && remaining == ACE_Time_Value::zero)
            return 0;
        }
      if (this->timer_queue_ == nullptr)
        {
          errno = ESHUTDOWN;
          return -1;
        }
      ACE_Time_Value timer_timeout;
      ACE_Time_Value const *timeout = this->timer_queue_->calculate_timeout (budget, &timer_timeout);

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
        {
          nfound = -1;
          continue;
        }

      // FLTK uses 1e20 seconds for an indefinite wait. The no-argument
      // overload returns immediately when there are no windows.
      double const seconds = timeout == nullptr ? 1e20 :
        timeout->sec () + timeout->usec () / 1000000.0;
      {
        ACE_Auto_IncDec<unsigned int> waiting (this->wait_depth_);
        unsigned int const before = this->callback_dispatches_;
        double const result = Fl::wait (seconds);
        if (this->wait_depth_ == 1)
          end_timer_poll (this);
        if (this->timer_queue_ == nullptr)
          {
            errno = ESHUTDOWN;
            return -1;
          }
        if (this->callback_dispatches_ != before)
          {
            // The callbacks already dispatched the ready handles. An
            // additional poll could dispatch a level-triggered fd twice.
            this->wait_dispatches_ = this->callback_dispatches_ - before;
            return 0;
          }
        if (result < 0)
          {
            nfound = -1;
            continue;
          }
      }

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

      int const dispatched = self->dispatch (1, dispatch_set);
      if (dispatched > 0)
        self->callback_dispatches_ += dispatched;
    }
}

void
ACE_FlReactor::fl_timeout_proc (void* reactor)
{
  ACE_FlReactor *self = static_cast<ACE_FlReactor *> (reactor);

  self->timeout_needs_rearm_ = true;
  ACE_Select_Reactor_Handle_Set handle_set;
  int const dispatched = self->dispatch (0, handle_set);
  if (dispatched > 0)
    self->callback_dispatches_ += dispatched;

  // FLTK can run this callback before entering its native wait.
  if (self->wait_depth_ != 0 && !Fl::has_idle (poll_after_timer, self))
    Fl::add_idle (poll_after_timer, self);
}

int
ACE_FlReactor::dispatch_timer_handlers (int &number_dispatched)
{
  number_dispatched += this->wait_dispatches_;
  this->wait_dispatches_ = 0;
  int const previous = number_dispatched;
  int const result = ACE_Select_Reactor::dispatch_timer_handlers (number_dispatched);
  if (this->timeout_needs_rearm_ || number_dispatched != previous)
    this->reset_timeout ();
  return result;
}

void
ACE_FlReactor::remove_watches (ACE_Handle_Set &handles, ACE_Reactor_Mask mask)
{
  ACE_Handle_Set_Iterator iter (handles);
  for (ACE_HANDLE handle = iter (); handle != ACE_INVALID_HANDLE; handle = iter ())
    this->update_watch (handle, mask, 0);
  handles.reset ();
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
  Fl::remove_timeout (ACE_FlReactor::fl_timeout_proc, this);
  this->timeout_needs_rearm_ = false;
  if (this->timer_queue_ == nullptr)
    return;
  ACE_Time_Value *max_wait_time =
    this->timer_queue_->calculate_timeout (nullptr);

  if (max_wait_time != nullptr)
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
   ACE_Time_Value const &interval)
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
                               void const *arg,
                               ACE_Time_Value const &delay,
                               ACE_Time_Value const &interval)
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
    {
      return -1;
    }
  else
    {
      this->reset_timeout ();
      return 0;
    }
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
  else
    {
      this->reset_timeout ();
      return 0;
    }
}

ACE_END_VERSIONED_NAMESPACE_DECL
