#include "tao/SystemException.h"
#include <memory>
#include <cstring>
#include "tao/ORB_Constants.h"
#include "tao/CORBA_String.h"
#include "tao/CDR.h"
#include "tao/debug.h"
#include "tao/AnyTypeCode_Adapter.h"

#include "ace/Malloc.h"
#include "ace/SString.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_stdio.h"
#include "ace/Dynamic_Service.h"

#if !defined (ACE_LACKS_IOSTREAM_TOTALLY)
// Needed for ostream& operator<< (ostream &os, const CORBA::Exception &e)
// FUZZ: disable check_for_streams_include
#include "ace/streams.h"
#endif /* (ACE_LACKS_IOSTREAM_TOTALLY) */

#if !defined (__ACE_INLINE__)
# include "tao/SystemException.inl"
#endif /* __ACE_INLINE__ */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @name @c errno Encoding
 *
 * The @c errno encoding is located in the bottom 7 bits.
 */
/// @{
CORBA::ULong const TAO_UNSPECIFIED_MINOR_CODE        = 0x0U;
CORBA::ULong const TAO_ETIMEDOUT_MINOR_CODE          = 0x1U;
CORBA::ULong const TAO_ENFILE_MINOR_CODE             = 0x2U;
CORBA::ULong const TAO_EMFILE_MINOR_CODE             = 0x3U;
CORBA::ULong const TAO_EPIPE_MINOR_CODE              = 0x4U;
CORBA::ULong const TAO_ECONNREFUSED_MINOR_CODE       = 0x5U;
CORBA::ULong const TAO_ENOENT_MINOR_CODE             = 0x6U;
CORBA::ULong const TAO_EBADF_MINOR_CODE              = 0x7U;
CORBA::ULong const TAO_ENOSYS_MINOR_CODE             = 0x8U;
CORBA::ULong const TAO_EPERM_MINOR_CODE              = 0x9U;
CORBA::ULong const TAO_EAFNOSUPPORT_MINOR_CODE       = 0xAU;
CORBA::ULong const TAO_EAGAIN_MINOR_CODE             = 0xBU;
CORBA::ULong const TAO_ENOMEM_MINOR_CODE             = 0xCU;
CORBA::ULong const TAO_EACCES_MINOR_CODE             = 0xDU;
CORBA::ULong const TAO_EFAULT_MINOR_CODE             = 0xEU;
CORBA::ULong const TAO_EBUSY_MINOR_CODE              = 0xFU;
CORBA::ULong const TAO_EEXIST_MINOR_CODE             = 0x10U;
CORBA::ULong const TAO_EINVAL_MINOR_CODE             = 0x11U;
CORBA::ULong const TAO_ECOMM_MINOR_CODE              = 0x12U;
CORBA::ULong const TAO_ECONNRESET_MINOR_CODE         = 0x13U;
CORBA::ULong const TAO_ENOTSUP_MINOR_CODE            = 0x14U;
// *Don't* use TAO_<errno>_MINOR_CODE greater than 0x7FU!
/// @}

// ****************************************************************

CORBA::SystemException::SystemException ()
  : minor_ (0),
    completed_ (CORBA::COMPLETED_NO)
{
}

CORBA::SystemException::SystemException (char const *repository_id,
                                         char const *local_name,
                                         CORBA::ULong code,
                                         CORBA::CompletionStatus completed)
  : CORBA::Exception (repository_id,
                      local_name),
    minor_ (code),
    completed_ (completed)
{
}

CORBA::SystemException::SystemException (CORBA::ULong code,
                                         CORBA::CompletionStatus completed)
  : minor_ (code),
    completed_ (completed)
{
}

CORBA::SystemException::SystemException (CORBA::SystemException const &src)
  : CORBA::Exception (src),
    minor_ (src.minor_),
    completed_ (src.completed_)
{
}

CORBA::SystemException &
CORBA::SystemException::operator= (CORBA::SystemException const &src)
{
  if (this != std::addressof (src))
    {
      this->Exception::operator= (src);

      this->minor_ = src.minor_;
      this->completed_ = src.completed_;
    }

  return *this;
}

void
CORBA::SystemException::_tao_encode (TAO_OutputCDR &cdr) const
{
  if (cdr.write_string (this->_rep_id ())
      && cdr.write_ulong (this->minor ())
      && cdr.write_ulong (this->completed ()))
    {
      return;
    }

  throw ::CORBA::MARSHAL ();
}

void
CORBA::SystemException::_tao_decode (TAO_InputCDR &cdr)
{
  // The string is read by the caller, to determine the exact type of
  // the exception.  We just decode the fields...
  // cdr.read_string (this->id ());
  CORBA::ULong tmp;

  if (cdr.read_ulong (this->minor_)
      && cdr.read_ulong (tmp))
    {
      this->completed_ = CORBA::CompletionStatus (tmp);
      return;
    }

  throw ::CORBA::MARSHAL ();
}

