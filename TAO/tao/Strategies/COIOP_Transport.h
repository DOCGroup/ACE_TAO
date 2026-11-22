/**
 *  @file COIOP_Transport.h
 *  @author  Johnny Willemsen <jwillemsen@remedy.nl>
 */

#ifndef TAO_COIOP_TRANSPORT_H
#define TAO_COIOP_TRANSPORT_H

#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined (TAO_HAS_COIOP) && (TAO_HAS_COIOP != 0)

#include "tao/Strategies/strategies_export.h"
#include "tao/Transport.h"
#include "ace/SOCK_Stream.h"
#include "ace/Svc_Handler.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_COIOP_Connection_Handler;
class TAO_ORB_Core;
class TAO_Operation_Details;
class TAO_Acceptor;

/// Service handler type for the COIOP transport.
using TAO_COIOP_SVC_HANDLER = ACE_Svc_Handler<ACE_SOCK_STREAM, ACE_NULL_SYNCH>;

/**
 * @class TAO_COIOP_Transport
 *
 * @brief Specialization of the base TAO_Transport class to handle the
 *  COIOP protocol.
 */
class TAO_Strategies_Export TAO_COIOP_Transport : public TAO_Transport
{
public:
  TAO_COIOP_Transport () = delete;
  TAO_COIOP_Transport (TAO_COIOP_Transport const &) = delete;
  TAO_COIOP_Transport &operator= (TAO_COIOP_Transport const &) = delete;
  TAO_COIOP_Transport (TAO_COIOP_Transport &&) = delete;
  TAO_COIOP_Transport &operator= (TAO_COIOP_Transport &&) = delete;
  TAO_COIOP_Transport (TAO_COIOP_Connection_Handler *handler,
                       TAO_ORB_Core *orb_core);
  ~TAO_COIOP_Transport () override = default;

  /// Look for the documentation in Transport.h.
  int handle_input (TAO_Resume_Handle &rh,
                    ACE_Time_Value *max_wait_time = nullptr) override;
protected:
  /** @name Overridden Template Methods
   *
   * These are implementations of template methods declared by TAO_Transport.
   */
  /// @{
  ACE_Event_Handler *event_handler_i () override;
  TAO_Connection_Handler *connection_handler_i () override;

  /// Write the complete Message_Block chain to the connection.
  ssize_t send (iovec *iov, int iovcnt,
                size_t &bytes_transferred,
                ACE_Time_Value const *max_wait_time) override;

  /// Read len bytes from into buf.
  ssize_t recv (char *buf,
                size_t len,
                ACE_Time_Value const *s = nullptr) override;

  int send_message_shared (TAO_Stub *stub,
                           TAO_Message_Semantics message_semantics,
                           ACE_Message_Block const *message_block,
                           ACE_Time_Value *max_wait_time) override;

  int register_handler () override;

  /// @}
public:
  /// @todo These methods IMHO should have more meaningful names.
  /// The names seem to indicate nothing.
  int send_request (TAO_Stub *stub,
                    TAO_ORB_Core *orb_core,
                    TAO_OutputCDR &stream,
                    TAO_Message_Semantics message_semantics,
                    ACE_Time_Value *max_wait_time) override;

  int send_message (TAO_OutputCDR &stream,
                    TAO_Stub *stub = nullptr,
                    TAO_ServerRequest *request = nullptr,
                    TAO_Message_Semantics message_semantics = TAO_Message_Semantics (),
                    ACE_Time_Value *max_time_wait = nullptr) override;

private:
  TAO_COIOP_Transport () = delete;
  TAO_COIOP_Transport (TAO_COIOP_Transport const &) = delete;
  TAO_COIOP_Transport &operator= (TAO_COIOP_Transport const &) = delete;
  TAO_COIOP_Transport (TAO_COIOP_Transport &&) = delete;
  TAO_COIOP_Transport &operator= (TAO_COIOP_Transport &&) = delete;

  /// The connection service handler used for accessing lower layer
  /// communication protocols.
  TAO_COIOP_Connection_Handler *connection_handler_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_COIOP && TAO_HAS_COIOP != 0 */

#include /**/ "ace/post.h"

#endif  /* TAO_COIOP_TRANSPORT_H */
