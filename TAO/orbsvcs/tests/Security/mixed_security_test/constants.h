/**
 * @file constants.h
 * @brief Set of constants shared between client and server
 * @author Chris Cleeland <cleeland@ociweb.com>
 */

#ifndef SECURE_INVOCATION_CONSTANTS_H
#define SECURE_INVOCATION_CONSTANTS_H

#include "ace/ace_wchar.h"

namespace TAO_Mixed_Security_Test
{
  inline constexpr char const *cert_file = "cacert.pem";

  inline constexpr ACE_TCHAR const *permitted_ior_file = ACE_TEXT ("permitted.ior");
  inline constexpr ACE_TCHAR const *permitted_ior = ACE_TEXT ("file://permitted.ior");

  inline constexpr ACE_TCHAR const *restricted_ior_file = ACE_TEXT ("restricted.ior");
  inline constexpr ACE_TCHAR const *restricted_ior = ACE_TEXT ("file://restricted.ior");
}

#endif
