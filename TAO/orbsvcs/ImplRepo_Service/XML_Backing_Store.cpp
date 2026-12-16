#include "orbsvcs/Log_Macros.h"
#include "XML_Backing_Store.h"
#include "Server_Info.h"
#include "Activator_Info.h"
#include "utils.h"
#include "Locator_XMLHandler.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_strings.h"
#include "ace/OS_NS_ctype.h"
#include "ace/OS_NS_unistd.h"
#include "ACEXML/parser/parser/Parser.h"
#include "ACEXML/common/FileCharStream.h"
#include "ACEXML/common/XML_Util.h"
#include <cstdio>
#include <memory>

XML_Backing_Store::XML_Backing_Store(const Options& opts,
                                     CORBA::ORB_ptr orb,
                                     bool suppress_erase)
: Locator_Repository(opts, orb),
  filename_(opts.persist_file_name())
{
  if (opts.repository_erase() && !suppress_erase)
    {
      ACE_OS::unlink ( this->filename_.c_str () );
    }
}

XML_Backing_Store::~XML_Backing_Store() = default;

int
XML_Backing_Store::persistent_remove (ACE_CString const& , bool )
{
  // one big XML file, need to persist everything
  return persist();
}

int
XML_Backing_Store::persistent_update(const Server_Info_Ptr& , bool )
{
  // one big XML file, need to persist everything
  return persist();
}

int
XML_Backing_Store::persistent_update(const Activator_Info_Ptr& , bool )
{
  // one big XML file, need to persist everything
  return persist();
}

int
XML_Backing_Store::persist ()
{
  std::unique_ptr<FILE, int (*) (FILE *)> fp (
    ACE_OS::fopen (this->filename_.c_str (), "w"), ACE_OS::fclose);
  if (fp == nullptr)
    {
      ORBSVCS_ERROR ((LM_ERROR, ACE_TEXT ("Couldn't write to file %s\n"),
        this->filename_.c_str()));
      return -1;
    }
  ACE_OS::fprintf (fp.get (), "<?xml version=\"1.0\"?>\n");
  ACE_OS::fprintf (fp.get (), "<%s>\n", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::ROOT_TAG));

  // Save servers
  Locator_Repository::SIMap::ENTRY* sientry {};
  Locator_Repository::SIMap::ITERATOR siit (this->servers ());
  for (; siit.next (sientry); siit.advance() )
    {
      persist (fp.get (), *sientry->int_id_, "\t");
    }

  // Save Activators
  Locator_Repository::AIMap::ENTRY* aientry {};
  Locator_Repository::AIMap::ITERATOR aiit (this->activators ());
  for (; aiit.next (aientry); aiit.advance ())
    {
      ACE_CString aname = aientry->ext_id_;
      persist (fp.get (), *aientry->int_id_, "\t");
    }

  ACE_OS::fprintf (fp.get (), "</%s>\n", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::ROOT_TAG));

  int const write_error = std::ferror (fp.get ());
  int const close_error = ACE_OS::fclose (fp.release ());
  if (write_error != 0 || close_error != 0)
    {
      ORBSVCS_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Couldn't write to file %s\n"),
                             this->filename_.c_str ()),
                            -1);
    }

  return 0;
}

namespace {
  ACE_CString ACEXML_escape_cstring (ACE_CString const &str)
  {
    return ACE_TEXT_ALWAYS_CHAR (ACEXML_escape_string (
      ACE_TEXT_CHAR_TO_TCHAR (str.c_str ())).c_str ());
  }

  void write_extra_attributes (FILE *fp, XML_Backing_Store::NameValues const &attributes)
  {
    for (XML_Backing_Store::NameValue const &attribute : attributes)
      {
        ACE_CString const value = ACEXML_escape_cstring (attribute.second);
        ACE_OS::fprintf (fp, " %s=\"%s\"", attribute.first.c_str (), value.c_str ());
      }
  }
}

