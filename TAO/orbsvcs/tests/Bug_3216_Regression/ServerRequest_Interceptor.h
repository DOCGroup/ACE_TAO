// -*- C++ -*-

//=============================================================================
//=============================================================================

#ifndef TAO249_SERVER_REQUEST_INTERCEPTOR_H
#define TAO249_SERVER_REQUEST_INTERCEPTOR_H

#include "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */
#include "tao/LocalObject.h"
#include "tao/PortableInterceptorC.h"
#include "tao/ORB.h"
#include "tao/PI/PI.h"
#include "tao/PI_Server/PI_Server.h"

class TAO249_ServerRequest_Interceptor
: public virtual PortableInterceptor::ServerRequestInterceptor,
  public virtual ::CORBA::LocalObject
{
public:
  /// Constructor.
  TAO249_ServerRequest_Interceptor ();

  TAO249_ServerRequest_Interceptor (TAO249_ServerRequest_Interceptor const &) = delete;
  TAO249_ServerRequest_Interceptor (TAO249_ServerRequest_Interceptor &&) = delete;
  TAO249_ServerRequest_Interceptor &operator= (TAO249_ServerRequest_Interceptor const &) = delete;
  TAO249_ServerRequest_Interceptor &operator= (TAO249_ServerRequest_Interceptor &&) = delete;

  /// Destructor.
  ~TAO249_ServerRequest_Interceptor () override;

  /**
   * @name Methods Required by the Server Request Interceptor
   * Interface
   *
   * These are methods that must be implemented since they are pure
   * virtual in the abstract base class.  They are the canonical
   * methods required for all server request interceptors.
   */
  /// @{
  /// Return the name of this ServerRequestinterceptor.
  char * name () override;

  void destroy () override;

  void receive_request_service_contexts (
    PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void receive_request (
    PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_reply (
    PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_exception (
    PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_other (
    PortableInterceptor::ServerRequestInfo_ptr ri) override;
  //@}
private:
  CORBA::ORB_var orb_;

  CORBA::Long client_id_;
};

#endif  /* TAO249_SERVER_REQUEST_INTERCEPTOR_H */