CORBA::ULong
CORBA::SystemException::_tao_errno (int errno_value)
{
  switch (errno_value)
    {
    case 0:
      return TAO_UNSPECIFIED_MINOR_CODE;
    case ETIMEDOUT:
      return TAO_ETIMEDOUT_MINOR_CODE;
    case ENFILE:
      return TAO_ENFILE_MINOR_CODE;
    case EPIPE:
      return TAO_EPIPE_MINOR_CODE;
    case ECONNREFUSED:
      return TAO_ECONNREFUSED_MINOR_CODE;
    case ENOENT:
      return TAO_ENOENT_MINOR_CODE;
    case EMFILE:
      return TAO_EMFILE_MINOR_CODE;
    case EBADF:
      return TAO_EBADF_MINOR_CODE;
    case EPERM:
      return TAO_EPERM_MINOR_CODE;
    case EINVAL:
      return TAO_EINVAL_MINOR_CODE;
#if (ENOSYS != EFAULT)
    case ENOSYS:
      return TAO_ENOSYS_MINOR_CODE;
#endif /* ENOSYS != EFAULT */
    case EAFNOSUPPORT:
      return TAO_EAFNOSUPPORT_MINOR_CODE;
    case EAGAIN:
      return TAO_EAGAIN_MINOR_CODE;
    case ENOMEM:
      return TAO_ENOMEM_MINOR_CODE;
    case EACCES:
      return TAO_EACCES_MINOR_CODE;
    case EFAULT:
      return TAO_EFAULT_MINOR_CODE;
    case EBUSY:
      return TAO_EBUSY_MINOR_CODE;
    case EEXIST:
      return TAO_EEXIST_MINOR_CODE;
    case ECOMM:
      return TAO_ECOMM_MINOR_CODE;
    case ECONNRESET:
      return TAO_ECONNRESET_MINOR_CODE;
#if (ENOTSUP != ENOSYS)
    case ENOTSUP:
      return TAO_ENOTSUP_MINOR_CODE;
#endif /* ENOSYS != EFAULT */
    default:
      // Mask off bottom 7 bits and return them.
      return errno_value & 0x7FU;
    }
}

CORBA::Exception *
CORBA::SystemException::_tao_duplicate () const
{
  return nullptr;
}

CORBA::ULong
CORBA::SystemException::_tao_minor_code (u_int location, int errno_value)
{
  return
    TAO::VMCID
    | location
    | _tao_errno (errno_value);
}

void
CORBA::SystemException::_tao_print_system_exception (FILE *) const
{
  TAOLIB_ERROR ((LM_ERROR,
              ACE_TEXT("(%P|%t) system exception, ID '%C'\n"),
              this->_info ().c_str ()));
}

ACE_CString
CORBA::SystemException::_info () const
{
  // @@ there are a few other "user exceptions" in the CORBA scope,
  // they're not all standard/system exceptions ... really need to
  // either compare exhaustively against all those IDs (yeech) or
  // (preferably) to represent the exception type directly in the
  // exception value so it can be queried.

  ACE_CString info = "system exception, ID '";
  info += this->_rep_id ();
#if defined (TAO_SUPPRESS_NEW_LINE_IN_EXCEPTION_LOGGING)
  info += "'; ";
#else
  info += "'\n";
#endif

  CORBA::ULong const VMCID = this->minor () & 0xFFFFF000u;

  if (VMCID == TAO::VMCID)
    {
      // @@ Move the following code to a subroutine, it is too long already!
      char const *location {};
      switch (this->minor () & 0x00000F80u)
        {
        case TAO_INVOCATION_LOCATION_FORWARD_MINOR_CODE:
          location = "location forward failed";
          break;
        case TAO_INVOCATION_SEND_REQUEST_MINOR_CODE:
          location = "send request failed";
          break;
        case TAO_POA_DISCARDING:
          location = "poa in discarding state";
          break;
        case TAO_POA_HOLDING:
          location = "poa in holding state";
          break;
        case TAO_POA_INACTIVE:
          location = "poa in inactive state";
          break;
        case TAO_UNHANDLED_SERVER_CXX_EXCEPTION:
          location = "unhandled c++ exception in server side";
          break;
        case TAO_INVOCATION_RECV_REQUEST_MINOR_CODE:
          location = "failed to recv request response";
          break;
        case TAO_CONNECTOR_REGISTRY_NO_USABLE_PROTOCOL:
          location = "all protocols failed to parse the IOR";
          break;
        case TAO_MPROFILE_CREATION_ERROR:
          location = "error during MProfile creation";
          break;
        case TAO_TIMEOUT_CONNECT_MINOR_CODE:
          location = "timeout during connect";
          break;
        case TAO_TIMEOUT_SEND_MINOR_CODE:
          location = "timeout during send";
          break;
        case TAO_TIMEOUT_RECV_MINOR_CODE:
          location = "timeout during recv";
          break;
        case TAO_IMPLREPO_MINOR_CODE:
          location = "implrepo server exception";
          break;
        case TAO_ACCEPTOR_REGISTRY_OPEN_LOCATION_CODE:
          location = "endpoint initialization failure in Acceptor Registry";
          break;
        case TAO_ORB_CORE_INIT_LOCATION_CODE:
          location = "ORB Core initialization failed";
          break;
        case TAO_POLICY_NARROW_CODE:
          location = "Failure when narrowing a Policy";
          break;
        case TAO_GUARD_FAILURE:
          location = "Failure when trying to acquire a guard/monitor";
          break;
        case TAO_POA_BEING_DESTROYED:
          location = "POA has been destroyed or is currently being destroyed";
          break;
        case TAO_AMH_REPLY_LOCATION_CODE:
          location = "Failure when trying to send AMH reply";
          break;
        case TAO_RTCORBA_THREAD_CREATION_LOCATION_CODE:
          location = "Failure in thread creation for RTCORBA thread pool";
          break;
        default:
          location = "unknown location";
        }

      char const *errno_indication {};
      char unknown_errno [255];
      CORBA::ULong const minor_code = this->minor () & 0x7FU;
      switch (minor_code)
        {
        case TAO_UNSPECIFIED_MINOR_CODE:
          errno_indication = "unspecified errno";
          break;
        case TAO_ETIMEDOUT_MINOR_CODE:
          errno_indication = "ETIMEOUT";
          break;
        case TAO_ENFILE_MINOR_CODE:
          errno_indication = "ENFILE";
          break;
        case TAO_EMFILE_MINOR_CODE:
          errno_indication = "EMFILE";
          break;
        case TAO_EPIPE_MINOR_CODE:
          errno_indication = "EPIPE";
          break;
        case TAO_ECONNREFUSED_MINOR_CODE:
          errno_indication = "ECONNREFUSED";
          break;
        case TAO_ENOENT_MINOR_CODE:
          errno_indication = "ENOENT";
          break;
        case TAO_EBADF_MINOR_CODE:
          errno_indication = "EBADF";
          break;
        case TAO_ENOSYS_MINOR_CODE:
          errno_indication = "ENOSYS";
          break;
        case TAO_EPERM_MINOR_CODE:
          errno_indication = "EPERM";
          break;
        case TAO_EAFNOSUPPORT_MINOR_CODE:
          errno_indication = "EAFNOSUPPORT";
          break;
        case TAO_EAGAIN_MINOR_CODE:
          errno_indication = "EAGAIN";
          break;
        case TAO_ENOMEM_MINOR_CODE:
          errno_indication = "ENOMEM";
          break;
        case TAO_EACCES_MINOR_CODE:
          errno_indication = "EACCES";
          break;
        case TAO_EFAULT_MINOR_CODE:
          errno_indication = "EFAULT";
          break;
        case TAO_EBUSY_MINOR_CODE:
          errno_indication = "EBUSY";
          break;
        case TAO_EEXIST_MINOR_CODE:
          errno_indication = "EEXIST";
          break;
        case TAO_EINVAL_MINOR_CODE:
          errno_indication = "EINVAL";
          break;
        case TAO_ECOMM_MINOR_CODE:
          errno_indication = "ECOMM";
          break;
        case TAO_ECONNRESET_MINOR_CODE:
          errno_indication = "ECONNRESET";
          break;
        case TAO_ENOTSUP_MINOR_CODE:
          errno_indication = "ENOTSUP";
          break;
        default:
          {
            // 7 bits of some other errno.
            ACE_OS::sprintf (unknown_errno,
                             "low 7 bits of errno: %3u %s",
                             minor_code, ACE_OS::strerror (minor_code));

            errno_indication = unknown_errno;
          }
        }

      char buffer[BUFSIZ];
      ACE_OS::sprintf (buffer,
                       "TAO exception, "
                       "minor code = %x (%s; %s), "
#if defined (TAO_SUPPRESS_NEW_LINE_IN_EXCEPTION_LOGGING)
                       "completed = %s; ",
#else
                       "completed = %s\n",
#endif
                       minor_code,
                       location,
                       errno_indication,
                       (completed () == CORBA::COMPLETED_YES) ? "YES" :
                       (completed () == CORBA::COMPLETED_NO) ? "NO" :
                       (completed () == CORBA::COMPLETED_MAYBE) ? "MAYBE" :
                       "garbage");

      info += buffer;
    }
  else if (VMCID == CORBA::OMGVMCID)
    {
      CORBA::ULong const minor_code = this->minor () & 0xFFFU;

      char const *minor_description {};

      if (minor_code > 0)
        {
          minor_description =
            CORBA::SystemException::_tao_get_omg_exception_description (
              *this,
              minor_code);
        }
      else
        {
          minor_description = "*unknown description*";
        }

      char buffer[BUFSIZ];
      ACE_OS::sprintf (buffer,
                       "OMG minor code (%d), "
                       "described as '%s', "
#if defined (TAO_SUPPRESS_NEW_LINE_IN_EXCEPTION_LOGGING)
                       "completed = %s; ",
#else
                       "completed = %s\n",
#endif
                       minor_code,
                       minor_description,
                       (completed () == CORBA::COMPLETED_YES) ? "YES" :
                       (completed () == CORBA::COMPLETED_NO) ? "NO" :
                       (completed () == CORBA::COMPLETED_MAYBE) ? "MAYBE" :
                       "garbage");

      info += buffer;
    }
  else
    {
      char buffer[BUFSIZ];
      ACE_OS::sprintf (buffer,
                       "Unknown vendor minor code id (%x), "
#if defined (TAO_SUPPRESS_NEW_LINE_IN_EXCEPTION_LOGGING)
                       "minor code = %x, completed = %s; ",
#else
                       "minor code = %x, completed = %s\n",
#endif
                       VMCID,
                       this->minor (),  // Use the raw minor code
                       (completed () == CORBA::COMPLETED_YES) ? "YES" :
                       (completed () == CORBA::COMPLETED_NO) ? "NO" :
                       (completed () == CORBA::COMPLETED_MAYBE) ? "MAYBE" :
                       "garbage");

      info += buffer;
    }

  return info;
}

