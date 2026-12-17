#include "tao/Messaging/Asynch_Invocation.h"
#include "tao/Messaging/Asynch_Reply_Dispatcher.h"

#include "tao/Profile_Transport_Resolver.h"
#include "tao/Invocation_Utils.h"
#include "tao/operation_details.h"
#include "tao/Bind_Dispatcher_Guard.h"
#include "tao/Transport.h"
#include "tao/Muxed_TMS.h"
#include "tao/GIOP_Message_Base.h"
#include "tao/ORB_Constants.h"

#if TAO_HAS_INTERCEPTORS == 1
# include "tao/PortableInterceptorC.h"
#endif /*TAO_HAS_INTERCEPTORS */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  Asynch_Remote_Invocation::Asynch_Remote_Invocation (
    CORBA::Object_ptr otarget,
    Profile_Transport_Resolver &resolver,
    TAO_Operation_Details &detail,
    TAO_Asynch_Reply_Dispatcher_Base *rd,
    bool response_expected)
    : Synch_Twoway_Invocation (otarget,
                               resolver,
                               detail,
                               response_expected)
    , safe_rd_ (rd)
  {
  }

  Invocation_Status
  Asynch_Remote_Invocation::remote_invocation (ACE_Time_Value *max_wait_time)
  {
    Invocation_Status s = TAO_INVOKE_FAILURE;

#if TAO_HAS_INTERCEPTORS == 1
    s = this->send_request_interception ();

    if (s != TAO_INVOKE_SUCCESS)
      {
        return s;
      }

    // We have started the interception flow. We need to call the
    // ending interception flow if things go wrong. The purpose of the
    // try block is to take care of the cases when things go wrong.
    try
      {
#endif /* TAO_HAS_INTERCEPTORS */
        TAO_Transport* const transport = this->resolver_.transport ();

        if (!transport)
          {
            // Way back, we failed to find a profile we could connect to.
            // We've come this far only so we reach the interception points
            // in case they can fix things. Time to bail....
            throw CORBA::TRANSIENT (CORBA::OMGVMCID | 2, CORBA::COMPLETED_NO);
          }

        ACE_GUARD_RETURN (TAO_SYNCH_MUTEX, ace_mon,
                          transport->output_cdr_lock (), TAO_INVOKE_FAILURE);

        TAO_OutputCDR & cdr =
          this->resolver_.transport ()->out_stream ();

        {
          CDR_Byte_Order_Guard const cdr_guard (cdr, this->_tao_byte_order ());

          // Oneway semantics.  See comments for below send_message()
          // call.
          cdr.message_attributes (this->details_.request_id (),
                                  this->resolver_.stub (),
                                  TAO_Message_Semantics (TAO_Message_Semantics::TAO_ONEWAY_REQUEST,
                                                         TAO_Message_Semantics::TAO_ASYNCH_CALLBACK),
                                  max_wait_time);

          this->write_header (cdr);

          this->marshal_data (cdr);

          // Register a reply dispatcher for this invocation. Use the
          // preallocated reply dispatcher.
          TAO_Bind_Dispatcher_Guard dispatch_guard (
            this->details_.request_id (),
            this->safe_rd_.get (),
            transport->tms ());

          if (dispatch_guard.status () != 0)
            {
              // The reply dispatcher couldn't be bound, so no reply,
              // timeout or close will release our reference to it,
              // safe_rd_ does that while unwinding.
              // @@ What is the right way to handle this error? Do we need
              // to call the interceptors in this case?
              throw ::CORBA::INTERNAL (TAO::VMCID, CORBA::COMPLETED_NO);
            }

          // Send it as a oneway request. It will make all the required
          // paraphernalia within the ORB to fire, like buffering if
          // send blocks etc.
          try
            {
              s = this->send_message (cdr,
                                      TAO_Message_Semantics (TAO_Message_Semantics::TAO_ONEWAY_REQUEST,
                                                             TAO_Message_Semantics::TAO_ASYNCH_CALLBACK),
                                      max_wait_time);
            }
          catch (...)
            {
              this->unbind_after_failed_send (dispatch_guard);
              throw;
            }

          if (s == TAO_INVOKE_SUCCESS)
            {
              // Do not unbind during destruction. We need the entry to
              // be there in the map since the reply dispatcher depends
              // on that. Its reply, timeout or close callback releases
              // the reference we hand over with the binding.
              dispatch_guard.status (TAO_Bind_Dispatcher_Guard::NO_UNBIND);
              this->safe_rd_.release ();
            }
          else
            {
              this->unbind_after_failed_send (dispatch_guard);
            }
        } // CDR_Byte_Order_Guard

        ace_mon.release();

#if TAO_HAS_INTERCEPTORS == 1
        // No cleanup transfer is needed here: the successful send leaves
        // the reply dispatcher available for another thread to collect.

        // Nothing great on here. If we get a restart during send or a
        // proper send, we are supposed to call receiver_other ()
        // interception point. So we do that here
        Invocation_Status const tmp = this->receive_other_interception ();

        // We got an error during the interception.
        if (s == TAO_INVOKE_SUCCESS && tmp != TAO_INVOKE_SUCCESS)
          {
            s = tmp;
          }
#endif /* TAO_HAS_INTERCEPTORS */

        // If an error occurred just return. At this point all the
        // endpoint interception would have been invoked. The callee
        // would take care of the rest.
        if (s != TAO_INVOKE_SUCCESS)
          {
            return s;
          }

        // transport strategy takes care of idling transport or not
        transport->idle_after_send ();
        // release transport from resolver in any case since we don't
        // want the resolver to make the transport idle if the strategy
        // told it not to
        this->resolver_.transport_released ();

#if TAO_HAS_INTERCEPTORS == 1
      }
    catch ( ::CORBA::Exception& ex)
      {
        PortableInterceptor::ReplyStatus const status =
          this->handle_any_exception (&ex);

        if (status == PortableInterceptor::LOCATION_FORWARD ||
            status == PortableInterceptor::TRANSPORT_RETRY)
          {
            s = TAO_INVOKE_RESTART;
          }
        else if (status == PortableInterceptor::SYSTEM_EXCEPTION
            || status == PortableInterceptor::USER_EXCEPTION)
          {
            throw;
          }
      }
    catch (...)
      {
        // Notify interceptors of non-CORBA exception, and propagate
        // that exception to the caller.

         PortableInterceptor::ReplyStatus const st =
           this->handle_all_exception ();

         if (st == PortableInterceptor::LOCATION_FORWARD ||
             st == PortableInterceptor::TRANSPORT_RETRY)
           {
             s = TAO_INVOKE_RESTART;
           }
         else
           {
             throw;
           }
      }
#endif /* TAO_HAS_INTERCEPTORS */

    return s;
  }

  void
  Asynch_Remote_Invocation::unbind_after_failed_send (
    TAO_Bind_Dispatcher_Guard &guard)
  {
    // No reply will arrive for a request that wasn't sent. When the
    // binding is gone, a callback already took it together with our
    // reference, so we don't own that anymore.
    if (guard.unbind_dispatcher () != 0)
      {
        this->safe_rd_.release ();
      }
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL
