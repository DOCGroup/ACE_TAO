#include "orbsvcs/Log_Macros.h"
#include "orbsvcs/FtRtEvent/EventChannel/Identification_Service.h"
#include "../Utils/UUID.h"
#include "ace/OS_NS_strings.h"
#include <cstring>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace FTRTEC {
  namespace {
    Identification_Service* service {};
    char const oid[] = "\xF8\xB3\xB1\xFE\xAC\xC6\x07\x11\x02\x0C\x02\x50\xEB\x05\x77\xD0";
  }

  Identification_Service::Identification_Service() = default;

  Identification_Service* Identification_Service::instance()
  {
    return service;
  }

  int Identification_Service::init(int argc, ACE_TCHAR* argv[])
  {
    if (service != nullptr)
    {
      return 0;
    }
    name_.length(1);
    name_[0].id = CORBA::string_dup("FT_EventService");

    while (argc > 1) {
      if ( ACE_OS::strcasecmp (argv[0], ACE_TEXT("-Object_ID")) == 0) {
        --argc; ++argv;
        if (argv[0][0] == '-')
          {
            continue;
          }
        else if (argv[0][0] != '$') {
          TAO_FtRt::UUID uuid(argv[0]);
          if (!uuid.is_valid())
          {
            ORBSVCS_ERROR_RETURN((LM_ERROR, "Invalid Object_ID\n"), -1);
          }
          object_id_.length(16);
          uuid.to_binary(&object_id_[0]);
        }
        --argc; ++argv;
      }
      else if (ACE_OS::strcasecmp (argv[0], ACE_TEXT("-Name")) ==0) {
        --argc; ++argv;
        if (argv[0][0] == '-')
          {
            continue;
          }
        else if (argv[0][0] != '$') {
          name_[0].id = CORBA::string_dup(ACE_TEXT_ALWAYS_CHAR(argv[0]));
        }
        --argc; ++argv;
      }
    }

    if (object_id_.length() == 0) {
      // assign an default value for object id
      object_id_.length(16);
      std::memcpy(&object_id_[0], oid, 16);
    }
    service = this;
    return 0;
  }

  FtRtecEventComm::ObjectId const& Identification_Service::object_id() const
  {
    return object_id_;
  }

  CosNaming::Name const& Identification_Service::name() const
  {
    return name_;
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL

ACE_FACTORY_NAMESPACE_DEFINE (
  TAO_FTRTEC,
  Identification_Service,
  FTRTEC::Identification_Service)

ACE_STATIC_SVC_DEFINE (
  Identification_Service,
  ACE_TEXT ("FTRTEC_Identification"),
  ACE_SVC_OBJ_T,
  &ACE_SVC_NAME (Identification_Service),
  ACE_Service_Type::DELETE_THIS
  | ACE_Service_Type::DELETE_OBJ,
  0)
