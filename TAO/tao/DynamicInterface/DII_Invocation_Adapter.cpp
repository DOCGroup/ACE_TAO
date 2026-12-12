#include "tao/AnyTypeCode/TypeCode.h"
#include "tao/AnyTypeCode/AnyTypeCode_methods.h"
#include "tao/DynamicInterface/DII_Invocation_Adapter.h"
#include "tao/DynamicInterface/DII_Invocation.h"
#include "tao/DynamicInterface/DII_Arguments_Converter_Impl.h"
#include "tao/DynamicInterface/Request.h"

#include "tao/Exception.h"
#include "tao/Exception_Data.h"
#include "tao/ORB_Constants.h"
#include "tao/Profile_Transport_Resolver.h"
#include "tao/Transport.h"
#include "tao/Transport_Mux_Strategy.h"
#include "tao/GIOP_Message_Base.h"
#include "tao/SystemException.h"
#include "tao/operation_details.h"

#include "ace/os_include/os_errno.h"
#include "ace/High_Res_Timer.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  DII_Invocation_Adapter::DII_Invocation_Adapter (CORBA::Object *target,
                                                  Argument **args,
                                                  int arg_number,
                                                  char const* operation,
                                                  size_t op_len,
                                                  CORBA::ExceptionList *excp,
                                                  CORBA::Request *r,
                                                  Invocation_Mode mode)

    : Invocation_Adapter (target,
                          args,
                          arg_number,
                          operation,
                          op_len,
                          TAO_CO_THRU_POA_STRATEGY, // default through POA collocation is possible
                          TAO_TWOWAY_INVOCATION,
                          mode)
      , exception_list_ (excp)
      , request_ (r)
  {
  }

  DII_Invocation_Adapter::~DII_Invocation_Adapter ()
  {
    delete[] ex_data_;
  }

  void
  DII_Invocation_Adapter::invoke (TAO::Exception_Data const* /*ex_data*/,
                                  unsigned long ex_count)
  {
    // Convert DII exception list to a form the invocation can use
    // to filter raised user exceptions.
    ex_count = this->exception_list_->count ();
    ACE_NEW_THROW_EX (this->ex_data_,
                      TAO::Exception_Data[ex_count],
                      CORBA::NO_MEMORY ());
    for (unsigned long l=0; l<ex_count ;++l)
    {
      CORBA::TypeCode_var xtc = this->exception_list_->item (l);
      this->ex_data_[l].id = xtc->id ();
      this->ex_data_[l].alloc = nullptr;
#if TAO_HAS_INTERCEPTORS == 1
      this->ex_data_[l].tc_ptr = xtc.in ();
#endif
    }

    Invocation_Adapter::invoke (this->ex_data_, ex_count);
  }

  Invocation_Status
  DII_Invocation_Adapter::invoke_collocated_i (
    TAO_Stub *stub,
    TAO_Operation_Details &details,
    CORBA::Object_var &effective_target,
    Collocation_Strategy strat)
  {
    TAO_DII_Arguments_Converter_Impl* dii_arguments_converter
      = ACE_Dynamic_Service<TAO_DII_Arguments_Converter_Impl>::instance (
        "DII_Arguments_Converter");
    details.cac (dii_arguments_converter);

    return Invocation_Adapter::invoke_collocated_i (stub,
                                                    details,
                                                    effective_target,
                                                    strat);
  }

  Invocation_Status
  DII_Invocation_Adapter::invoke_twoway (
        TAO_Operation_Details &op,
        CORBA::Object_var &effective_target,
        Profile_Transport_Resolver &r,
        ACE_Time_Value *&max_wait_time,
        Invocation_Retry_State *)
  {
    // Simple sanity check
    if (this->mode_ != TAO_DII_INVOCATION ||
        this->type_ != TAO_TWOWAY_INVOCATION)
      {
        throw ::CORBA::INTERNAL (
          CORBA::SystemException::_tao_minor_code (
            TAO::VMCID,
            EINVAL),
          CORBA::COMPLETED_NO);
      }

    TAO_Transport* const transport = r.transport ();

    if (transport == nullptr)
      {
        // Way back, we failed to find a profile we could connect to.
        // We've come this far only so we reach the interception points
        // in case they can fix things. Time to bail....
        throw CORBA::TRANSIENT (CORBA::OMGVMCID | 2, CORBA::COMPLETED_NO);
      }

    TAO::DII_Invocation synch (this->target_,
                               r,
                               op,
                               this->exception_list_,
                               this->request_);

    // forward requested byte order
    synch._tao_byte_order (this->_tao_byte_order ());

    Invocation_Status status = synch.remote_twoway (max_wait_time);

    if (status == TAO_INVOKE_RESTART &&
        (synch.reply_status () == GIOP::LOCATION_FORWARD ||
         synch.reply_status () == GIOP::LOCATION_FORWARD_PERM))
      {
        CORBA::Boolean const permanent_forward =
          (synch.reply_status () == GIOP::LOCATION_FORWARD_PERM);

        effective_target = synch.steal_forwarded_reference ();

        this->object_forwarded (effective_target,
                                r.stub (),
                                permanent_forward);
      }
    return status;
  }

  //================================================================
  DII_Deferred_Invocation_Adapter::DII_Deferred_Invocation_Adapter (
      CORBA::Object *target,
      Argument **args,
      int arg_number,
      char const* operation,
      size_t op_len,
      int collocation_opportunity,
      TAO_ORB_Core *oc,
      CORBA::Request *req,
      Invocation_Mode mode)
    : Invocation_Adapter (target,
                          args,
                          arg_number,
                          operation,
                          op_len,
                          collocation_opportunity,
                          TAO_TWOWAY_INVOCATION,
                          mode)
      , request_ (req)
      , rd_ (0)
      , orb_core_ (oc)
  {
  }

  void
  DII_Deferred_Invocation_Adapter::invoke (
      TAO::Exception_Data const* ex,
      unsigned long ex_count)
  {
    // Each remote attempt creates its own reply dispatcher in
    // invoke_twoway().
    Invocation_Adapter::invoke (ex, ex_count);
  }

  Invocation_Status
  DII_Deferred_Invocation_Adapter::invoke_collocated_i (
    TAO_Stub *stub,
    TAO_Operation_Details &details,
    CORBA::Object_var &effective_target,
    Collocation_Strategy strat)
  {
    TAO_DII_Arguments_Converter_Impl* dii_arguments_converter
      = ACE_Dynamic_Service<TAO_DII_Arguments_Converter_Impl>::instance (
        "DII_Arguments_Converter");
    details.cac (dii_arguments_converter);

    return Invocation_Adapter::invoke_collocated_i (stub,
                                                    details,
                                                    effective_target,
                                                    strat);
  }

  Invocation_Status
  DII_Deferred_Invocation_Adapter::invoke_twoway (
      TAO_Operation_Details &op,
      CORBA::Object_var &effective_target,
      Profile_Transport_Resolver &r,
      ACE_Time_Value *&max_wait_time,
      Invocation_Retry_State *)
  {
    // Simple sanity check
    if (this->mode_ != TAO_DII_DEFERRED_INVOCATION ||
        this->type_ != TAO_TWOWAY_INVOCATION)
      {
        throw ::CORBA::INTERNAL (
          CORBA::SystemException::_tao_minor_code (
            TAO::VMCID,
            EINVAL),
          CORBA::COMPLETED_NO);
      }

    TAO_Transport* const transport = r.transport ();

    if (transport == nullptr)
      {
        // Way back, we failed to find a profile we could connect to.
        // We've come this far only so we reach the interception points
        // in case they can fix things. Time to bail....
        throw CORBA::TRANSIENT (CORBA::OMGVMCID | 2, CORBA::COMPLETED_NO);
      }

    // Remember when the relative roundtrip timeout expires, the reply
    // timer can only be armed once the reply dispatcher is bound.
    bool const has_timeout = max_wait_time != nullptr;
    ACE_Time_Value deadline;
    if (has_timeout)
      {
        deadline = ACE_High_Res_Timer::gettimeofday_hr () + *max_wait_time;
      }

    // Each attempt gets its own reply dispatcher. Starting a new
    // attempt makes the request ignore the outcome of a previous one,
    // f.i. a failed send that closed the connection and so completed
    // the request, or a reply still in progress for an attempt that an
    // interceptor forwarded after it was sent.
    CORBA::ULong const attempt = this->request_->start_deferred_attempt ();

    // New reply dispatcher on the heap, because we will go out of
    // scope and hand over the reply dispatcher to the ORB. rd_ owns
    // the initial reference.
    TAO_DII_Deferred_Reply_Dispatcher *new_rd = nullptr;
    ACE_NEW_THROW_EX (new_rd,
        TAO_DII_Deferred_Reply_Dispatcher (this->request_,
                                           attempt,
                                           this->orb_core_),
                      CORBA::NO_MEMORY ());
    this->rd_.reset (new_rd);

    // The invocation takes ownership of this reference, it releases it
    // on failure or hands it over to the binding of the reply
    // dispatcher.
    TAO_Asynch_Reply_Dispatcher_Base::intrusive_add_ref (this->rd_.get ());

    TAO::DII_Deferred_Invocation synch (
        this->target_,
        r,
        op,
        this->rd_.get ());

    // forward requested byte order
    synch._tao_byte_order (this->_tao_byte_order ());

    Invocation_Status const status = synch.remote_invocation (max_wait_time);

    if (status == TAO_INVOKE_SUCCESS && has_timeout)
      {
        this->schedule_reply_timer (transport, op.request_id (), deadline);
      }
    else if (status == TAO_INVOKE_RESTART)
      {
        this->retire_attempt (transport, op.request_id ());

        CORBA::Boolean const is_permanent_forward =
          (synch.reply_status () == GIOP::LOCATION_FORWARD_PERM);

        effective_target = synch.steal_forwarded_reference ();

        this->object_forwarded (effective_target,
                                r.stub (),
                                is_permanent_forward);
      }

    return status;
  }

  void
  DII_Deferred_Invocation_Adapter::retire_attempt (TAO_Transport *transport,
                                                   CORBA::ULong request_id)
  {
    // The dispatcher of the restarted attempt mustn't complete the
    // request anymore.
    this->rd_->abandon ();

    // When the request was sent before the restart, f.i. because an
    // interceptor forwarded it from receive_other(), the dispatcher is
    // still bound. Unbind it before the transport can be reused, an
    // exclusive transport would otherwise replace the binding and the
    // reference handed over with it would never be released. When
    // unbinding fails a callback already took the binding and releases
    // its reference itself.
    if (transport->tms ()->unbind_dispatcher (request_id) == 0)
      {
        TAO_Asynch_Reply_Dispatcher_Base::intrusive_remove_ref (
          this->rd_.get ());
      }
  }

  void
  DII_Deferred_Invocation_Adapter::schedule_reply_timer (
      TAO_Transport *transport,
      CORBA::ULong request_id,
      ACE_Time_Value const &deadline)
  {
    // The request has been sent and the reply dispatcher is bound, so
    // only the time that is left of the timeout remains.
    ACE_Time_Value remaining = deadline - ACE_High_Res_Timer::gettimeofday_hr ();
    if (remaining < ACE_Time_Value::zero)
      {
        remaining = ACE_Time_Value::zero;
      }

    if (this->rd_->schedule_timer (request_id, remaining) == -1)
      {
        // We can't enforce the timeout, so don't wait for the reply.
        // When unbinding fails the reply is already being dispatched.
        if (transport->tms ()->unbind_dispatcher (request_id) == 0)
          {
            // The send already finished, no reply will make the
            // transport idle anymore.
            transport->tms ()->idle_after_reply ();

            this->rd_->complete_locally (
              CORBA::NO_RESOURCES (0, CORBA::COMPLETED_MAYBE));
          }
      }
  }

  DII_Oneway_Invocation_Adapter::DII_Oneway_Invocation_Adapter (
      CORBA::Object *target,
      Argument **args,
      int arg_count,
      char const* operation,
      int op_len,
      TAO::Invocation_Mode mode)
    : Invocation_Adapter (target,
                          args,
                          arg_count,
                          operation,
                          op_len,
                          TAO_CO_THRU_POA_STRATEGY,
                          TAO_ONEWAY_INVOCATION,
                          mode)
  {
  }

  Invocation_Status
  DII_Oneway_Invocation_Adapter::invoke_collocated_i (
    TAO_Stub *stub,
    TAO_Operation_Details &details,
    CORBA::Object_var &effective_target,
    Collocation_Strategy strat)
  {
    TAO_DII_Arguments_Converter_Impl* dii_arguments_converter
      = ACE_Dynamic_Service<TAO_DII_Arguments_Converter_Impl>::instance (
        "DII_Arguments_Converter");
    details.cac (dii_arguments_converter);

    return Invocation_Adapter::invoke_collocated_i (stub,
                                                    details,
                                                    effective_target,
                                                    strat);
  }


} // End namespace TAO
TAO_END_VERSIONED_NAMESPACE_DECL
