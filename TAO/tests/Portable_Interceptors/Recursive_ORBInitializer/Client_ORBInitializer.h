#ifndef TAO_CLIENT_ORB_INITIALIZER_H
#define TAO_CLIENT_ORB_INITIALIZER_H
#include /**/ "ace/pre.h"

#include "tao/PI/PI.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/LocalObject.h"

// This is to remove "inherits via dominance" warnings from MSVC.
// MSVC is being a little too paranoid.
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

/// Client ORB initializer.
class Client_ORBInitializer :
  public virtual PortableInterceptor::ORBInitializer,
  public virtual ::CORBA::LocalObject
{
public:
  Client_ORBInitializer (Client_ORBInitializer *second);
  Client_ORBInitializer (Client_ORBInitializer const &) = delete;
  Client_ORBInitializer (Client_ORBInitializer &&) = delete;
  Client_ORBInitializer &operator= (Client_ORBInitializer const &) = delete;
  Client_ORBInitializer &operator= (Client_ORBInitializer &&) = delete;

  Client_ORBInitializer (Client_ORBInitializer const &) = delete;
  Client_ORBInitializer (Client_ORBInitializer &&) = delete;
  Client_ORBInitializer &operator= (Client_ORBInitializer const &) = delete;
  Client_ORBInitializer &operator= (Client_ORBInitializer &&) = delete;

  void pre_init (PortableInterceptor::ORBInitInfo_ptr info) override;
  void post_init (PortableInterceptor::ORBInitInfo_ptr info) override;

  int pre_init_called {};
  int post_init_called {};
private:
  Client_ORBInitializer *second_ {};
};

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_CLIENT_ORB_INITIALIZER_H */
