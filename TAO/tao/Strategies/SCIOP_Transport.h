/**
 *  @file SCIOP_Transport.h
 *  @author  Jason Cohen, Lockheed Martin ATL  <jcohen@atl.lmco.com>
 *  @author  Keith O'Hara, Lockheed Martin ATL
 */

#ifndef TAO_SCIOP_TRANSPORT_H
#define TAO_SCIOP_TRANSPORT_H
#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if TAO_HAS_SCIOP == 1

#include "tao/Strategies/strategies_export.h"
#include "tao/Transport.h"
#include "tao/IIOPC.h"
#include "ace/SOCK_SEQPACK_Association.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_SCIOP_Connection_Handler;
class TAO_ORB_Core;
class TAO_Operation_Details;
class TAO_Acceptor;

/**
 * @class TAO_SCIOP_Transport
 *
 * @brief Specialization of the base TAO_Transport class to handle the
 *  SCIOP protocol.
 *
 * Specialization of the base TAO_Transport class to handle the SCIOP
 * protocol.
 */
class TAO_Strategies_Export TAO_SCIOP_Transport : public TAO_Transport
{
public:
  TAO_SCIOP_Transport () = delete;
  TAO_SCIOP_Transport (TAO_SCIOP_Transport const &) = delete;
  TAO_SCIOP_Transport &operator= (TAO_SCIOP_Transport const &) = delete;
  TAO_SCIOP_Transport (TAO_SCIOP_Transport &&) = delete;
  TAO_SCIOP_Transport &operator= (TAO_SCIOP_Transport &&) = delete;
  TAO_SCIOP_Transport (TAO_SCIOP_Connection_Handler *handler,
                       TAO_ORB_Core *orb_core);

protected:
  /**
   * Protected destructor to enforce proper memory management through
   * the reference counting mechanism.
   */
  ~TAO_SCIOP_Transport () override;

  /** @name Overridden Template Methods
   *
   * Please check the documentation in "tao/Transport.h" for more
   * details.
   */
  /// @{
  ACE_Event_Handler *event_handler_i () override;

  ssize_t send (iovec *iov, int iovcnt,
                size_t &bytes_transferred,
                ACE_Time_Value const *timeout = nullptr) override;

  ssize_t recv (char *buf,
                size_t len,
                ACE_Time_Value const *s = nullptr) override;

public:
  /// @todo These methods IMHO should have more meaningful
  /// names. The names seem to indicate nothing.
  int send_request (TAO_Stub *stub,
                    TAO_ORB_Core *orb_core,
                    TAO_OutputCDR &association,
                    TAO_Message_Semantics message_semantics,
                    ACE_Time_Value *max_wait_time) override;

  int send_message (TAO_OutputCDR &association,
                    TAO_Stub *stub = nullptr,
                    TAO_ServerRequest *request = nullptr,
                    TAO_Message_Semantics message_semantics = TAO_Message_Semantics (),
                    ACE_Time_Value *max_time_wait = nullptr) override;

  /*virtual int send_reply (TAO_OutputCDR &stream,
                          TAO_Adapter *poa = 0);*/

  int tear_listen_point_list (TAO_InputCDR &cdr) override;

  TAO_Connection_Handler *connection_handler_i () override;

  /// @}

private:
  TAO_SCIOP_Transport () = delete;
  TAO_SCIOP_Transport (TAO_SCIOP_Transport const &) = delete;
  TAO_SCIOP_Transport &operator= (TAO_SCIOP_Transport const &) = delete;
  TAO_SCIOP_Transport (TAO_SCIOP_Transport &&) = delete;
  TAO_SCIOP_Transport &operator= (TAO_SCIOP_Transport &&) = delete;

  /// Set the Bidirectional context info in the service context list
  void set_bidir_context_info (TAO_Operation_Details &opdetails);

  /// Add the listen points in @c acceptor to the @c listen_point_list
  /// if this connection is in the same interface as that of the
  /// endpoints in the @c acceptor
  int get_listen_point (IIOP::ListenPointList &listen_point_list,
                        TAO_Acceptor *acceptor);
private:
  /// The connection service handler used for accessing lower layer
  /// communication protocols.
  TAO_SCIOP_Connection_Handler *connection_handler_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_SCIOP == 1 */

#include /**/ "ace/post.h"

#endif  /* TAO_SCIOP_TRANSPORT_H */