char const *
CORBA::SystemException::_tao_get_omg_exception_description (
  CORBA::SystemException const &exc,
  CORBA::ULong minor_code)
{
#ifndef ACE_NDEBUG

  static char const *UNKNOWN_TABLE[] =
    {
      "Unlisted user exception received by client.",    // 1
      "Non-standard SystemException not supported.",    // 2
      "An unknown user exception received by a portable interceptor." // 3
    };

  static char const *BAD_PARAM_TABLE[] =
    {
      "Failure to register, unregister, or lookup value factory.", // 1
      "RID already defined in IFR.",                               // 2
      "Name already used in the context in IFR.",                  // 3
      "Target is not a valid container.",                          // 4
      "Name clash in inherited context.",                          // 5
      "Incorrect type for abstract interface.",                    // 6
      "string_to_object conversion failed due to a bad scheme name.", // 7
      "string_to_object conversion failed due to a bad address.",  // 8
      "string_to_object conversion failed due to a bad schema specific part.",// 9
      "string_to_object conversion failed due to non specific reason.", // 10
      "Attempt to derive abstract interface from non-abstract base interface in the Interface Repository.", // 11
      "Attempt to let a ValueDef support more than one non-abstract interface in the Interface Repository.", // 12
      "Attempt to use an incomplete TypeCode as a parameter.",     // 13
      "Invalid object id passed to POA::create_reference_by_id.",  // 14
      "Bad name argument in TypeCode operation.",                  // 15
      "Bad RepositoryId argument in TypeCode operation.",          // 16
      "Invalid member name in TypeCode operation.",                 // 17
      "Duplicate label value in create_union_tc.",                 // 18
      "Incompatible TypeCode of label and discriminator in create_union_tc.", // 19
      "Supplied discriminator type illegitimate in create_union_tc.", // 20
      "Any passed to ServerRequest::set_exception does not contain an exception.", // 21
      "Unlisted user exception passed to ServerRequest::set_exception", // 22
      "wchar transmission code set not in service context.",       // 23
      "Service context is not in OMG-defined range.",              // 24
      "Enum value out of range.",                                  // 25
      "Invalid service context Id in portable interceptor.",       // 26
      "Attempt to call register_initial_reference with a null Object.", // 27
      "Invalid component Id in portable interceptor.",             // 28
      "Invalid profile Id in portable interceptor.",               // 29
      "Two or more Policy objects with the same PolicyType value supplied to Object::set_policy_overrides or PolicyManager::set_policy_overrides.", // 30
      "Attempt to define a oneway operation with non-void result, out or inout parameters or user exceptions.", // 31
      "DII asked to create request for an implicit operation.",     // 32,
      "An OTS/XA integration xa_ call returned XAER_INVAL.",        // 33
      "Union branch modifier called with bad case label discriminator.", // 34
      "Illegal IDL context property name.",   // 35
      "Illegal IDL property search string.",  // 36
      "Illegal IDL context name.",            // 37
      "Non-empty IDL context.",               // 38
      "Unsupported RMI/IDL customer value type stream format.",  // 39
      "ORB output stream does not support ValueOutputStream interface.", // 40
      "ORB input stream does not support ValueInputStream interface.",    // 41
      "Character support limited to ISO 8859-1 for this object reference", // 42
      "Attempt to add a Pollable to a second PollableSet." // 43
    };

  static char const *IMP_LIMIT_TABLE[] =
    {
      "Unable to use any profile in IOR." // 1
    };

  static char const *INITIALIZE_TABLE[] =
    {
      "Priority range too restricted for ORB." // 1
    };

  static char const *INV_OBJREF_TABLE[] =
    {
      "wchar Code Set support not specified.", // 1
      "Codeset component required for type using wchar or wstring data." // 2
    };

  static char const *MARSHAL_TABLE[] =
    {
      "Unable to locate value factory.",  // 1
      "ServerRequest::set_result called before ServerRequest::ctx when the operation IDL contains a context clause.", // 2
      "NVList passed to ServerRequest::arguments does not describe all parameters passed by client.", // 3
      "Attempt to marshal Local object.", // 4
      "wchar or wstring data erroneously sent by client over GIOP 1.0 connection.", // 5
      "wchar or wstring data erroneously returned by server over GIOP 1.0 connection.", //6
      "Unsupported RMI/IDL custom value type stream format.", // 7
      "Custom data not compatible with ValueHandler read operation.", // 8
      "Codeset service contexts with different values received on the same connection." // 9

    };

  static char const *BAD_TYPECODE_TABLE[] =
    {
      "Attempt to marshal incomplete TypeCode.",              // 1
      "Member type code illegitimate in TypeCode operation.", // 2
      "Illegal parameter type."                               // 3
    };

  static char const *NO_IMPLEMENT_TABLE[] =
    {
      "Missing local value implementation.",        // 1
      "Incompatible value implementation version.", // 2
      "Unable to use any profile in IOR.",          // 3
      "Attempt to use DII on Local object.",        // 4
      "Biomolecular Sequence Analysis iterator cannot be reset.",         // 5
      "Biomolecular Sequence Analysis metadata is not available as XML.", // 6
      "Genomic Maps iterator cannot be rest.",       // 7
      "Operation not implemented in local object"   // 8
    };

  static char const *NO_RESOURCES_TABLE[] =
    {
      "Portable Interceptor operation not support in this binding.", // 1
      "No connection for request's priority."                        // 2
    };

  static char const *BAD_INV_ORDER_TABLE[] =
    {
      "Dependency exists in IFR preventing destruction of this object", // 1
      "Attempt to destroy indestructible objects in IFR.", // 2
      "Operation would deadlock.",                         // 3
      "ORB has shutdown.",                                 // 4
      "Attempt to invoke \"send\" or \"invoke\" operation of the same \"Request\" object more than once.", // 5
      "Attempt to set a servant manager after one has already been set.", // 6
      "ServerRequest::arguments called more than once or after a call to ServerRequest::set_exception.", // 7
      "ServerRequest::ctx called more than once or before ServerRequest::arguments or after ServerRequest::ctx, ServerRequest::set_result or ServerRequest::set_exception.", // 8
      "ServerRequest::set_result called more than once or before ServerRequest::arguments or after ServerRequest::set_result or ServerRequest::set_exception.", // 9
      "Attempt to send a DII request after it was sent previously.", // 10
      "Attempt to poll a DII request or to retrieve its result before the request was sent.", // 11
      "Attempt to poll a DII request or to retrieve its result after the result was retrieved previously.", // 12
      "Attempt to poll a synchronous DII request or to retrieve results from a synchronous DII request.", // 13
      "Invalid portable interceptor call",                 // 14
      "Service context add failed in portable interceptor because a service context with the given id already exists.", // 15
      "Registration of PolicyFactory failed because a factory already exists for the given type.", // 16
      "POA cannot create POAs while undergoing destruction.", // 17
      "Attempt to reassign priority.", // 18
      "An OTS/XA integration xa_start call returned XAER_OUTSIDE.", // 19
      "An OTS/XA integration xa_call returned XAER_PROTO.", // 20
      "Transaction context of request & client threads do not match in interceptor.", // 21
      "Poller has not returned any response yet.", // 22
      "Registration of TaggedProfileFactory failed because a factory already exists for the given id.", // 23
      "Registration of TaggedComponentFactory failed because a factory already exists for the given id.", // 24
       "Iteration has no more elements.", // 25
       "Invocation of this operation not allowed in post_init." // 26
    };

  static char const *TRANSIENT_TABLE[] =
    {
      "Request discarded because of resource exhaustion in POA, or because POA is in discarding state.", // 1
      "No usable profile in IOR.",                            // 2
      "Request cancelled.",                                   // 3
      "POA destroyed."                                        // 4
    };

  static char const *OBJ_ADAPTER_TABLE[] =
    {
      "System exception in AdapterActivator::unknown_adapter.",              // 1
      "Incorrect servant type returned by servant manager",     // 2
      "No default servant available [POA policy].",             // 3
      "No servant manager available [POA policy].",             // 4
      "Violation of POA policy by ServantActivator::incarnate.",// 5
      "Exception in PortableInterceptor::IORInterceptor.components_established.", // 6
      "Null servant returned by servant manager."               // 7
    };

  static char const *DATA_CONVERSION_TABLE[] =
    {
      "Character does not map to negotiated transmission code set.", // 1
      "Failure of PriorityMapping object."                           // 2
    };

  static char const *OBJECT_NOT_EXIST_TABLE[] =
    {
      "Attempt to pass an unactivated (unregistered) value as an object reference.", // 1
      "Failed to create or locate Object Adapter.", // 2
      "Biomolecular Sequence Analysis Service is no longer available.", // 3
      "Object Adapter inactive.", // 4
      "This Poller has already delivered a reply to some client." // 5
    };

  static char const *INV_POLICY_TABLE[] =
    {
      "Unable to reconcile IOR specified policy with the effective policy override.", // 1
      "Invalid PolicyType.", // 2
      "No PolicyFactory has been registered for the given PolicyType." // 3
    };

  static char const *ACTIVITY_COMPLETED_TABLE[] =
    {
      "Activity context completed through timeout, or in some way other then requested." // 1
    };

  static char const *ACTIVITY_REQUIRED_TABLE[] =
    {
      "Calling thread lacks required activity context." // 1
    };

  static char const *BAD_OPERATION_TABLE[] =
    {
      "ServantManager returned wrong servant type.", // 1
      "Operation or attribute not known to target object." // 2
    };

  static char const *BAD_CONTEXT_TABLE[] =
    {
      "IDL context not found.", // 1
      "No matching IDL context property." // 2
    };

  static char const *CODESET_INCOMPATIBLE_TABLE[] =
    {
      "Codeset negotiation failed.", // 1
      "Codeset delivered in CodeSetContext is not supported by server as transmission codeset." // 2
    };

  static char const *INTF_REPOS_TABLE[] =
    {
      "Interface Repository not available.", // 1
      "No entry for requested interface in Interface Repository." // 2
    };

  static char const *TIMEOUT_TABLE[] =
    {
      "Reply is not available in the Poller by the timeout set for it.", // 1
      "End time specified in RequestEndTimePolicy or RelativeRequestTimeoutPolicy has expired.", // 2
      "End time specified in ReplyEndTimePolicy or RelativeReplyTimeoutPolicy has expired." // 3
    };

  if (minor_code == 0)
  {
    return "*unknown description*";
  }

  --minor_code;  // Adjust to match table offset.

  CORBA::UNKNOWN const * unknown_exception =
    dynamic_cast <CORBA::UNKNOWN const *> (std::addressof (exc));
  if (unknown_exception != nullptr
      && minor_code < sizeof UNKNOWN_TABLE / sizeof (char *))
  {
    return UNKNOWN_TABLE[minor_code];
  }

  CORBA::BAD_PARAM const * bad_param__exception =
    dynamic_cast <CORBA::BAD_PARAM const *> (std::addressof (exc));
  if (bad_param__exception != nullptr
      && minor_code < sizeof BAD_PARAM_TABLE / sizeof (char *))
  {
    return BAD_PARAM_TABLE[minor_code];
  }

  CORBA::IMP_LIMIT const * imp_limit_exception =
    dynamic_cast <CORBA::IMP_LIMIT const *> (std::addressof (exc));
  if (imp_limit_exception != nullptr
      && minor_code < sizeof IMP_LIMIT_TABLE / sizeof (char *))
  {
    return IMP_LIMIT_TABLE[minor_code];
  }

  CORBA::INITIALIZE const * initialize_exception =
    dynamic_cast <CORBA::INITIALIZE const *> (std::addressof (exc));
  if (initialize_exception != nullptr
      && minor_code < sizeof INITIALIZE_TABLE / sizeof (char *))
  {
    return INITIALIZE_TABLE[minor_code];
  }

  CORBA::INV_OBJREF const * inv_objref_exception =
    dynamic_cast <CORBA::INV_OBJREF const *> (std::addressof (exc));
  if (inv_objref_exception != nullptr
      && minor_code < sizeof INV_OBJREF_TABLE / sizeof (char *))
  {
    return INV_OBJREF_TABLE[minor_code];
  }

  CORBA::MARSHAL const * marshal_exception =
    dynamic_cast <CORBA::MARSHAL const *> (std::addressof (exc));
  if (marshal_exception != nullptr
      && minor_code < sizeof MARSHAL_TABLE / sizeof (char *))
  {
    return MARSHAL_TABLE[minor_code];
  }

  CORBA::BAD_TYPECODE const * bad_typecode_exception =
    dynamic_cast <CORBA::BAD_TYPECODE const *> (std::addressof (exc));
  if (bad_typecode_exception != nullptr
      && minor_code < sizeof BAD_TYPECODE_TABLE / sizeof (char *))
  {
    return BAD_TYPECODE_TABLE[minor_code];
  }

  CORBA::NO_IMPLEMENT const * no_implement_exception =
    dynamic_cast <CORBA::NO_IMPLEMENT const *> (std::addressof (exc));
  if (no_implement_exception != nullptr
      && minor_code < sizeof NO_IMPLEMENT_TABLE / sizeof (char *))
  {
    return NO_IMPLEMENT_TABLE[minor_code];
  }

  CORBA::NO_RESOURCES const * no_resource_exception =
    dynamic_cast <CORBA::NO_RESOURCES const *> (std::addressof (exc));
  if (no_resource_exception != nullptr
      && minor_code < sizeof NO_RESOURCES_TABLE / sizeof (char *))
  {
    return NO_RESOURCES_TABLE[minor_code];
  }

  CORBA::BAD_INV_ORDER const * bad_inv_order_exception =
    dynamic_cast <CORBA::BAD_INV_ORDER const *> (std::addressof (exc));
  if (bad_inv_order_exception != nullptr
      && minor_code < sizeof BAD_INV_ORDER_TABLE / sizeof (char *))
  {
    return BAD_INV_ORDER_TABLE[minor_code];
  }

  CORBA::TRANSIENT const * transient_exception =
    dynamic_cast <CORBA::TRANSIENT const *> (std::addressof (exc));
  if (transient_exception != nullptr
      && minor_code < sizeof TRANSIENT_TABLE / sizeof (char *))
  {
    return TRANSIENT_TABLE[minor_code];
  }

  CORBA::OBJ_ADAPTER const * obj_adapter_exception =
    dynamic_cast <CORBA::OBJ_ADAPTER const *> (std::addressof (exc));
  if (obj_adapter_exception != nullptr
      && minor_code < sizeof OBJ_ADAPTER_TABLE / sizeof (char *))
  {
    return OBJ_ADAPTER_TABLE[minor_code];
  }

  CORBA::DATA_CONVERSION const * data_conversion_exception =
    dynamic_cast <CORBA::DATA_CONVERSION const *> (std::addressof (exc));
  if (data_conversion_exception != nullptr
      && minor_code < sizeof DATA_CONVERSION_TABLE / sizeof (char *))
  {
    return DATA_CONVERSION_TABLE[minor_code];
  }

  CORBA::OBJECT_NOT_EXIST const * object_not_exist_exception =
    dynamic_cast <CORBA::OBJECT_NOT_EXIST const *> (std::addressof (exc));
  if (object_not_exist_exception != nullptr
      && minor_code < sizeof OBJECT_NOT_EXIST_TABLE / sizeof (char *))
  {
    return OBJECT_NOT_EXIST_TABLE[minor_code];
  }

  CORBA::INV_POLICY const * inv_policy_exception =
    dynamic_cast <CORBA::INV_POLICY const *> (std::addressof (exc));
  if (inv_policy_exception != nullptr
      && minor_code < sizeof INV_POLICY_TABLE / sizeof (char *))
  {
    return INV_POLICY_TABLE[minor_code];
  }

  CORBA::ACTIVITY_COMPLETED const * activity_completed_exception =
    dynamic_cast <CORBA::ACTIVITY_COMPLETED const *> (std::addressof (exc));
  if (activity_completed_exception != nullptr
      && minor_code < sizeof ACTIVITY_COMPLETED_TABLE / sizeof (char *))
  {
    return ACTIVITY_COMPLETED_TABLE[minor_code];
  }

  CORBA::ACTIVITY_REQUIRED const * activity_required_exception =
    dynamic_cast <CORBA::ACTIVITY_REQUIRED const *> (std::addressof (exc));
  if (activity_required_exception != nullptr
      && minor_code < sizeof ACTIVITY_REQUIRED_TABLE / sizeof (char *))
  {
    return ACTIVITY_REQUIRED_TABLE[minor_code];
  }

  CORBA::BAD_OPERATION const * bad_operation_exception =
    dynamic_cast <CORBA::BAD_OPERATION const *> (std::addressof (exc));
  if (bad_operation_exception != nullptr
      && minor_code < sizeof BAD_OPERATION_TABLE / sizeof (char *))
  {
    return BAD_OPERATION_TABLE[minor_code];
  }

  CORBA::BAD_CONTEXT const * bad_context_exception =
    dynamic_cast <CORBA::BAD_CONTEXT const *> (std::addressof (exc));
  if (bad_context_exception != nullptr
      && minor_code < sizeof BAD_CONTEXT_TABLE / sizeof (char *))
  {
    return BAD_CONTEXT_TABLE[minor_code];
  }

  CORBA::CODESET_INCOMPATIBLE const * codeset_incompatible_exception =
    dynamic_cast <CORBA::CODESET_INCOMPATIBLE const *> (std::addressof (exc));
  if (codeset_incompatible_exception != nullptr
      && minor_code < sizeof CODESET_INCOMPATIBLE_TABLE / sizeof (char *))
  {
    return CODESET_INCOMPATIBLE_TABLE[minor_code];
  }

  CORBA::INTF_REPOS const * intf_repos_exception =
    dynamic_cast <CORBA::INTF_REPOS const *> (std::addressof (exc));
  if (intf_repos_exception != nullptr
      && minor_code < sizeof INTF_REPOS_TABLE / sizeof (char *))
  {
    return INTF_REPOS_TABLE[minor_code];
  }

  CORBA::TIMEOUT const * timeout_exception =
    dynamic_cast <CORBA::TIMEOUT const *> (std::addressof (exc));
  if (timeout_exception != nullptr
      && minor_code < sizeof TIMEOUT_TABLE / sizeof (char *))
  {
    return TIMEOUT_TABLE[minor_code];
  }

#else
  ACE_UNUSED_ARG (exc);
  ACE_UNUSED_ARG (minor_code);
#endif  /* !ACE_NDEBUG */

  return "*unknown description*";
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (THREAD_CANCELLED)
#undef THREAD_CANCELLED
#endif /* THREAD_CANCELLED */

// List of standard/system exceptions ... used to create static
// storage for their typecodes, then later to initialize that storage
// using the routine above. (It's just too painful to init these
// typecodes statically in all cases!)

#define STANDARD_EXCEPTION_LIST \
    TAO_SYSTEM_EXCEPTION (UNKNOWN) \
    TAO_SYSTEM_EXCEPTION (BAD_PARAM) \
    TAO_SYSTEM_EXCEPTION (NO_MEMORY) \
    TAO_SYSTEM_EXCEPTION (IMP_LIMIT) \
    TAO_SYSTEM_EXCEPTION (COMM_FAILURE) \
    TAO_SYSTEM_EXCEPTION (INV_OBJREF) \
    TAO_SYSTEM_EXCEPTION (OBJECT_NOT_EXIST) \
    TAO_SYSTEM_EXCEPTION (NO_PERMISSION) \
    TAO_SYSTEM_EXCEPTION (INTERNAL) \
    TAO_SYSTEM_EXCEPTION (MARSHAL) \
    TAO_SYSTEM_EXCEPTION (INITIALIZE) \
    TAO_SYSTEM_EXCEPTION (NO_IMPLEMENT) \
    TAO_SYSTEM_EXCEPTION (BAD_TYPECODE) \
    TAO_SYSTEM_EXCEPTION (BAD_OPERATION) \
    TAO_SYSTEM_EXCEPTION (NO_RESOURCES) \
    TAO_SYSTEM_EXCEPTION (NO_RESPONSE) \
    TAO_SYSTEM_EXCEPTION (PERSIST_STORE) \
    TAO_SYSTEM_EXCEPTION (BAD_INV_ORDER) \
    TAO_SYSTEM_EXCEPTION (TRANSIENT) \
    TAO_SYSTEM_EXCEPTION (FREE_MEM) \
    TAO_SYSTEM_EXCEPTION (INV_IDENT) \
    TAO_SYSTEM_EXCEPTION (INV_FLAG) \
    TAO_SYSTEM_EXCEPTION (INTF_REPOS) \
    TAO_SYSTEM_EXCEPTION (BAD_CONTEXT) \
    TAO_SYSTEM_EXCEPTION (OBJ_ADAPTER) \
    TAO_SYSTEM_EXCEPTION (DATA_CONVERSION) \
    TAO_SYSTEM_EXCEPTION (INV_POLICY) \
    TAO_SYSTEM_EXCEPTION (REBIND) \
    TAO_SYSTEM_EXCEPTION (TIMEOUT) \
    TAO_SYSTEM_EXCEPTION (TRANSACTION_UNAVAILABLE) \
    TAO_SYSTEM_EXCEPTION (TRANSACTION_MODE) \
    TAO_SYSTEM_EXCEPTION (TRANSACTION_REQUIRED) \
    TAO_SYSTEM_EXCEPTION (TRANSACTION_ROLLEDBACK) \
    TAO_SYSTEM_EXCEPTION (INVALID_TRANSACTION) \
    TAO_SYSTEM_EXCEPTION (CODESET_INCOMPATIBLE) \
    TAO_SYSTEM_EXCEPTION (BAD_QOS) \
    TAO_SYSTEM_EXCEPTION (INVALID_ACTIVITY) \
    TAO_SYSTEM_EXCEPTION (ACTIVITY_COMPLETED) \
    TAO_SYSTEM_EXCEPTION (ACTIVITY_REQUIRED) \
    TAO_SYSTEM_EXCEPTION (THREAD_CANCELLED)

static char const *repo_id_array[] = {
#define TAO_SYSTEM_EXCEPTION(name) \
                  (char *) "IDL:omg.org/CORBA/" #name ":1.0",
      STANDARD_EXCEPTION_LIST
#undef  TAO_SYSTEM_EXCEPTION
      nullptr
  };

// Since we add an extra element subtract 1
static CORBA::ULong const array_sz =
  (sizeof (repo_id_array) / sizeof (char const *)) - 1;

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO::excp_factory excp_array [] = {
#define TAO_SYSTEM_EXCEPTION(name) \
      &CORBA::name::_tao_create,
      STANDARD_EXCEPTION_LIST
#undef  TAO_SYSTEM_EXCEPTION
      nullptr
};

// Concrete SystemException constructors
#define TAO_SYSTEM_EXCEPTION(name) \
CORBA::name ::name () \
  :  CORBA::SystemException ("IDL:omg.org/CORBA/" #name ":1.0", \
                             #name, \
                             0, \
                             CORBA::COMPLETED_NO) \
{ \
} \
\
CORBA::name ::name (CORBA::ULong code, CORBA::CompletionStatus completed) \
  : CORBA::SystemException ("IDL:omg.org/CORBA/" #name ":1.0", \
                            #name, \
                            code, \
                            completed) \
{ \
}

STANDARD_EXCEPTION_LIST
#undef TAO_SYSTEM_EXCEPTION

#define TAO_SYSTEM_EXCEPTION(name) \
CORBA::TypeCode_ptr \
CORBA::name ::_tao_type () const \
{ \
  TAO_AnyTypeCode_Adapter *adapter = \
    ACE_Dynamic_Service<TAO_AnyTypeCode_Adapter>::instance ( \
        "AnyTypeCode_Adapter"); \
  if (adapter != nullptr) \
    return adapter->_tao_type_ ## name (); \
  else \
    { \
      TAOLIB_ERROR ((LM_ERROR, \
                  ACE_TEXT ("(%P|%t) %p\n"), \
                  ACE_TEXT ("Unable to find the ") \
                  ACE_TEXT ("AnyTypeCode Adapter instance"))); \
      return 0; \
    } \
}

STANDARD_EXCEPTION_LIST
#undef  TAO_SYSTEM_EXCEPTION

CORBA::SystemException *
TAO::create_system_exception (char const *id)
{
  for (CORBA::ULong i = 0; i < array_sz; ++i)
    {
      if (std::strcmp (id, repo_id_array[i]) == 0)
      {
        return (*(excp_array[i])) ();
      }
    }

  return nullptr;
}

#define TAO_SYSTEM_EXCEPTION(name) \
void \
CORBA::name ::_raise () const \
{ \
  throw *this; \
}

STANDARD_EXCEPTION_LIST
#undef TAO_SYSTEM_EXCEPTION

#define TAO_SYSTEM_EXCEPTION(name) \
CORBA::Exception * \
CORBA::name ::_tao_duplicate () const \
{ \
  CORBA::Exception * result {}; \
  ACE_NEW_RETURN (result, CORBA::name (*this), nullptr); \
  return result; \
}

STANDARD_EXCEPTION_LIST
#undef TAO_SYSTEM_EXCEPTION

#define TAO_SYSTEM_EXCEPTION(name) \
CORBA::SystemException * \
CORBA::name ::_tao_create () \
{ \
  CORBA::name *result {}; \
  ACE_NEW_RETURN (result, CORBA::name (), nullptr); \
  return result; \
}

STANDARD_EXCEPTION_LIST
#undef TAO_SYSTEM_EXCEPTION

TAO_END_VERSIONED_NAMESPACE_DECL
