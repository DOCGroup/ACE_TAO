#include "tao/DynamicInterface/Request.h"
#include "tao/DynamicInterface/DII_Invocation_Adapter.h"
#include "tao/DynamicInterface/DII_Arguments.h"
#include "tao/DynamicInterface/Context.h"
#include "tao/DynamicInterface/ExceptionList.h"
#include "tao/DynamicInterface/Unknown_User_Exception.h"

#if defined (TAO_HAS_AMI)
#include "tao/Messaging/Asynch_Invocation_Adapter.h"
#include "tao/DynamicInterface/DII_Reply_Handler.h"
#endif /* TAO_HAS_AMI */

#include "tao/AnyTypeCode/NVList.h"
#include "tao/Object.h"
#include "tao/SystemException.h"
#include "tao/ORB_Constants.h"
#include "tao/Pluggable_Messaging_Utils.h"
#include "tao/AnyTypeCode/Any_Unknown_IDL_Type.h"

#include "ace/Log_Msg.h"
#include "ace/OS_NS_string.h"

#if !defined (__ACE_INLINE__)
# include "tao/DynamicInterface/Request.inl"
#endif /* ! __ACE_INLINE__ */

#include <cstring>
#include <new>
#include <utility>
#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

// Reference counting for DII Request object.

CORBA::ULong
CORBA::Request::_incr_refcount ()
{
  return ++this->refcount_;
}

CORBA::ULong
CORBA::Request::_decr_refcount ()
{
  CORBA::ULong const new_count = --this->refcount_;

  if (new_count == 0)
  {
    delete this;
  }

  return new_count;
}

// DII Request class implementation
CORBA::Request::Request (CORBA::Object_ptr obj,
                         CORBA::ORB_ptr orb,
                         CORBA::Char const* op,
                         CORBA::NVList_ptr args,
                         CORBA::NamedValue_ptr result,
                         CORBA::Flags flags,
                         CORBA::ExceptionList_ptr exceptions)
  : target_ (CORBA::Object::_duplicate (obj)),
    orb_ (CORBA::ORB::_duplicate (orb)),
    opname_ (CORBA::string_dup (op)),
    args_ (CORBA::NVList::_duplicate (args)),
    result_ (CORBA::NamedValue::_duplicate (result)),
    flags_ (flags),
    // env_ (env),
    exceptions_ (CORBA::ExceptionList::_duplicate (exceptions))
{
  if (this->exceptions_.in () == nullptr)
    {
      CORBA::ExceptionList *tmp {};
      ACE_NEW (tmp,
               CORBA::ExceptionList);

      this->exceptions_ = tmp;
    }
}

CORBA::Request::Request (CORBA::Object_ptr obj,
                         CORBA::ORB_ptr orb,
                         CORBA::Char const* op)
  : target_ (CORBA::Object::_duplicate (obj)),
    orb_ (CORBA::ORB::_duplicate (orb)),
    opname_ (CORBA::string_dup (op)),
    flags_ (0)
    // env_ (env)
{
  CORBA::ExceptionList *tmp {};
  ACE_NEW (tmp,
           CORBA::ExceptionList);

  this->exceptions_ = tmp;

  ACE_NEW (this->args_,
           CORBA::NVList);

  ACE_NEW (this->result_,
           CORBA::NamedValue);
}

CORBA::Request::~Request ()
{
  ACE_ASSERT (refcount_ == 0);

  ::CORBA::release (this->target_);
  ::CORBA::string_free ((char*) this->opname_);
  this->opname_ = nullptr;
  ::CORBA::release (this->args_);
  ::CORBA::release (this->result_);
}

// The public DII interfaces:  normal and oneway calls.
//
// NOTE that using DII, programmers can get the special behaviour of
// discarding the response for normal calls.  This doesn't change the
// semantics of any OMG-IDL interface, it just streamlines control
// flow in some exotic situations.

void
CORBA::Request::invoke ()
{
  TAO::NamedValue_Argument _tao_retval (this->result_);

  TAO::NVList_Argument _tao_in_list (this->args_,
                                     this->lazy_evaluation_);

  TAO::Argument *_tao_arg_list [] = {
    std::addressof (_tao_retval),
    std::addressof (_tao_in_list)
  };

  TAO::DII_Invocation_Adapter _tao_call (
       this->target_,
       _tao_arg_list,
       sizeof( _tao_arg_list ) / sizeof( TAO::Argument* ),
       this->opname_,
       static_cast<CORBA::ULong> (std::strlen (this->opname_)),
       this->exceptions_.in (),
       this);

  // forward requested byte order
  _tao_call._tao_byte_order (this->_tao_byte_order ());

  _tao_call.invoke (nullptr, 0);

  // If we returned without an exception being thrown the response
  // (if any) is assumed to be received.
  {
    ACE_GUARD (TAO_SYNCH_MUTEX,
               ace_mon,
               this->lock_);

    // Outdated replies of an earlier deferred request mustn't change
    // the outcome anymore.
    ++this->deferred_attempt_;
    this->response_received_ = true;
    this->deferred_exception_.reset ();
    this->deferred_no_memory_ = false;
  }

  // If this request was created by a gateway, then result_
  // and/or args_ are shared by a CORBA::ServerRequest, whose
  // reply must be in the same byte order as the reply we are
  // handling here. So we set the member to be accessed later.
  this->byte_order_ = _tao_retval.byte_order ();
}