void
XML_Backing_Store::persist (FILE* fp,
                            const Server_Info& info,
                            char const *tag_prepend,
                            const NameValues& name_values)
{
  ACE_CString server_id = ACEXML_escape_cstring (info.server_id);
  ACE_CString pname = ACEXML_escape_cstring (info.poa_name);
  ACE_CString keyname = ACEXML_escape_cstring (info.key_name_);
  ACE_CString altkey = "";
  if (!info.alt_info_.null())
    {
      altkey = ACEXML_escape_cstring (info.alt_info_->key_name_);
    }

  ACE_CString activator = ACEXML_escape_cstring (info.activator);
  ACE_CString command_line = ACEXML_escape_cstring (info.cmdline);
  ACE_CString wdir = ACEXML_escape_cstring (info.dir);
  ACE_CString partial_ior = ACEXML_escape_cstring (info.partial_ior);
  ACE_CString ior = ACEXML_escape_cstring (info.ior);
  ACE_CString amodestr =
    ImR_Utils::activationModeToString (info.activation_mode_);

  ACE_OS::fprintf (fp,"%s<%s", tag_prepend,
    ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::SERVER_INFO_TAG));
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::SERVER_TAG), server_id.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::POANAME_TAG), pname.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::ACTNAME_TAG), activator.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::CMDLINE_TAG), command_line.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::DIR_TAG), wdir.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::MODE_TAG), amodestr.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%d\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::LIMIT_TAG), info.start_limit_);
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::PARTIOR_TAG), partial_ior.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::IOR_TAG), ior.c_str ());
  ACE_OS::fprintf (fp, " %s=\"%d\"",
                   ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::STARTED_TAG), !CORBA::is_nil(info.server.in()));
  ACE_OS::fprintf (fp, " %s=\"%d\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::JACORB_TAG), info.is_jacorb);
  ACE_OS::fprintf (fp, " %s=\"%d\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::PID_TAG), info.pid);
  ACE_OS::fprintf (fp, " %s= \"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::KEYNAME_TAG), keyname.c_str ());
  ACE_OS::fprintf (fp, " %s= \"%s\"", ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::ALTKEY_TAG), altkey.c_str ());

  write_extra_attributes (fp, name_values);

  CORBA::ULong elen = info.env_vars.length ();
  CORBA::ULong plen = info.peers.length ();

  if (elen + plen > 0)
    {
      ACE_OS::fprintf (fp,">\n");
      for (CORBA::ULong i {}; i < elen; ++i)
        {
          ACE_OS::fprintf (fp,"%s\t<%s", tag_prepend,
            ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::ENVIRONMENT_TAG));
          ACE_CString const name = ACEXML_escape_cstring (info.env_vars[i].name.in ());
          ACE_OS::fprintf (fp, " name=\"%s\"", name.c_str ());
          ACE_CString val = ACEXML_escape_cstring(info.env_vars[i].value.in());
          ACE_OS::fprintf (fp," value=\"%s\"", val.c_str());
          ACE_OS::fprintf (fp,"/>\n");
        }
      for (CORBA::ULong i {}; i < plen; ++i)
        {
          ACE_OS::fprintf (fp,"%s\t<%s", tag_prepend,
            ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::PEER_TAG));
          ACE_CString name = ACEXML_escape_cstring(info.peers[i].in());
          ACE_OS::fprintf (fp," name=\"%s\"", name.c_str());
          ACE_OS::fprintf (fp,"/>\n");
        }

      ACE_OS::fprintf (fp,"%s</%s>\n", tag_prepend, ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::SERVER_INFO_TAG));
    }
  else
    {
      ACE_OS::fprintf (fp,"/>\n");
    }
}

void
XML_Backing_Store::persist (FILE* fp,
                            const Activator_Info& info,
                            char const *tag_prepend,
                            const NameValues& name_values)
{
  ACE_OS::fprintf (fp,"%s<%s", tag_prepend,
    ACE_TEXT_ALWAYS_CHAR (Locator_XMLHandler::ACTIVATOR_INFO_TAG));
  ACE_CString const name = ACEXML_escape_cstring (info.name);
  ACE_OS::fprintf (fp, " name=\"%s\"", name.c_str ());
  ACE_OS::fprintf (fp," token=\"%d\"", info.token);
  ACE_CString const ior = ACEXML_escape_cstring (info.ior);
  ACE_OS::fprintf (fp, " ior=\"%s\"", ior.c_str ());

  write_extra_attributes (fp, name_values);

  ACE_OS::fprintf (fp,"/>\n");
}

