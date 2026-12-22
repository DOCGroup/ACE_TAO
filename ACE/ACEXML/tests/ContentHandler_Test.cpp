/**
 *  @file ContentHandler_Test.cpp
 *  @author Steve Huston  <shuston@riverace.com>
 */

#include "ACEXML/common/DefaultHandler.h"
#include "ACEXML/common/InputSource.h"
#include "ACEXML/common/LocatorImpl.h"
#include "ACEXML/common/AttributesImpl.h"
#include "ACEXML/common/StrCharStream.h"
#include "ACEXML/parser/parser/Parser.h"
#include "ace/OS_main.h"
#include "ace/OS_NS_string.h"
#include <memory>
#include <string>

template <typename Exception>
bool check_exception_copy ()
{
  Exception original (ACE_TEXT ("original"));
  Exception const copied (original);
  Exception assigned;
  assigned = original;
  original = Exception (ACE_TEXT ("changed"));
  return std::basic_string<ACEXML_Char> (copied.message ()) == ACE_TEXT ("original") &&
         std::basic_string<ACEXML_Char> (assigned.message ()) == ACE_TEXT ("original");
}

class Basic_Content_Tester : public ACEXML_DefaultHandler
{
public:
  Basic_Content_Tester () = default;
  Basic_Content_Tester (Basic_Content_Tester const &) = delete;
  Basic_Content_Tester (Basic_Content_Tester &&) = delete;
  Basic_Content_Tester &operator= (Basic_Content_Tester const &) = delete;
  Basic_Content_Tester &operator= (Basic_Content_Tester &&) = delete;

  void startElement (ACEXML_Char const *uri, ACEXML_Char const *, ACEXML_Char const *,
                     ACEXML_Attributes *attributes) override
  {
    if (ACE_OS::strcmp (uri, ACE_TEXT ("urn:translation")) != 0 ||
        attributes->getIndex (ACE_TEXT ("xmlnsLabel")) < 0)
      {
        throw ACEXML_SAXException (ACE_TEXT ("Incorrect namespace or missing xmlnsLabel attribute"));
      }
  }

  /**
   * Receive notification of character data.
   */
  void characters (ACEXML_Char const *ch,
                   size_t start,
                   size_t length) override;

  ACEXML_Char const *get_test_string () const
    { return Basic_Content_Tester::test_string_; }

private:
  static ACEXML_Char const * const test_string_;
};

ACEXML_Char const * const Basic_Content_Tester::test_string_ =
  ACE_TEXT ("<?xml version=\"1.0\"?>")
  ACE_TEXT ("<translation xmlns=\"urn:translation\" xmlnsLabel=\"label\" type=\"unfinished\">Example\n")
  ACE_TEXT ("d&apos;internationalisation</translation>");

void
Basic_Content_Tester::characters (ACEXML_Char const *ch,
                                  size_t start,
                                  size_t length)
{
  static bool already_called {};
  static ACEXML_Char const * const expect = ACE_TEXT ("Example\nd'internationalisation");

  if (already_called)
    {
      throw ACEXML_SAXException
                    (ACE_TEXT ("characters() called too much\n"));
    }
  already_called = true;

  size_t const expected_len = std::char_traits<ACEXML_Char>::length (expect);
  if (length != expected_len ||
      std::char_traits<ACEXML_Char>::compare (ch + start, expect, expected_len) != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("characters() expected len %B; got %B\n"),
                  expected_len, length));
      throw ACEXML_SAXException (ACE_TEXT ("Functionality failure"));
    }
}

