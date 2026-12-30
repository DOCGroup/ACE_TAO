#include "tao/DynamicInterface/DII_Reply_Dispatcher.h"
#include "tao/DynamicInterface/Request.h"
#include "tao/debug.h"
#include "tao/ORB_Core.h"
#include "tao/Pluggable_Messaging_Utils.h"
#include "tao/SystemException.h"
#include "tao/ORB_Constants.h"
#include "tao/Transport.h"
#include "tao/Transport_Mux_Strategy.h"
#include "tao/Messaging/Asynch_Timeout_Handler.h"
#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_DII_Deferred_Reply_Dispatcher::TAO_DII_Deferred_Reply_Dispatcher (
    CORBA::Request_ptr req,
    CORBA::ULong attempt,
    TAO_ORB_Core *orb_core)
  : TAO_Asynch_Reply_Dispatcher_Base (orb_core)
  , req_ (CORBA::Request::_duplicate (req))
  , attempt_ (attempt)
{
}

TAO_DII_Deferred_Reply_Dispatcher::~TAO_DII_Deferred_Reply_Dispatcher ()
{
  // The timer may still be scheduled when the reply never got
  // dispatched.
  this->cancel_timer (true);
}

TAO_Asynch_Timeout_Handler *
TAO_DII_Deferred_Reply_Dispatcher::take_timer (bool completed)
{
  ACE_GUARD_RETURN (TAO_SYNCH_MUTEX,
                    ace_mon,
                    this->timer_lock_,
                    nullptr);

  if (completed)
    {
      this->completed_ = true;
    }

  TAO_Asynch_Timeout_Handler * const handler = this->timeout_handler_;
  this->timeout_handler_ = nullptr;
  return handler;
}

void
TAO_DII_Deferred_Reply_Dispatcher::cancel_timer (bool completed)
{
  TAO_Asynch_Timeout_Handler * const handler = this->take_timer (completed);
  if (handler != nullptr)
    {
      handler->cancel ();
      handler->remove_reference ();
    }
}

void
TAO_DII_Deferred_Reply_Dispatcher::idle_after_reply ()
{
  // The deferred invocation doesn't handle the reply itself, so it
  // can't make the transport idle. Do that here in case f.i. the
  // Exclusive TMS left the transport busy after the send.
  if (this->transport_ != nullptr)
    {
      this->transport_->tms ()->idle_after_reply ();
    }
}

void
TAO_DII_Deferred_Reply_Dispatcher::abandon ()
{
  if (this->try_dispatch_reply ())
    {
      this->cancel_timer (true);
    }
}

void
TAO_DII_Deferred_Reply_Dispatcher::complete_locally (
  CORBA::SystemException const &ex)
{
  // Each binding holds a reference that its single callback releases,
  // also when the reply was already dispatched or the dispatcher has
  // been abandoned.
  if (!this->try_dispatch_reply ())
    {
      this->intrusive_remove_ref (this);
      return;
    }

  this->cancel_timer (true);

  this->req_->handle_exception (ex, this->attempt_);

  // This was dynamically allocated. Now the job is done.
  this->intrusive_remove_ref (this);
}