void
CORBA::Request::send_oneway ()
{
  TAO::NamedValue_Argument _tao_retval (this->result_);

  TAO::NVList_Argument _tao_in_list (this->args_,
                                     this->lazy_evaluation_);

  TAO::Argument *_tao_arg_list [] = {
    std::addressof (_tao_retval),
    std::addressof (_tao_in_list)
  };

  TAO::DII_Oneway_Invocation_Adapter _tao_call (
      this->target_,
      _tao_arg_list,
      sizeof( _tao_arg_list ) / sizeof( TAO::Argument* ),
      this->opname_,
      static_cast<CORBA::ULong> (std::strlen (this->opname_)),
      TAO::TAO_SYNCHRONOUS_INVOCATION);

  // forward requested byte order
  _tao_call._tao_byte_order (this->_tao_byte_order ());

  _tao_call.invoke (nullptr, 0);
}

void
CORBA::Request::send_deferred ()
{
  (void) this->start_deferred_attempt ();

  CORBA::Boolean const argument_flag = this->args_->count () ? true : false;

  TAO::NamedValue_Argument _tao_retval (this->result_);

  TAO::NVList_Argument _tao_in_list (this->args_,
                                     this->lazy_evaluation_);

  TAO::Argument *_tao_arg_list [] = {
    std::addressof (_tao_retval),
    std::addressof (_tao_in_list)
  };

  size_t number_args = 0;

  if (argument_flag)
    number_args = 2;
  else
    number_args = 1;

  TAO::DII_Deferred_Invocation_Adapter _tao_call (
      this->target_,
      _tao_arg_list,
      static_cast<int> (number_args),
      this->opname_,
      std::strlen (this->opname_),
      0,
      this->orb_->orb_core (),
      this);

  // forward requested byte order
  _tao_call._tao_byte_order (this->_tao_byte_order ());

  _tao_call.invoke (nullptr, 0);
}

#if defined (TAO_HAS_AMI)
void
CORBA::Request::sendc (CORBA::Object_ptr handler)
{
  TAO::NamedValue_Argument _tao_retval (this->result_);

  TAO::NVList_Argument _tao_in_list (this->args_,
                                     this->lazy_evaluation_);

  TAO::Argument *_tao_arg_list [] = {
    std::addressof (_tao_retval),
    std::addressof (_tao_in_list)
  };

  TAO::Asynch_Invocation_Adapter _tao_call (
       this->target_,
       _tao_arg_list,
       sizeof( _tao_arg_list ) / sizeof( TAO::Argument* ),
       const_cast<char *> (this->opname_),
       static_cast<CORBA::ULong> (std::strlen (this->opname_)),
       0); // collocation proxy broker

  // forward requested byte order
  _tao_call._tao_byte_order (this->_tao_byte_order ());

  _tao_call.invoke (dynamic_cast<Messaging::ReplyHandler_ptr>(handler),
                    &CORBA::Request::_tao_reply_stub);
}

void
CORBA::Request::_tao_reply_stub (TAO_InputCDR &_tao_in,
                                 Messaging::ReplyHandler_ptr rh,
                                 CORBA::ULong reply_status)
{
  // Retrieve Reply Handler object.
  TAO_DII_Reply_Handler* const reply_handler = dynamic_cast<TAO_DII_Reply_Handler*> (rh);

  // Exception handling
  switch (reply_status)
    {
    case TAO_AMI_REPLY_OK:
    case TAO_AMI_REPLY_NOT_OK:
      {
        reply_handler->handle_response(_tao_in);
        break;
      }
    case TAO_AMI_REPLY_USER_EXCEPTION:
    case TAO_AMI_REPLY_SYSTEM_EXCEPTION:
      {
        reply_handler->handle_excep (_tao_in, reply_status);
        break;
      }
    case TAO_AMI_REPLY_LOCATION_FORWARD:
    case TAO_AMI_REPLY_LOCATION_FORWARD_PERM:
      {
        reply_handler->handle_location_forward (_tao_in, reply_status);
        break;
      }
    }
}
#endif /* TAO_HAS_AMI */

