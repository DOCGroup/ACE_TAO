#include "Svcconf.h"
#include "ACEXML/common/FileCharStream.h"
#include "ACEXML/common/StrCharStream.h"
#include "ACEXML/parser/parser/Parser.h"
#include <memory>

#if (ACE_USES_CLASSIC_SVC_CONF == 0)

extern "C" ACE_Proper_Export_Flag ACE_XML_Svc_Conf *
_ACEXML_create_XML_Svc_Conf_Object ()
{
  ACE_XML_Svc_Conf *retp {};

  ACE_NEW_RETURN (retp,
                  ACEXML_Svcconf_Parser (),
                  nullptr);

  return retp;
}

ACEXML_Svcconf_Parser::ACEXML_Svcconf_Parser ()
{
  this->parser_.setContentHandler (std::addressof (this->svcconf_handler_));
  this->parser_.setDTDHandler (std::addressof (this->svcconf_handler_));
  this->parser_.setErrorHandler (std::addressof (this->svcconf_handler_));
  this->parser_.setEntityResolver (std::addressof (this->svcconf_handler_));
  try
    {
      this->parser_.setFeature (ACE_TEXT ("http://xml.org/sax/features/validation"),
                                false);
    }
  catch (ACEXML_SAXException const& ex)
    {
      ex.print ();              // Can't do much except printing the error.
    }
}

ACEXML_Svcconf_Parser::~ACEXML_Svcconf_Parser ()
{
}

int
ACEXML_Svcconf_Parser::parse_file (ACE_TCHAR const file[])
{
  if (file == nullptr)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "ACEXML_Svcconf_Parser: No filename specified\n"), -1);
    }

  ACEXML_FileCharStream *fstm = 0;
  ACE_NEW_RETURN (fstm,
                  ACEXML_FileCharStream (),
                  1);

  if (fstm->open (file) != 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("ACEXML_Svcconf_Parser: Fail to open XML file: %s\n"),
                         file),
                        -1);
    }

  this->input_stream_.setCharStream (fstm);

  try
    {
      this->parser_.parse (std::addressof (this->input_stream_));
    }
  catch (ACEXML_SAXException const& ex)
    {
      ex.print ();
      return -1;
    }
  return 0;
}

int
ACEXML_Svcconf_Parser::parse_string (ACE_TCHAR const str[])
{
  if (str == nullptr)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "ACEXML_Svcconf_Parser: Can't parse a null string\n"), -1);
    }

  ACEXML_StrCharStream *stm = 0;
  ACE_NEW_RETURN (stm, ACEXML_StrCharStream, -1);
  if (stm->open (str, ACE_TEXT ("Svcconf")) < 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, "ACEXML_Svcconf_Parser: Unable to create "
                         "input stream.\n"), -1);
    }

  this->input_stream_.setCharStream (stm);
  try
    {
      this->parser_.parse (std::addressof (this->input_stream_));
    }
  catch (ACEXML_SAXException const& ex)
    {
      // If there was a problem parsing the stream, set the errno
      // to EINVAL to indicate to upper levels that the stream was
      // invalid.
      ACE_OS::last_error (EINVAL);
      ex.print ();
      return -1;
    }
  return 0;
}

#endif /* ACE_USES_CLASSIC_SVC_CONF == 0 */