// Dispatch the reply.
int
TAO_DII_Deferred_Reply_Dispatcher::dispatch_reply (
    TAO_Pluggable_Reply_Params &params)
{
  // Only the callback that wins the dispatch may touch the timer, a
  // concurrent timeout releases it itself. A losing callback still
  // releases the reference of its binding.
  if (!this->try_dispatch_reply ())
    {
      this->intrusive_remove_ref (this);
      return 0;
    }

  this->cancel_timer (true);

  this->idle_after_reply ();

  if (params.input_cdr_ == nullptr)
    {
      this->req_->handle_exception (
        CORBA::MARSHAL (0, CORBA::COMPLETED_MAYBE),
        this->attempt_);

      this->intrusive_remove_ref (this);
      return -1;
    }

  this->reply_status_ = params.reply_status ();
  this->locate_reply_status_ = params.locate_reply_status ();

  // Transfer the <params.input_cdr_>'s content to this->reply_cdr_
  ACE_Data_Block * const db = this->reply_cdr_.clone_from (*params.input_cdr_);

  if (db == nullptr)
    {
      if (TAO_debug_level > 2)
        {
          TAOLIB_ERROR ((
            LM_ERROR,
            "TAO (%P|%t) - DII_Deferred_Reply_Dispatcher::dispatch_reply "
            "clone_from failed\n"));
        }

      this->req_->handle_exception (
        CORBA::NO_MEMORY (0, CORBA::COMPLETED_MAYBE),
        this->attempt_);

      this->intrusive_remove_ref (this);
      return -1;
    }

  // See whether we need to delete the data block by checking the
  // flags. We cannot be happy that we initially allocated the
  // datablocks of the stack. If this method is called twice, as is in
  // some cases where the same invocation object is used to make two
  // invocations like forwarding, the release becomes essential.
  if (ACE_BIT_DISABLED (db->flags (), ACE_Message_Block::DONT_DELETE))
    {
      db->release ();
    }

  // Steal the buffer, that way we don't do any unnecessary copies of
  // this data.
  CORBA::ULong const max = params.svc_ctx_.maximum ();
  CORBA::ULong const len = params.svc_ctx_.length ();
  IOP::ServiceContext* const context_list = params.svc_ctx_.get_buffer (true);
  this->reply_service_info_.replace (max, len, context_list, true);

  if (TAO_debug_level >= 4)
    {
      TAOLIB_DEBUG ((LM_DEBUG,
                     ACE_TEXT ("TAO (%P|%t) - DII_Deferred_Reply_Dispatcher::dispatch_reply, id [%d]\n"),
                     params.request_id_));
    }

  try
    {
      // Call the Request back and send the reply data.
      this->req_->handle_response (this->reply_cdr_,
                                   this->reply_status_,
                                   this->attempt_);
    }
  catch (const ::CORBA::Exception& ex)
    {
      if (TAO_debug_level >= 4)
        {
          ex._tao_print_exception ("DII_Deferred_Reply_Dispatcher::dispatch_reply, exception during reply handler");
        }
    }

  // This was dynamically allocated. Now the job is done.
  this->intrusive_remove_ref (this);

  return 1;
}

void
TAO_DII_Deferred_Reply_Dispatcher::connection_closed ()
{
  this->complete_locally (CORBA::COMM_FAILURE (0, CORBA::COMPLETED_MAYBE));
}

void
TAO_DII_Deferred_Reply_Dispatcher::reply_timed_out ()
{
  if (!this->try_dispatch_reply ())
    {
      // The reactor already dropped its reference on the fired timer,
      // release ours and the reference of the binding.
      TAO_Asynch_Timeout_Handler * const handler = this->take_timer (true);
      if (handler != nullptr)
        {
          handler->remove_reference ();
        }
      this->intrusive_remove_ref (this);
      return;
    }

  // The reactor already dropped its reference on the fired timer, we
  // only have to release ours.
  TAO_Asynch_Timeout_Handler * const handler = this->take_timer (true);
  if (handler != nullptr)
    {
      handler->remove_reference ();
    }

  this->idle_after_reply ();

  this->req_->handle_exception (
    CORBA::TIMEOUT (
      CORBA::SystemException::_tao_minor_code (
        TAO_TIMEOUT_RECV_MINOR_CODE,
        ETIME),
      CORBA::COMPLETED_MAYBE),
    this->attempt_);

  this->intrusive_remove_ref (this);
}

long
TAO_DII_Deferred_Reply_Dispatcher::schedule_timer (
    CORBA::ULong request_id,
    ACE_Time_Value const &max_wait_time)
{
  if (this->transport_ == nullptr)
    {
      return -1;
    }

  // Only one timer is armed for a request.
  this->cancel_timer (false);

  TAO_Asynch_Timeout_Handler *handler = nullptr;
  ACE_NEW_RETURN (handler,
                  TAO_Asynch_Timeout_Handler (
                    this->transport_->orb_core ()->reactor ()),
                  -1);

  // Don't hold timer_lock_ while calling into the reactor, the timer
  // can fire and be dispatched by another thread right away.
  long const result = handler->schedule_timer (this->transport_->tms (),
                                               request_id,
                                               max_wait_time);
  if (result == -1)
    {
      // Not scheduled, so only our own reference has to be released.
      handler->remove_reference ();
      return -1;
    }

  {
    ACE_GUARD_RETURN (TAO_SYNCH_MUTEX,
                      ace_mon,
                      this->timer_lock_,
                      -1);

    if (!this->completed_)
      {
        this->timeout_handler_ = handler;
        return result;
      }
  }

  // The reply got dispatched, or the timer already fired, before we
  // could store the handler.
  handler->cancel ();
  handler->remove_reference ();
  return result;
}

