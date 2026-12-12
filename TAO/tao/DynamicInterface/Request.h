// -*- C++ -*-

//=============================================================================
/**
 *  @file    Request.h
 *
 *  Header file for CORBA's Dynamic Invocation Interface "Request"
 *  type.
 *
 *  @author Copyright 1994-1995 by Sun Microsystems, Inc.
 *  @author Additions and RequestSeq by Jeff Parsons <parsons@cs.wustl.edu>
 */
//=============================================================================

#ifndef TAO_REQUEST_H
#define TAO_REQUEST_H

#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

// To force execution of the static constructor
// that registers the dynamic service object.
#include "tao/DynamicInterface/Dynamic_Adapter_Impl.h"

#include "tao/DynamicInterface/ExceptionList.h"

#include "tao/ORB.h"
#include "tao/Environment.h"
#include "tao/CDR.h"
#include "tao/GIOPC.h"
#include "tao/AnyTypeCode/NVList.h"

#if defined (TAO_HAS_AMI)
#include "tao/Messaging/Messaging.h"
#endif /* TAO_HAS_AMI */

#include "ace/SString.h"
#include <atomic>
#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace CORBA
{
  class NVList;
  using NVList_ptr = NVList *;

  class Context;
  using Context_ptr = Context *;

  class ContextList;
  using ContextList_ptr = ContextList *;

  /**
   * @class Request
   *
   * @brief CORBA::Request
   *
   * Provides a way to create requests and populate it with parameters
   * for use in the Dynamic Invocation Interface.
   */
  class TAO_DynamicInterface_Export Request
  {
  public:
    /// Return the target of this request.
    CORBA::Object_ptr target () const;

    /// Return the operation name for the request.
    CORBA::Char const* operation () const;

    /// Return the arguments for the request.
    CORBA::NVList_ptr arguments ();

    /// Return the result for the request.
    CORBA::NamedValue_ptr result ();

    /// Return the exceptions resulting from this request.
    CORBA::ExceptionList_ptr exceptions ();

    /// Accessor for the Context member.
    CORBA::Context_ptr ctx () const;

    /// Mutator for the Context member.
    void ctx (CORBA::Context_ptr);

    /// Return a list of the request's result's contexts.  Since TAO
    /// does not implement Contexts, this will always be 0.
    CORBA::ContextList_ptr contexts ();

    /**
     * @name Argument manipulation helper functions.
     *
     * Arg adders, one for each type of parameter, with and without
     * optional name. Returns reference to Any for insertion using
     * <<=.
     */
    //@{
    CORBA::Any &add_in_arg ();
    CORBA::Any &add_in_arg (char const* name);
    CORBA::Any &add_inout_arg ();
    CORBA::Any &add_inout_arg (char const* name);
    CORBA::Any &add_out_arg ();
    CORBA::Any &add_out_arg (char const* name);
    //@}

    /// Initialize the return type.
    void set_return_type (CORBA::TypeCode_ptr tc);

    /// Returns reference to Any for extraction using >>=.
    CORBA::Any &return_value ();

    /// Perform method resolution and invoke an appropriate method.
    /**
     * If the method returns successfully, its result is placed in
     * the result argument specified on @c create_request. The behavior
     * is undefined if this @c Request has already been used with a
     * previous call to @c invoke, @c send, or
     * @c send_multiple_requests.
     *
     * @note A default argument is set, but please note that this not
     *       recommended as the user may not be able to propagate the
     *       exceptions.
     */
    void invoke ();

    /// Send a oneway request.
    /**
     * @note A default argument is set, but please note that this not
     *       recommended as the user may not be able to propagate the
     *       exceptions.
     */
    void send_oneway ();

    /**
     * @name The 'deferred synchronous' methods.
     *
     * The 'deferred synchronous' methods.
     */
    //@{
    void send_deferred ();
    void get_response ();
    CORBA::Boolean poll_response ();
    //@}

    /// Callback method for deferred synchronous requests. A
    /// LOCATION_FORWARD reply isn't followed, it completes the request
    /// with CORBA::TRANSIENT. The reply is ignored when @a attempt,
    /// returned by start_deferred_attempt(), isn't the current attempt
    /// anymore.
    void handle_response (TAO_InputCDR &incoming,
                          GIOP::ReplyStatusType reply_status,
                          CORBA::ULong attempt);

    /// Complete a deferred synchronous request with a locally detected
    /// failure. Doesn't throw, when @a ex can't be copied get_response()
    /// raises CORBA::NO_MEMORY. Ignored when @a attempt isn't the
    /// current attempt anymore.
    void handle_exception (CORBA::Exception const &ex, CORBA::ULong attempt);

    /// Start a new attempt to send a deferred request and forget the
    /// outcome of the previous one. Returns the attempt to pass to
    /// handle_response() and handle_exception().
    CORBA::ULong start_deferred_attempt ();

#if defined (TAO_HAS_AMI)
    /// The 'asynchronous' send method. The object is a DSI based callback
    /// handler. This handler must implement Messaging::ReplyHandler
    void sendc (CORBA::Object_ptr handler);

    static void _tao_reply_stub (
                    TAO_InputCDR &_tao_reply_cdr,
                    Messaging::ReplyHandler_ptr _tao_reply_handler,
                    CORBA::ULong reply_status);
#endif /* TAO_HAS_AMI */

    /// Pseudo object methods.
    static CORBA::Request* _duplicate (CORBA::Request*);
    static CORBA::Request* _nil ();

    // = Reference counting.
    CORBA::ULong _incr_refcount ();
    CORBA::ULong _decr_refcount ();

    /// Set the lazy evaluation flag.
    void _tao_lazy_evaluation (bool lazy_evaluation);

    /// Get the byte order member.
    int _tao_byte_order () const;

    /// Set the byte order member.
    void _tao_byte_order (int byte_order);

    /// Hold on to a user exception in case we are part of a TAO
    /// gateway.
    void raw_user_exception (TAO_InputCDR &cdr);

    /// Accessor for the input stream containing the exception.
    ACE_CString &raw_user_exception ();

    /// Proprietary method to check whether a response has been
    /// received.
    CORBA::Boolean response_received ();

    // Useful for template programming.
    using _ptr_type = CORBA::Request_ptr;
    using _var_type = CORBA::Request_var;
    using _out_type = CORBA::Request_out;

  private:
    friend class ::TAO_Dynamic_Adapter_Impl;

    // The following are not allowed except when called from the
    // friend class.
    Request (CORBA::Object_ptr obj,
             CORBA::ORB_ptr orb,
             CORBA::Char const* op,
             CORBA::NVList_ptr args,
             CORBA::NamedValue_ptr result,
             CORBA::Flags flags,
             CORBA::ExceptionList_ptr exceptions);

    Request (CORBA::Object_ptr obj,
             CORBA::ORB_ptr orb,
             CORBA::Char const* op);

    ~Request ();

    /// Store the exception reported for a deferred request and mark
    /// the response as received. lock_ has to be held.
    void deferred_exception_i (std::unique_ptr<CORBA::Exception> exception);

    /// Store a copy of @a exception as the result of a deferred
    /// request. lock_ has to be held.
    void deferred_exception_i (CORBA::Exception const &exception);

    /// Decode a GIOP::USER_EXCEPTION reply body into the matching
    /// exception for a deferred request. lock_ has to be held.
    void deferred_user_exception (TAO_InputCDR &incoming);

  private:
    /// Target object.
    CORBA::Object_ptr target_ {};

    /// Pointer to our ORB.
    CORBA::ORB_var orb_;

    /// Operation name.
    char const* opname_ {};

    /// Parameter list.
    CORBA::NVList_ptr args_ {};

    /// Result of the operation.
    CORBA::NamedValue_ptr result_ {};

    /// Invocation flags.
    CORBA::Flags flags_ {};

    /// @deprecated  Holds exceptions.
    // CORBA::Environment env_;

    /// List of exceptions raised by the operation.
    CORBA::ExceptionList_var exceptions_;

    /// List of the request's result's contexts.
    CORBA::ContextList_ptr contexts_ {};

    /// Context associated with this request.
    CORBA::Context_ptr ctx_ {};

    /// Reference counting.
    std::atomic<uint32_t> refcount_ { 1 };

    /// Protect the outcome of a deferred request: response_received_,
    /// deferred_exception_, deferred_no_memory_, deferred_attempt_ and
    /// the decoding of a deferred reply into result_ and args_.
    TAO_SYNCH_MUTEX lock_;

    /// If not zero then the NVList is not evaluated by default.
    bool lazy_evaluation_ {};

    /// Set to true upon completion of invoke() or handle_response().
    CORBA::Boolean response_received_ {};

    /// Exception received for a deferred request.
    std::unique_ptr<CORBA::Exception> deferred_exception_;

    /// Set when the deferred request failed but its exception couldn't
    /// be allocated.
    bool deferred_no_memory_ {};

    /// Current attempt of the deferred request, replies of earlier
    /// attempts are ignored.
    CORBA::ULong deferred_attempt_ {};

    /// Can be reset by a gateway when passing along a request.
    int byte_order_ {TAO_ENCAP_BYTE_ORDER};

    /// Stores user exception as a CDR stream when this request is
    /// used in a TAO gateway.
    ACE_CString raw_user_exception_;
  };
} // End CORBA namespace.

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/DynamicInterface/Request.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_REQUEST_H */
