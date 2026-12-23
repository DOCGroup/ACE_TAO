#include "tao/FILE_Parser.h"

#if (TAO_HAS_FILE_PARSER == 1)

#include "tao/ORB.h"
#include "tao/Object.h"

#include "ace/Read_Buffer.h"
#include "ace/Log_Msg.h"
#include "ace/OS_NS_stdio.h"
#include <cstring>
#include <memory>

static const char file_prefix[] = "file:";

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

bool
TAO_FILE_Parser::match_prefix (char const *ior_string) const
{
  return (std::strncmp (ior_string,
                        ::file_prefix, sizeof (::file_prefix) - 1) == 0);
}

CORBA::Object_ptr
TAO_FILE_Parser::parse_string (char const *ior, CORBA::ORB_ptr orb)
{
  // Skip the prefix, we know it is there because this method in only
  // called if <match_prefix> returns 1.
  char const *filename =
    ior + sizeof (::file_prefix)+1;

  std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const file (
    ACE_OS::fopen (ACE_TEXT_CHAR_TO_TCHAR (filename), ACE_TEXT ("r")),
    &ACE_OS::fclose);

  if (file == nullptr)
  {
    return CORBA::Object::_nil ();
  }

  ACE_Read_Buffer reader (file.get ());

  ACE_Read_Buffer_Unique_Ptr const string (
    reader.read (), {reader.alloc ()});

  if (string == nullptr)
  {
    return CORBA::Object::_nil ();
  }

  return orb->string_to_object (string.get ());
}

ACE_STATIC_SVC_DEFINE (TAO_FILE_Parser,
                       ACE_TEXT ("FILE_Parser"),
                       ACE_SVC_OBJ_T,
                       &ACE_SVC_NAME (TAO_FILE_Parser),
                       ACE_Service_Type::DELETE_THIS |
                                  ACE_Service_Type::DELETE_OBJ,
                       0)

ACE_FACTORY_DEFINE (TAO, TAO_FILE_Parser)

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_FILE_PARSER == 1 */

