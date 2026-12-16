/**
 *  @file Locator_XMLHandler.h
 *  @author Justin Michel <michel_j@ociweb.com>
 */

#ifndef Locator_XMLHandler_H
#define Locator_XMLHandler_H

#include "ACEXML/common/DefaultHandler.h"
#include "tao/ORB.h"
#include "Server_Info.h"
#include "Activator_Info.h"

#include <memory>
#include <utility>
#include <vector>

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

class XML_Backing_Store;
/**
 * Callback SAX XML Handler for parsing Locator XML.
 */
class Locator_XMLHandler : public ACEXML_DefaultHandler
{
public:
  using NameValue = std::pair<ACE_CString, ACE_CString>;
  using NameValues = std::vector<NameValue>;
  // XML ELEMENT names
  static constexpr ACE_TCHAR ROOT_TAG[] = ACE_TEXT ("ImplementationRepository");
  static constexpr ACE_TCHAR SERVER_INFO_TAG[] = ACE_TEXT ("Servers");
  static constexpr ACE_TCHAR ENVIRONMENT_TAG[] = ACE_TEXT ("EnvironmentVariables");
  static constexpr ACE_TCHAR ACTIVATOR_INFO_TAG[] = ACE_TEXT ("Activators");

  static constexpr ACE_TCHAR SERVER_TAG[] = ACE_TEXT ("server_id");
  static constexpr ACE_TCHAR POANAME_TAG[] = ACE_TEXT ("poa_name");
  static constexpr ACE_TCHAR JACORB_TAG[] = ACE_TEXT ("is_jacorb");
  static constexpr ACE_TCHAR ACTNAME_TAG[] = ACE_TEXT ("activator");
  static constexpr ACE_TCHAR CMDLINE_TAG[] = ACE_TEXT ("command_line");
  static constexpr ACE_TCHAR DIR_TAG[] = ACE_TEXT ("working_dir");
  static constexpr ACE_TCHAR MODE_TAG[] = ACE_TEXT ("activation_mode");
  static constexpr ACE_TCHAR LIMIT_TAG[] = ACE_TEXT ("start_limit");
  static constexpr ACE_TCHAR PARTIOR_TAG[] = ACE_TEXT ("partial_ior");
  static constexpr ACE_TCHAR IOR_TAG[] = ACE_TEXT ("ior");
  static constexpr ACE_TCHAR STARTED_TAG[] = ACE_TEXT ("started");
  static constexpr ACE_TCHAR PEER_TAG[] = ACE_TEXT ("peer");
  static constexpr ACE_TCHAR PID_TAG[] = ACE_TEXT ("pid");
  static constexpr ACE_TCHAR KEYNAME_TAG[] = ACE_TEXT ("key_name");
  static constexpr ACE_TCHAR ALTKEY_TAG[] = ACE_TEXT ("altkey");

  using EnvVar = std::pair<ACE_TString, ACE_TString>;
  using EnvList = std::vector<EnvVar>;
  using PeerList = std::vector<ACE_CString>;

  /// @param repo the repo to update based on XML
  Locator_XMLHandler (XML_Backing_Store& repo);

  /// provide implementation for handling a new XML element
  void startElement (const ACEXML_Char* namespaceURI,
                     const ACEXML_Char* localName,
                     const ACEXML_Char* qName,
                     ACEXML_Attributes* atts) override;

  /// provide implementation for handling terminating an XML element
  void endElement (const ACEXML_Char* namespaceURI,
                   const ACEXML_Char* localName,
                   const ACEXML_Char* qName) override;

 private:
  /// the repository
  XML_Backing_Store& repo_;
  std::unique_ptr<Server_Info> si_;
  bool server_started_;
  NameValues extra_params_;
  EnvList env_vars_;
  PeerList peer_list_;
};

#endif /* Locator_XMLHandler_H */
