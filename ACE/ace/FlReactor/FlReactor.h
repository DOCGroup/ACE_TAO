/* -*- C++ -*- */

//=============================================================================
/**
 *  @file   FlReactor.h
 *
 *  @author Carlos O'Ryan <coryan@cs.wustl.edu>
 *  @author Based in part in the ACE_XtReactor implementation by
 *  @author Eric C. Newton's <ecn@clark.net>
 *  @author Kirill Rybaltchenko <Kirill.Rybaltchenko@cern.ch>
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */
//=============================================================================


#ifndef ACE_FLREACTOR_H
#define ACE_FLREACTOR_H
#include /**/ "ace/pre.h"

#include /**/ "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/FlReactor/ACE_FlReactor_export.h"
#include "ace/Select_Reactor.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_FlReactor
 *
 * @brief A Reactor implementation that uses the Fast-Light (FL) toolkit
 * for event demultiplexing.  This will let us integrate the FL
 * toolkit with ACE and/or TAO.
 *
 * As many other GUI toolkits FL supports a minimal set of
 * callbacks to handle event demultiplexing, namely simple methods
 * to add file descriptors to the event demuxing set or timeout
 * events.  This class adapts this simple mechanisms so they are
 * compatible with ACE's Reactor.
 *
 * @note Construct, run, and close this reactor on the FLTK event-loop thread.
 * Register and remove handlers, change masks (including schedule_wakeup(),
 * cancel_wakeup(), suspend and resume), and manage timers on that thread.
 * These operations modify FLTK's callback tables. Worker threads can use
 * notify() with an enabled notification pipe and perform the change in
 * the notified handler on the FLTK thread.
 */
class ACE_FlReactor_Export ACE_FlReactor : public ACE_Select_Reactor
{
public:
  ACE_FlReactor (size_t size = DEFAULT_SIZE,
                 bool restart = false,
                 ACE_Sig_Handler * = 0);
  virtual ~ACE_FlReactor ();
  int close () override;

  // = Timer operations.
  virtual long schedule_timer (ACE_Event_Handler *event_handler,
                               const void *arg,
                               const ACE_Time_Value &delay,
                               const ACE_Time_Value &interval);
  virtual int reset_timer_interval (long timer_id,
                                    const ACE_Time_Value &interval);
  virtual int cancel_timer (ACE_Event_Handler *handler,
                            int dont_call_handle_close = 1);
  virtual int cancel_timer (long timer_id,
                            const void **arg = 0,
                            int dont_call_handle_close = 1);

protected:
  int bit_ops (ACE_HANDLE handle, ACE_Reactor_Mask mask,
               ACE_Select_Reactor_Handle_Set &sets, int ops) override;
  int suspend_i (ACE_HANDLE handle) override;
  int resume_i (ACE_HANDLE handle) override;

  int dispatch_timer_handlers (int &number_dispatched) override;

  /// Wait for events to occur.
  virtual int wait_for_multiple_events (ACE_Select_Reactor_Handle_Set &,
                                        ACE_Time_Value *);

private:
  // FLTK callbacks also run in nested GUI loops during an ACE wait.
  unsigned int wait_depth_ {};
  unsigned int callback_dispatches_ {};
  unsigned int wait_dispatches_ {};
  bool timeout_needs_rearm_ {};

  void remove_watches (ACE_Handle_Set &handles, ACE_Reactor_Mask mask);

  /// Replace the FLTK watch when the active read/write/exception interests change.
  void update_watch (ACE_HANDLE handle, ACE_Reactor_Mask previous, ACE_Reactor_Mask current);

  /// This method ensures there's an Fl timeout for the first timeout
  /// in the Reactor's Timer_Queue.
  void reset_timeout ();

  // = Integrate with the FL callback function mechanism.
  template <typename FD> static void fl_io_proc (FD fd, void*);
  static void fl_timeout_proc (void*);

  /// Deny access since member-wise won't work...
  ACE_FlReactor (const ACE_FlReactor &);
  ACE_FlReactor &operator = (const ACE_FlReactor &);
};

ACE_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* ACE_FLREACTOR_H */
