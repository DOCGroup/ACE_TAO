// -*- C++ -*-
#include "Forward_Interceptor.h"
#include "ace/OS_NS_string.h"

CORBA::Object_var Forward_Interceptor::target_;
bool Forward_Interceptor::forwarded_ = false;

char *
Forward_Interceptor::name ()
{
  return CORBA::string_dup ("Forward_Interceptor");
}

void
Forward_Interceptor::destroy ()
{
  target_ = CORBA::Object::_nil ();
}

void
Forward_Interceptor::send_request (PortableInterceptor::ClientRequestInfo_ptr)
{
}

void
Forward_Interceptor::send_poll (PortableInterceptor::ClientRequestInfo_ptr)
{
}

void
Forward_Interceptor::receive_reply (PortableInterceptor::ClientRequestInfo_ptr)
{
}

void
Forward_Interceptor::receive_exception (PortableInterceptor::ClientRequestInfo_ptr)
{
}

void
Forward_Interceptor::receive_other (PortableInterceptor::ClientRequestInfo_ptr ri)
{
  // A deferred request reaches receive_other once it has been sent.
  CORBA::String_var const op = ri->operation ();
  if (!forwarded_ &&
      !CORBA::is_nil (target_.in ()) &&
      ACE_OS::strcmp (op.in (), "name") == 0)
    {
      forwarded_ = true;
      throw PortableInterceptor::ForwardRequest (target_.in ());
    }
}

void
Forward_Interceptor::forward_to (CORBA::Object_ptr target)
{
  target_ = CORBA::Object::_duplicate (target);
}

bool
Forward_Interceptor::forwarded ()
{
  return forwarded_;
}

void
Forward_ORBInitializer::pre_init (PortableInterceptor::ORBInitInfo_ptr)
{
}

void
Forward_ORBInitializer::post_init (PortableInterceptor::ORBInitInfo_ptr info)
{
  PortableInterceptor::ClientRequestInterceptor_ptr interceptor =
    PortableInterceptor::ClientRequestInterceptor::_nil ();
  ACE_NEW_THROW_EX (interceptor,
                    Forward_Interceptor,
                    CORBA::NO_MEMORY ());

  PortableInterceptor::ClientRequestInterceptor_var const owner = interceptor;

  info->add_client_request_interceptor (owner.in ());
}
