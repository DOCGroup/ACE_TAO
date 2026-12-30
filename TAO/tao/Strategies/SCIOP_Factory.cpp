#include "tao/Strategies/SCIOP_Factory.h"
#include <string>
#include "tao/Strategies/SCIOP_Acceptor.h"
#include "tao/Strategies/SCIOP_Connector.h"
#include "ace/OS_NS_strings.h"

#if TAO_HAS_SCIOP == 1

#include "tao/IOPC.h"

static char const prefix_[] = "sciop";

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_SCIOP_Protocol_Factory::TAO_SCIOP_Protocol_Factory ()
  :  TAO_Protocol_Factory (TAO_TAG_SCIOP_PROFILE)
{
}

int
TAO_SCIOP_Protocol_Factory::match_prefix (std::string const &prefix)
{
  // Check for the proper prefix for this protocol.
  return (ACE_OS::strcasecmp (prefix.c_str (), ::prefix_) == 0);
}

char const *
TAO_SCIOP_Protocol_Factory::prefix () const
{
  return ::prefix_;
}

char
TAO_SCIOP_Protocol_Factory::options_delimiter () const
{
  return '/';
}

TAO_Acceptor *
TAO_SCIOP_Protocol_Factory::make_acceptor ()
{
  TAO_Acceptor *acceptor {};

  ACE_NEW_RETURN (acceptor,
                  TAO_SCIOP_Acceptor,
                  nullptr);

  return acceptor;
}

int
TAO_SCIOP_Protocol_Factory::init (int /* argc */, ACE_TCHAR* /* argv */ [])
{
  return 0;
}

TAO_Connector *
TAO_SCIOP_Protocol_Factory::make_connector ()
{
  TAO_Connector *connector {};

  ACE_NEW_RETURN (connector,
                  TAO_SCIOP_Connector,
                  nullptr);
  return connector;
}

int
TAO_SCIOP_Protocol_Factory::requires_explicit_endpoint () const
{
  return 1;
}

ACE_STATIC_SVC_DEFINE (TAO_SCIOP_Protocol_Factory,
                       ACE_TEXT ("SCIOP_Factory"),
                       ACE_SVC_OBJ_T,
                       &ACE_SVC_NAME (TAO_SCIOP_Protocol_Factory),
                       ACE_Service_Type::DELETE_THIS |
                                  ACE_Service_Type::DELETE_OBJ,
                       0)

ACE_FACTORY_DEFINE (TAO, TAO_SCIOP_Protocol_Factory)

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_SCIOP == 1 */
