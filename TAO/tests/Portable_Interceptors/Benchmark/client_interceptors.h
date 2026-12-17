#ifndef TAO_CLIENT_INTERCEPTOR_H
#define TAO_CLIENT_INTERCEPTOR_H

#include "testC.h"

#include "tao/PI/PI.h"
#include "tao/PortableInterceptorC.h"
#include "tao/LocalObject.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

/// Client-side Vault interceptor.  For checking interceptor visually only.
class Vault_Client_Request_Interceptor
  : public virtual PortableInterceptor::ClientRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
  // = Client-side Vault interceptor.  For checking interceptor visually only.
public:
  Vault_Client_Request_Interceptor ();
  // ctor.
  ~Vault_Client_Request_Interceptor () override;
  Vault_Client_Request_Interceptor (Vault_Client_Request_Interceptor const &) = delete;
  Vault_Client_Request_Interceptor (Vault_Client_Request_Interceptor &&) = delete;
  Vault_Client_Request_Interceptor &operator= (Vault_Client_Request_Interceptor const &) = delete;
  Vault_Client_Request_Interceptor &operator= (Vault_Client_Request_Interceptor &&) = delete;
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
};

/// Client-side Vault interceptor.  For checking interceptor visually only.
class Vault_Client_Request_Context_Interceptor
  : public virtual PortableInterceptor::ClientRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
  // = Client-side Vault interceptor.  For checking interceptor visually only.
public:
  Vault_Client_Request_Context_Interceptor ();
  // ctor.
  ~Vault_Client_Request_Context_Interceptor () override;
  Vault_Client_Request_Context_Interceptor (Vault_Client_Request_Context_Interceptor const &) = delete;
  Vault_Client_Request_Context_Interceptor (Vault_Client_Request_Context_Interceptor &&) = delete;
  Vault_Client_Request_Context_Interceptor &operator= (Vault_Client_Request_Context_Interceptor const &) = delete;
  Vault_Client_Request_Context_Interceptor &operator= (Vault_Client_Request_Context_Interceptor &&) = delete;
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
};

/// Client-side Vault interceptor.  For checking interceptor visually only.
class Vault_Client_Request_Dynamic_Interceptor
  : public virtual PortableInterceptor::ClientRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
  // = Client-side Vault interceptor.  For checking interceptor visually only.
public:
  Vault_Client_Request_Dynamic_Interceptor ();
  // ctor.
  ~Vault_Client_Request_Dynamic_Interceptor () override;
  Vault_Client_Request_Dynamic_Interceptor (Vault_Client_Request_Dynamic_Interceptor const &) = delete;
  Vault_Client_Request_Dynamic_Interceptor (Vault_Client_Request_Dynamic_Interceptor &&) = delete;
  Vault_Client_Request_Dynamic_Interceptor &operator= (Vault_Client_Request_Dynamic_Interceptor const &) = delete;
  Vault_Client_Request_Dynamic_Interceptor &operator= (Vault_Client_Request_Dynamic_Interceptor &&) = delete;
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
};

/// Client-side Vault interceptor.  For checking interceptor visually only.
class Vault_Client_Request_NOOP_Interceptor
  : public virtual PortableInterceptor::ClientRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
  // = Client-side Vault interceptor.  For checking interceptor visually only.
public:
  Vault_Client_Request_NOOP_Interceptor ();
  // ctor.
  ~Vault_Client_Request_NOOP_Interceptor () override;
  Vault_Client_Request_NOOP_Interceptor (Vault_Client_Request_NOOP_Interceptor const &) = delete;
  Vault_Client_Request_NOOP_Interceptor (Vault_Client_Request_NOOP_Interceptor &&) = delete;
  Vault_Client_Request_NOOP_Interceptor &operator= (Vault_Client_Request_NOOP_Interceptor const &) = delete;
  Vault_Client_Request_NOOP_Interceptor &operator= (Vault_Client_Request_NOOP_Interceptor &&) = delete;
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
};

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#endif /* TAO_CLIENT_INTERCEPTOR_H */
