// -*- C++ -*-
//=============================================================================
/**
 *  @file   Locator_XMLHandler.h
 *
 *  @author Justin Michel <michel_j@ociweb.com>
 */
//=============================================================================

#ifndef Locator_XMLHandler_H
#define Locator_XMLHandler_H

#include "ACEXML/common/DefaultHandler.h"
#include "tao/ORB.h"
#include "Server_Info.h"
#include "Activator_Info.h"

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
  typedef std::pair<ACE_CString, ACE_CString> NameValue;
  typedef std::vector<NameValue> NameValues;
  // XML ELEMENT names
  static ACE_TCHAR const* ROOT_TAG;
  static ACE_TCHAR const* SERVER_INFO_TAG;
  static ACE_TCHAR const* ENVIRONMENT_TAG;
  static ACE_TCHAR const* ACTIVATOR_INFO_TAG;

  static ACE_TCHAR const* SERVER_TAG;
  static ACE_TCHAR const* POANAME_TAG;
  static ACE_TCHAR const* JACORB_TAG;
  static ACE_TCHAR const* ACTNAME_TAG;
  static ACE_TCHAR const* CMDLINE_TAG;
  static ACE_TCHAR const* DIR_TAG;
  static ACE_TCHAR const* MODE_TAG;
  static ACE_TCHAR const* LIMIT_TAG;
  static ACE_TCHAR const* PARTIOR_TAG;
  static ACE_TCHAR const* IOR_TAG;
  static ACE_TCHAR const* STARTED_TAG;
  static ACE_TCHAR const* PEER_TAG;
  static ACE_TCHAR const* PID_TAG;
  static ACE_TCHAR const* KEYNAME_TAG;
  static ACE_TCHAR const* ALTKEY_TAG;

  struct EnvVar {
    ACE_TString name;
    ACE_TString value;
    bool operator==(const EnvVar&) const; // To allow Vector explicit instantiation
    bool operator!=(const EnvVar&) const; // To allow Vector explicit instantiation
  };

  typedef std::vector<EnvVar> EnvList;
  typedef std::vector<ACE_CString> PeerList;

  /// constructor
  /// @param repo the repo to update based on XML
  Locator_XMLHandler (XML_Backing_Store& repo);

  /// provide implementation for handling a new XML element
  virtual void startElement (const ACEXML_Char* namespaceURI,
                             const ACEXML_Char* localName,
                             const ACEXML_Char* qName,
                             ACEXML_Attributes* atts);

  /// provide implementation for handling terminating an XML element
  virtual void endElement (const ACEXML_Char* namespaceURI,
                           const ACEXML_Char* localName,
                           const ACEXML_Char* qName);

 private:
  /// the repository
  XML_Backing_Store& repo_;
  Server_Info *si_;
  bool server_started_;
  NameValues extra_params_;
  EnvList env_vars_;
  PeerList peer_list_;
};

#endif /* Locator_XMLHandler_H */
