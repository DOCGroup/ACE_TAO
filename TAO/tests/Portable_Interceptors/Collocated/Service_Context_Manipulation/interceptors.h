#ifndef SERVICE_CONTEXT_MANIPULATION_COLLOCATED_INTERCEPTORS_H
#define SERVICE_CONTEXT_MANIPULATION_COLLOCATED_INTERCEPTORS_H

#include "tao/PI/PI.h"
#include "tao/PI_Server/PI_Server.h"
#include "tao/PortableInterceptorC.h"
#include "tao/LocalObject.h"
#include "tao/ORB.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

/// Client-side echo interceptor.  For checking interceptor visually only.
class Echo_Client_Request_Interceptor
  : public virtual PortableInterceptor::ClientRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
  // = Client-side echo interceptor.  For checking interceptor visually only.
public:
  Echo_Client_Request_Interceptor (char const *orb_id);
  // ctor.
  ~Echo_Client_Request_Interceptor () override;
  Echo_Client_Request_Interceptor (Echo_Client_Request_Interceptor const &) = delete;
  Echo_Client_Request_Interceptor (Echo_Client_Request_Interceptor &&) = delete;
  Echo_Client_Request_Interceptor &operator= (Echo_Client_Request_Interceptor const &) = delete;
  Echo_Client_Request_Interceptor &operator= (Echo_Client_Request_Interceptor &&) = delete;
  // dtor.

  /// Canonical name of the interceptor.
  char * name () override;
  // Canonical name of the interceptor.

  void destroy () override;

  void send_poll (PortableInterceptor::ClientRequestInfo_ptr) override;

  void send_request (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_reply (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_other (PortableInterceptor::ClientRequestInfo_ptr) override;

  void receive_exception (PortableInterceptor::ClientRequestInfo_ptr ri) override;

private:
  char const *myname_;

  /// The ID of the ORB where this interceptor was created, usually
  /// obtained from the ORBInitInfo.
  CORBA::String_var orb_id_;
  // The ID of the ORB where this interceptor was created, usually
  // obtained from the ORBInitInfo

  CORBA::ORB_var orb_;
};

/// Server-side echo interceptor.  For checking interceptor visually only.
class Echo_Server_Request_Interceptor
  : public virtual PortableInterceptor::ServerRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
  // = Server-side echo interceptor.  For checking interceptor visually only.
public:
  Echo_Server_Request_Interceptor ();
  // cotr.
  ~Echo_Server_Request_Interceptor ();
  Echo_Server_Request_Interceptor (Echo_Server_Request_Interceptor const &) = delete;
  Echo_Server_Request_Interceptor (Echo_Server_Request_Interceptor &&) = delete;
  Echo_Server_Request_Interceptor &operator= (Echo_Server_Request_Interceptor const &) = delete;
  Echo_Server_Request_Interceptor &operator= (Echo_Server_Request_Interceptor &&) = delete;
  // dotr.

  /// Canonical name of the interceptor.
  char * name () override;
  // Canonical name of the interceptor.

  void destroy () override;

  void receive_request (PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void receive_request_service_contexts (PortableInterceptor::ServerRequestInfo_ptr) override;

  void send_reply (PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_exception (PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_other (PortableInterceptor::ServerRequestInfo_ptr) override;

private:
  char const *myname_;
};

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#endif /* SERVICE_CONTEXT_MANIPULATION_COLLOCATED_INTERCEPTORS_H */