void
CORBA::Request::get_response ()
{
  while (!this->response_received ())
    {
      (void) this->orb_->perform_work ();
    }

  std::unique_ptr<CORBA::Exception> exception;
  {
    ACE_GUARD (TAO_SYNCH_MUTEX,
               ace_mon,
               this->lock_);

    if (this->deferred_no_memory_)
      {
        throw CORBA::NO_MEMORY (0, CORBA::COMPLETED_MAYBE);
      }

    if (this->deferred_exception_)
      {
        CORBA::Exception * const duplicate =
          this->deferred_exception_->_tao_duplicate ();
        if (duplicate == nullptr)
          {
            throw CORBA::NO_MEMORY ();
          }
        exception.reset (duplicate);
      }
  }

  if (exception)
    {
      exception->_raise ();
    }

  if (this->lazy_evaluation_)
    {
      this->args_->evaluate ();
    }
}

CORBA::Boolean
CORBA::Request::poll_response ()
{
  CORBA::Boolean response_received = false;

  {
    ACE_GUARD_RETURN (TAO_SYNCH_MUTEX,
                      ace_mon,
                      this->lock_,
                      false);
    response_received = this->response_received_;
  }

  if (!response_received)
    {
      // If we're single-threaded, the application could starve the ORB,
      // and the response never gets received, so let the ORB do an
      // atom of work, if necessary, each time we poll.
      ACE_Time_Value tv (0, 0);
      (void) this->orb_->perform_work (std::addressof (tv));

      {
        ACE_GUARD_RETURN (TAO_SYNCH_MUTEX,
                          ace_mon,
                          this->lock_,
                          false);
        response_received = this->response_received_;
      }
  }

  return response_received;
}

void
CORBA::Request::handle_response (TAO_InputCDR &incoming,
                                 GIOP::ReplyStatusType reply_status,
                                 CORBA::ULong attempt)
{
  // Decode and store the outcome under the lock, so a reply of an
  // abandoned attempt can't overwrite the outcome of a retry.
  ACE_GUARD (TAO_SYNCH_MUTEX,
             ace_mon,
             this->lock_);

  if (attempt != this->deferred_attempt_)
    {
      return;
    }

  // If this request was created by a gateway, then result_
  // and/or args_ are shared by a CORBA::ServerRequest, whose
  // reply must be in the same byte order as the reply we are
  // handling here. So we set the member to be accessed later.
  this->byte_order_ = incoming.byte_order ();

  // Any failure while decoding the reply must still complete the
  // deferred request, otherwise get_response() would wait forever.
  try
    {
      switch (reply_status)
      {
        case GIOP::NO_EXCEPTION:
          if (this->result_ != nullptr)
            {
              // We can be sure that the impl is a TAO::Unknown_IDL_Type.
              this->result_->value ()->impl ()->_tao_decode (incoming);
            }

          this->args_->_tao_incoming_cdr (incoming,
                                          CORBA::ARG_OUT | CORBA::ARG_INOUT,
                                          this->lazy_evaluation_);

          this->response_received_ = true;
          break;
        case GIOP::SYSTEM_EXCEPTION:
          {
            CORBA::String_var type_id;
            if (!(incoming >> type_id.inout ()))
              {
                throw CORBA::MARSHAL (0, CORBA::COMPLETED_MAYBE);
              }

            CORBA::SystemException *system_exception =
              TAO::create_system_exception (type_id.in ());
            if (system_exception == nullptr)
              {
                ACE_NEW_THROW_EX (system_exception,
                                  CORBA::UNKNOWN,
                                  CORBA::NO_MEMORY ());
              }

            std::unique_ptr<CORBA::Exception> exception (system_exception);
            system_exception->_tao_decode (incoming);

            this->deferred_exception_i (std::move (exception));
          }
          break;
        case GIOP::USER_EXCEPTION:
          this->deferred_user_exception (incoming);
          break;
        case GIOP::LOCATION_FORWARD:
        case GIOP::LOCATION_FORWARD_PERM:
          // Deferred requests can't be transparently reissued at the
          // forwarded location, report that the request wasn't
          // executed.
          this->deferred_exception_i (
            CORBA::TRANSIENT (
              CORBA::SystemException::_tao_minor_code (
                TAO_INVOCATION_LOCATION_FORWARD_MINOR_CODE,
                0),
              CORBA::COMPLETED_NO));
          break;
        default:
          TAOLIB_ERROR ((LM_ERROR,
                         ACE_TEXT ("TAO (%P|%t) - Request::handle_response, ")
                         ACE_TEXT ("unhandled reply status %d\n"),
                         reply_status));
          this->deferred_exception_i (
            CORBA::INTERNAL (TAO::VMCID, CORBA::COMPLETED_MAYBE));
          break;
      }
    }
  catch (CORBA::Exception const &ex)
    {
      TAOLIB_ERROR ((LM_ERROR,
                     ACE_TEXT ("TAO (%P|%t) - Request::handle_response, ")
                     ACE_TEXT ("failed to handle reply status %d: %C\n"),
                     reply_status,
                     ex._name ()));
      this->deferred_exception_i (ex);
    }
  catch (...)
    {
      TAOLIB_ERROR ((LM_ERROR,
                     ACE_TEXT ("TAO (%P|%t) - Request::handle_response, ")
                     ACE_TEXT ("failed to handle reply status %d\n"),
                     reply_status));
      this->deferred_exception_i (CORBA::UNKNOWN (0, CORBA::COMPLETED_MAYBE));
    }
}

