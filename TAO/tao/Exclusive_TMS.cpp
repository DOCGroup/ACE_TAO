#include "tao/Exclusive_TMS.h"
#include "tao/Reply_Dispatcher.h"
#include "tao/debug.h"
#include "tao/Transport.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_Exclusive_TMS::TAO_Exclusive_TMS (TAO_Transport *transport)
  : TAO_Transport_Mux_Strategy (transport),
    request_id_generator_ (0),
    request_id_ (0),
    rd_ (nullptr)
{
}

TAO_Exclusive_TMS::~TAO_Exclusive_TMS () = default;

// Generate and return an unique request id for the current
// invocation. We can actually return a predecided ULong, since we
// allow only one invocation over this connection at a time.
CORBA::ULong
TAO_Exclusive_TMS::request_id ()
{
  ++this->request_id_generator_;

  // if TAO_Transport::bidirectional_flag_
  //  ==  1 --> originating side
  //  ==  0 --> other side
  //  == -1 --> no bi-directional connection was negotiated
  // The originating side must have an even request ID, and the other
  // side must have an odd request ID.  Make sure that is the case.
  int const bidir_flag =
    this->transport_->bidirectional_flag ();

  if ((bidir_flag == 1 && ACE_ODD (this->request_id_generator_))
       || (bidir_flag == 0 && ACE_EVEN (this->request_id_generator_)))
    {
      ++this->request_id_generator_;
    }

  if (TAO_debug_level > 4)
    {
      TAOLIB_DEBUG ((LM_DEBUG,
                     ACE_TEXT ("TAO (%P|%t) - Exclusive_TMS::request_id - [%d]\n"),
                     this->request_id_generator_));
    }

  return this->request_id_generator_;
}

// Bind the handler with the request id.
int
TAO_Exclusive_TMS::bind_dispatcher (CORBA::ULong request_id,
                                    ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> rd)
{
  ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon, this->lock_, -1);

  // An AMI request with a nil reply handler binds no dispatcher, no
  // reply will return the transport then.
  if (rd.get () != nullptr)
    {
      this->idle_state_.bind ();
    }
  else
    {
      this->idle_state_.unbind ();
    }

  this->request_id_ = request_id;
  this->rd_ = rd.get ();

  return 0;
}

bool
TAO_Exclusive_TMS::has_request ()
{
  ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon, this->lock_, false);

  return this->rd_.get () != nullptr;
}

ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher>
TAO_Exclusive_TMS::claim_dispatcher (CORBA::ULong request_id,
                                     char const *caller)
{
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> rd;

  ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon, this->lock_, rd);

  // Check the ids.
  if (!this->rd_ || this->request_id_ != request_id)
    {
      if (TAO_debug_level > 0)
        TAOLIB_DEBUG ((LM_DEBUG,
                    ACE_TEXT ("TAO (%P|%t) - Exclusive_TMS::%C - [%d] != [%d]\n"),
                    caller, this->request_id_, request_id));

      return rd;
    }

  // Take our own reference so the dispatcher can be called after
  // unlocking, only one of the reply, timeout and unbind paths gets
  // it.
  rd = this->rd_.get ();
  this->request_id_ = 0; // @@ What is a good value???
  this->rd_.release ();

  return rd;
}

int
TAO_Exclusive_TMS::unbind_dispatcher (CORBA::ULong request_id)
{
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> const rd =
    this->claim_dispatcher (request_id, "unbind_dispatcher");

  if (!rd)
    {
      return -1;
    }

  ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon, this->lock_, -1);
  this->idle_state_.unbind ();

  return 0;
}

int
TAO_Exclusive_TMS::dispatch_reply (TAO_Pluggable_Reply_Params &params)
{
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> const rd =
    this->claim_dispatcher (params.request_id_, "dispatch_reply");

  // The return value 0 informs the transport that the mux strategy
  // did not find the right reply handler.
  if (!rd)
    return 0;

  // Dispatch the reply.
  // Returns 1 on success, -1 on failure.
  return rd->dispatch_reply (params);
}

int
TAO_Exclusive_TMS::reply_timed_out (CORBA::ULong request_id)
{
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> const rd =
    this->claim_dispatcher (request_id, "reply_timed_out");

  // The return value 0 informs the transport that the mux strategy
  // did not find the right reply handler.
  if (!rd)
    return 0;

  rd->reply_timed_out ();

  return 0;
}

void
TAO_Exclusive_TMS::make_idle ()
{
  if (this->transport_ != nullptr)
    {
      // let WS know we're finished
      this->transport_->wait_strategy ()->finished_request ();

      (void) this->transport_->make_idle ();
    }
}

bool
TAO_Exclusive_TMS::idle_after_send ()
{
  // Without a bound reply dispatcher (possible in case of oneway
  // requests) or when the reply has already been handled, release the
  // transport now. Otherwise idle_after_reply() releases it.
  bool idle = false;
  {
    ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon, this->lock_, false);
    idle = this->idle_state_.send_done ();
  }

  if (idle)
    {
      this->make_idle ();
    }

  return idle;
}

bool
TAO_Exclusive_TMS::idle_after_reply ()
{
  // With asynchronous replies the reply can be handled before the
  // sender called idle_after_send(), the sender then releases the
  // transport.
  bool idle = false;
  {
    ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon, this->lock_, true);
    idle = this->idle_state_.reply_done ();
  }

  if (idle)
    {
      this->make_idle ();
    }

  // Irrespective of whether we are successful or not we need to
  // return true. If *this* class is not successful in idling the
  // transport no one can.
  return true;
}

void
TAO_Exclusive_TMS::connection_closed ()
{
  // Take the dispatcher, it can't receive a reply or timeout anymore.
  // Leaving it bound would keep the dispatcher, its transport and this
  // strategy alive.
  ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher> rd;
  {
    ACE_GUARD (TAO_SYNCH_MUTEX, ace_mon, this->lock_);
    rd = this->rd_.get ();
    this->request_id_ = 0;
    this->rd_.release ();
    this->idle_state_.unbind ();
  }

  if (rd)
    rd->connection_closed ();
}

TAO_END_VERSIONED_NAMESPACE_DECL
