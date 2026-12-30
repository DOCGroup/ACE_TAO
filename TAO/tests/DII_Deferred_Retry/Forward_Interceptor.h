// -*- C++ -*-
#ifndef FORWARD_INTERCEPTOR_H
#define FORWARD_INTERCEPTOR_H
#include /**/ "ace/pre.h"

#include "tao/PI/PI.h"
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

/// Forward the first "name" request to another object after it has
/// been sent. The invocation then retries the request while the reply
/// dispatcher of the first attempt is still bound.
class Forward_Interceptor
  : public virtual PortableInterceptor::ClientRequestInterceptor,
    public virtual ::CORBA::LocalObject
{
public:
  Forward_Interceptor () = default;

  char *name () override;

  void destroy () override;

  void send_request (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void send_poll (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_reply (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_exception (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_other (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  /// Object the first "name" request is forwarded to.
  static void forward_to (CORBA::Object_ptr target);

  /// True once a request has been forwarded.
  static bool forwarded ();

private:
  static CORBA::Object_var target_;
  static bool forwarded_;
};

/// Register the Forward_Interceptor.
class Forward_ORBInitializer
  : public virtual PortableInterceptor::ORBInitializer,
    public virtual ::CORBA::LocalObject
{
public:
  Forward_ORBInitializer () = default;

  void pre_init (PortableInterceptor::ORBInitInfo_ptr info) override;

  void post_init (PortableInterceptor::ORBInitInfo_ptr info) override;
};

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* FORWARD_INTERCEPTOR_H */