TAO_DII_Asynch_Reply_Dispatcher::TAO_DII_Asynch_Reply_Dispatcher (
    Messaging::ReplyHandler_ptr const callback,
    TAO_ORB_Core *orb_core)
  : TAO_Asynch_Reply_Dispatcher_Base (orb_core),
    db_ (sizeof buf_,
         ACE_Message_Block::MB_DATA,
         this->buf_,
         orb_core->input_cdr_buffer_allocator (),
         orb_core->locking_strategy (),
         ACE_Message_Block::DONT_DELETE,
         orb_core->input_cdr_dblock_allocator ()),
    reply_cdr_ (std::addressof (db_),
                ACE_Message_Block::DONT_DELETE,
                TAO_ENCAP_BYTE_ORDER,
                TAO_DEF_GIOP_MAJOR,
                TAO_DEF_GIOP_MINOR,
                orb_core),
    callback_ (callback)
{
}

TAO_DII_Asynch_Reply_Dispatcher::~TAO_DII_Asynch_Reply_Dispatcher ()
{
  // this was handed to us by the caller.
  CORBA::release(callback_);
}

int
TAO_DII_Asynch_Reply_Dispatcher::dispatch_reply (
    TAO_Pluggable_Reply_Params &params)
{
  // With Asynch requests the invocation handler can't call
  // idle_after_reply () since it does not handle the reply. So we have
  // to do that here in case f.i. the Exclusive TMS left the transport
  // busy after the send.
  if (this->transport_ != nullptr)
    {
      this->transport_->tms ()->idle_after_reply ();
    }

  this->reply_status_ = params.reply_status ();
  this->locate_reply_status_ = params.locate_reply_status ();

  // Transfer the <params.input_cdr_>'s content to this->reply_cdr_
  ACE_Data_Block * const db = this->reply_cdr_.clone_from (*params.input_cdr_);

  // See whether we need to delete the data block by checking the
  // flags. We cannot be happy that we initally allocated the
  // datablocks of the stack. If this method is called twice, as is in
  // some cases where the same invocation object is used to make two
  // invocations like forwarding, the release becomes essential.
  if (ACE_BIT_DISABLED (db->flags (), ACE_Message_Block::DONT_DELETE))
    {
      db->release ();
    }

  // Steal the buffer, that way we don't do any unnecessary copies of
  // this data.
  CORBA::ULong const max = params.svc_ctx_.maximum ();
  CORBA::ULong const len = params.svc_ctx_.length ();
  IOP::ServiceContext* const context_list = params.svc_ctx_.get_buffer (true);
  this->reply_service_info_.replace (max, len, context_list, true);

  if (TAO_debug_level >= 4)
    {
      TAOLIB_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("TAO (%P|%t) - TAO_DII_Asynch_Reply_Dispatcher::dispatch_reply: status = %d\n"),
                  this->reply_status_));
    }

  try
    {
      // Call the handler with the reply data.
      CORBA::Request::_tao_reply_stub (this->reply_cdr_,
                                       this->callback_,
                                       this->reply_status_);
    }
  catch (CORBA::Exception const & ex)
    {
      if (TAO_debug_level >= 4)
        {
          ex._tao_print_exception ("TAO_DII_Asynch_Reply_Dispatcher::dispatch_reply, exception during reply handler");
        }
    }
  // This was dynamically allocated. Now the job is done.
  this->intrusive_remove_ref (this);

  return 1;
}

void
TAO_DII_Asynch_Reply_Dispatcher::connection_closed ()
{
  try
    {
      // Generate a fake exception....
      CORBA::COMM_FAILURE const comm_failure (0, CORBA::COMPLETED_MAYBE);

      TAO_OutputCDR out_cdr;

      comm_failure._tao_encode (out_cdr);

      // Turn into an output CDR
      TAO_InputCDR const cdr (out_cdr);
      CORBA::Request::_tao_reply_stub (
          this->reply_cdr_,
          this->callback_,
          GIOP::SYSTEM_EXCEPTION);
    }
  catch (CORBA::Exception const & ex)
    {
      if (TAO_debug_level >= 4)
        {
          ex._tao_print_exception ("DII_Asynch_Reply_Dispacher::connection_closed");
        }
    }

  this->intrusive_remove_ref (this);
}
TAO_END_VERSIONED_NAMESPACE_DECL