CORBA::ULong
CORBA::Request::start_deferred_attempt ()
{
  ACE_GUARD_RETURN (TAO_SYNCH_MUTEX,
                    ace_mon,
                    this->lock_,
                    0);

  ++this->deferred_attempt_;
  this->response_received_ = false;
  this->deferred_exception_.reset ();
  this->deferred_no_memory_ = false;

  return this->deferred_attempt_;
}

void
CORBA::Request::handle_exception (CORBA::Exception const &ex,
                                  CORBA::ULong attempt)
{
  ACE_GUARD (TAO_SYNCH_MUTEX,
             ace_mon,
             this->lock_);

  if (attempt == this->deferred_attempt_)
    {
      this->deferred_exception_i (ex);
    }
}

void
CORBA::Request::deferred_user_exception (TAO_InputCDR &incoming)
{
  // Match the exception interface repository id with the
  // exception in the exception list, see
  // TAO::DII_Invocation::handle_user_exception().
  CORBA::String_var type_id;

  TAO_InputCDR tmp_stream (incoming,
                           incoming.start ()->length (),
                           0);

  if (!tmp_stream.read_string (type_id.inout ()))
    {
      throw CORBA::MARSHAL (TAO::VMCID, CORBA::COMPLETED_YES);
    }

  for (CORBA::ULong i = 0;
       this->exceptions_.in () != nullptr && i < this->exceptions_->count ();
       ++i)
    {
      CORBA::TypeCode_var tc = this->exceptions_->item (i);

      if (std::strcmp (type_id.in (), tc->id ()) != 0)
        {
          continue;
        }

      // Decode explicitly, the constructor taking the stream silently
      // ignores a malformed exception body.
      TAO::Unknown_IDL_Type *unk = nullptr;
      ACE_NEW_THROW_EX (unk,
                        TAO::Unknown_IDL_Type (tc.in ()),
                        CORBA::NO_MEMORY ());

      CORBA::Any any;
      any.replace (unk);
      unk->_tao_decode (incoming);

      CORBA::UnknownUserException *user_exception = nullptr;
      ACE_NEW_THROW_EX (user_exception,
                        CORBA::UnknownUserException (any),
                        CORBA::NO_MEMORY ());

      this->deferred_exception_i (
        std::unique_ptr<CORBA::Exception> (user_exception));
      return;
    }

  // If we couldn't find the right exception, report it as
  // CORBA::UNKNOWN, but first save the user exception in case we
  // are being used in a TAO gateway.
  this->raw_user_exception (incoming);

  this->deferred_exception_i (CORBA::UNKNOWN (TAO::VMCID, CORBA::COMPLETED_YES));
}

void
CORBA::Request::deferred_exception_i (std::unique_ptr<CORBA::Exception> exception)
{
  // A missing exception means it couldn't be allocated, remember that
  // without allocating so get_response() still reports a failure.
  this->deferred_no_memory_ = !exception;
  this->deferred_exception_ = std::move (exception);
  this->response_received_ = true;
}

void
CORBA::Request::deferred_exception_i (CORBA::Exception const &exception)
{
  std::unique_ptr<CORBA::Exception> duplicate;
  try
    {
      // Copying f.i. an UnknownUserException can throw NO_MEMORY.
      duplicate.reset (exception._tao_duplicate ());
    }
  catch (...)
    {
    }

  if (!duplicate)
    {
      // Without memory we can't keep the original exception, try to
      // report at least NO_MEMORY.
      duplicate.reset (new (std::nothrow) CORBA::NO_MEMORY (
                         0, CORBA::COMPLETED_MAYBE));
    }

  this->deferred_exception_i (std::move (duplicate));
}

TAO_END_VERSIONED_NAMESPACE_DECL