int
XML_Backing_Store::init_repo (PortableServer::POA_ptr )
{
  // ignore load return since files don't have to exist
  this->load_file (this->filename_);
  return 0;
}

int
XML_Backing_Store::load_file (ACE_TString const& filename, FILE* open_file)
{
  Locator_XMLHandler xml_handler (*this);
  return XML_Backing_Store::load_file (filename, xml_handler,
                                       this->opts_.debug(), open_file);
}

/* static */
int
XML_Backing_Store::load_file (ACE_TString const& filename,
                              ACEXML_DefaultHandler& xml_handler,
                              unsigned int debug,
                              FILE* open_file)
{
  ACEXML_FileCharStream* fstm_raw {};
  ACE_NEW_RETURN (fstm_raw,
                  ACEXML_FileCharStream,
                  -1);
  std::unique_ptr<ACEXML_FileCharStream> fstm (fstm_raw);

  // use the open_file stream if it is provided
  int const err = open_file != nullptr
    ? fstm->use_stream (open_file, filename.c_str ())
    : fstm->open (filename.c_str ());

  if (debug > 9)
    {
      ORBSVCS_DEBUG ((LM_INFO, ACE_TEXT ("(%P|%t) load %s%C\n"), filename.c_str(),
                 ((err == 0) ? ACE_TEXT ("")
                  : ACE_TEXT (" (file doesn't exist)"))));
    }

  if (err != 0)
    {
      return err;
    }

  ACEXML_Parser parser;

  ACEXML_InputSource input (fstm.release ());

  parser.setContentHandler (&xml_handler);
  parser.setDTDHandler (&xml_handler);
  parser.setErrorHandler (&xml_handler);
  parser.setEntityResolver (&xml_handler);

  try
    {
      parser.parse (&input);
    }
    catch ( const ACEXML_SAXParseException* sax_ex)
    {
      ORBSVCS_ERROR ((LM_ERROR,
        ACE_TEXT ("Error during load of ImR persistence xml file (%s)."),
        filename.c_str()));
      sax_ex->print ();
      return -1;
    }
    catch (const ACEXML_Exception& ex)
    {
      ORBSVCS_ERROR ((LM_ERROR,
        ACE_TEXT ("Error during load of ImR persistence xml file (%s)."),
        filename.c_str()));
      ex.print ();
      return -1;
    }

  return 0;
}

ACE_TCHAR const *
XML_Backing_Store::repo_mode() const
{
  return this->filename_.c_str();
}

void
XML_Backing_Store::load_server (Server_Info *info,
                                bool server_started,
                                const NameValues& )
{
  std::unique_ptr<Server_Info> info_owner (info);
  Server_Info_Ptr si (info_owner.get ());
  info_owner.release ();

  this->servers ().rebind (info->key_name_, si);

  this->create_server (server_started, si);
}

void
XML_Backing_Store::create_server (bool server_started,
                                  const Server_Info_Ptr& si)
{
  if (!server_started || si->ior.is_empty ())
    {
      return;
    }

  CORBA::Object_var obj = this->orb_->string_to_object (si->ior.c_str ());
  if (!CORBA::is_nil(obj.in()))
    {
      si->server =
        ImplementationRepository::ServerObject::_unchecked_narrow (obj.in ());
      si->last_ping = ACE_Time_Value::zero;
    }
}

void
XML_Backing_Store::load_activator (ACE_CString const& activator_name,
                                   long token,
                                   ACE_CString const& ior,
                                   const NameValues& )
{
  Activator_Info *ai {};
  ACE_NEW (ai,
           Activator_Info (activator_name, token, ior));

  std::unique_ptr<Activator_Info> ai_owner (ai);
  Activator_Info_Ptr info (ai_owner.get ());
  ai_owner.release ();
  this->activators().rebind(Locator_Repository::lcase (activator_name), info);
}