class Character_Tester : public ACEXML_Parser
{
public:
  bool check () const
  {
#if defined (ACE_USES_WCHAR)
    return this->isIdeographic (static_cast<ACEXML_Char> (0x3007))
      && !this->isIdeographic (static_cast<ACEXML_Char> (0x0BBF));
#else
    return this->isBasechar (static_cast<ACEXML_Char> (0xE9));
#endif
  }
};

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  Character_Tester character_tester;
  if (!character_tester.check ())
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Invalid XML character classification\n")), 1);
    }

  if (!check_exception_copy<ACEXML_SAXNotSupportedException> () ||
      !check_exception_copy<ACEXML_SAXNotRecognizedException> () ||
      !check_exception_copy<ACEXML_SAXParseException> ())
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Exception copy failed\n")));
      return 1;
    }

  int status {};
  ACEXML_InputSource input_source;
  input_source.setEncoding (ACE_TEXT ("encoding"));
  input_source.setPublicId (ACE_TEXT ("public-id"));
  input_source.setSystemId (ACE_TEXT ("system-id"));
  input_source.setEncoding (input_source.getEncoding ());
  input_source.setPublicId (input_source.getPublicId ());
  input_source.setSystemId (input_source.getSystemId ());

  if (input_source.getEncoding () == nullptr
      || input_source.getPublicId () == nullptr
      || input_source.getSystemId () == nullptr
      || std::char_traits<ACEXML_Char>::compare (input_source.getEncoding (),
                                                 ACE_TEXT ("encoding"),
                                                 8) != 0
      || std::char_traits<ACEXML_Char>::compare (input_source.getPublicId (),
                                                 ACE_TEXT ("public-id"),
                                                 9) != 0
      || std::char_traits<ACEXML_Char>::compare (input_source.getSystemId (),
                                                 ACE_TEXT ("system-id"),
                                                 9) != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("InputSource self-copy failed\n")));
      return -1;
    }

  ACEXML_LocatorImpl locator (ACE_TEXT ("system-id"), ACE_TEXT ("public-id"));
  locator.setPublicId (locator.getPublicId ());
  locator.setSystemId (locator.getSystemId ());
  if (locator.getPublicId () == nullptr
      || locator.getSystemId () == nullptr
      || std::char_traits<ACEXML_Char>::compare (locator.getPublicId (),
                                              ACE_TEXT ("public-id"),
                                              9) != 0
      || std::char_traits<ACEXML_Char>::compare (locator.getSystemId (),
                                                 ACE_TEXT ("system-id"),
                                                 9) != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("LocatorImpl self-copy failed\n")));
      return -1;
    }

  ACEXML_Attribute attribute (ACE_TEXT ("urn:"), ACE_TEXT ("local"),
                              ACE_TEXT ("p:local"), ACE_TEXT ("CDATA"),
                              ACE_TEXT ("value"));
  attribute.uri (attribute.uri ());
  attribute.localName (attribute.localName ());
  attribute.qName (attribute.qName ());
  attribute.type (attribute.type ());
  attribute.value (attribute.value ());
  ACEXML_Attribute const attribute_copy (attribute);
  ACEXML_Attribute assigned_attribute;
  assigned_attribute = attribute_copy;
  if (assigned_attribute.uri () == nullptr
      || assigned_attribute.localName () == nullptr
      || assigned_attribute.qName () == nullptr
      || assigned_attribute.type () == nullptr
      || assigned_attribute.value () == nullptr
      || std::char_traits<ACEXML_Char>::compare (assigned_attribute.uri (),
                                              ACE_TEXT ("urn:"), 4) != 0
      || std::char_traits<ACEXML_Char>::compare (assigned_attribute.localName (),
                                                 ACE_TEXT ("local"), 5) != 0
      || std::char_traits<ACEXML_Char>::compare (assigned_attribute.qName (),
                                                 ACE_TEXT ("p:local"), 7) != 0
      || std::char_traits<ACEXML_Char>::compare (assigned_attribute.type (),
                                                 ACE_TEXT ("CDATA"), 5) != 0
      || std::char_traits<ACEXML_Char>::compare (assigned_attribute.value (),
                                                 ACE_TEXT ("value"), 5) != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Attribute self-copy failed\n")));
      return -1;
    }

  Basic_Content_Tester tester;
  std::unique_ptr<ACEXML_StrCharStream> test_stream =
    std::make_unique<ACEXML_StrCharStream> ();
  if (test_stream->open (tester.get_test_string (),
                         ACE_TEXT ("test_stream")) < 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Unable to create input stream\n")));
      return -1;
    }

  int const first_char = test_stream->peek ();
  if (test_stream->read (nullptr, 0) != 0 || test_stream->peek () != first_char)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Zero-length stream read failed\n")));
      return -1;
    }

  ACEXML_Char prefix[2] {};
  if (test_stream->read (prefix, 2) != 2 || prefix[0] != first_char)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Stream read failed\n")));
      return -1;
    }
  test_stream->rewind ();

  // ACEXML_InputSource takes ownership of the stream.
  ACEXML_InputSource input (test_stream.release ());
  ACEXML_Parser parser;
  parser.setContentHandler (&tester);
  try
  {
    parser.setFeature (ACE_TEXT ("http://xml.org/sax/features/validation"),
                       false);
    parser.parse (&input);
  }
  catch (ACEXML_SAXException const &ex)
  {
    ex.print ();
    status = 1;
  }
  return status;
}
