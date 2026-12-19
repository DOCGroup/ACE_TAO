#include "ACEXML/common/NamespaceSupport.h"
#include "ace/OS_main.h"
#include "ace/OS_NS_string.h"

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  int status {};
  ACEXML_NamespaceSupport xmlns;
  if (xmlns.init () == -1)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Error in initializing namespace support.")));
      return 1;
    }
  xmlns.pushContext ();
  if (xmlns.declarePrefix (ACE_TEXT (""),
                           ACE_TEXT ("http://www.w3.org/1999/xhtml")) != 0 ||
      xmlns.declarePrefix (ACE_TEXT ("dc"),
                           ACE_TEXT ("http://www.purl.org/dc#")) != 0 ||
      xmlns.declarePrefix (ACE_TEXT ("xc"),
                           ACE_TEXT ("http://www.purl.org/dc#")) != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Failed to declare namespace prefixes\n")));
      return 1;
    }

  ACEXML_Char const *lName {}, *uri {};
  ACEXML_Char const * const n1 = ACE_TEXT ("p");

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("*** Checking processName:\n")));
  if (xmlns.processName (n1, uri, lName, false) != 0 || lName != n1 ||
      ACE_OS::strcmp (uri, ACE_TEXT ("http://www.w3.org/1999/xhtml")) != 0)
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("Fail to resolve namespace name %s\n"),
                  n1));
      status = 1;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Namespace URI: %s\nLocal name: %s\nRaw name: %s\n"),
                  uri, lName, n1));
    }

  if (xmlns.processName (n1, uri, lName, true) != 0 || lName != n1 || *uri != 0)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("Unprefixed attribute resolved to the wrong name or namespace\n")));
      status = 1;
    }

  ACEXML_Char const * const n2 = ACE_TEXT ("dc:title");
  if (xmlns.processName (n2, uri, lName, false) != 0 ||
      ACE_OS::strcmp (lName, ACE_TEXT ("title")) != 0 ||
      ACE_OS::strcmp (uri, ACE_TEXT ("http://www.purl.org/dc#")) != 0)
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("Fail to resolve namespace name %s\n"),
                  n2));
      status = 1;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Namespace URI: %s\nLocal name: %s\nRaw name: %s\n"),
                  uri, lName, n2));
    }

  ACEXML_Char const * const n3 = ACE_TEXT ("xml:title");
  if (xmlns.processName (n3, uri, lName, false) != 0)
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("Fail to resolve namespace name %s\n"),
                  n3));
      status = 1;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Namespace URI: %s\nLocal name: %s\nRaw name: %s\n"),
                  uri, lName, n3));
    }

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("\n*** Checking getDeclaredPrefixes\n")));

  ACEXML_STR_LIST prefixes;
  if (xmlns.getDeclaredPrefixes (prefixes) != 0)
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("Fail to get a list of declared prefixes\n")));
      status = 1;
    }
  else
    {
      ACEXML_STR_LIST::ITERATOR iter (prefixes.begin ());
      ACEXML_Char const **prefix {};

      for (; iter.next (prefix); iter.advance ())
        {
          ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("prefix: \"%s\"\n"), *prefix));
        }
    }

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n*** Checking getPrefix\n")));
  ACEXML_Char const *prefix {};

  prefix = xmlns.getPrefix (ACE_TEXT ("http://www.purl.org/dc#"));
  if (prefix == nullptr)
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("Fail to get prefix of http://www.purl.org/dc#\n")));
      status = 1;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Prefix of http://www.purl.org/dc# is %s\n"),
                  prefix));
    }

  prefix = xmlns.getPrefix (ACE_TEXT ("http://www.w3.org/1999/xhtml"));
  if (prefix == nullptr ||
      *prefix != ACE_TEXT ('\0'))
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("ERROR: Default namespace prefix is not empty\n")));
      status = 1;
    }
  else
  {
    ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Default namespace prefix is empty\n")));
  }

  prefix = xmlns.getPrefix (ACE_TEXT ("http://www.w3.org/XML/1998/namespace"));
  if (prefix == nullptr)
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("Fail to get prefix of http://www.w3.org/XML/1998/namespace\n")));
      status = 1;
    }
  else
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Prefix of http://www.w3.org/XML/1998/namespace is %s\n"),
                  prefix));
    }

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n*** Checking getPrefixes with known URI\n")));
  prefixes.reset ();

  if (xmlns.getPrefixes (ACE_TEXT ("http://www.purl.org/dc#"), prefixes) != 0)
    {
      ACE_DEBUG ((LM_ERROR, ACE_TEXT ("Fail to getPrefixes based on known URI\n")));
      status = 1;
    }
  else
    {
      ACEXML_STR_LIST::ITERATOR iter (prefixes.begin ());
      ACEXML_Char const **prefix_ptr {};

      for (; iter.next (prefix_ptr); iter.advance ())
        {
          ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("prefix: \"%s\"\n"), *prefix_ptr));
        }
    }

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n*** Checking getPrefixes\n")));
  prefixes.reset ();

  if (xmlns.getPrefixes (prefixes) != 0)
    {
      ACE_DEBUG ((LM_ERROR, ACE_TEXT ("Fail to getPrefixes\n")));
      status = 1;
    }
  else
    {
      ACEXML_STR_LIST::ITERATOR iter (prefixes.begin ());
      ACEXML_Char const **prefix_ptr {};

      for (; iter.next (prefix_ptr); iter.advance ())
        {
          ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("prefix: \"%s\"\n"), *prefix_ptr));
        }
    }

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n*** Checking getURI\n")));
  ACEXML_Char const *URI {};

  URI = xmlns.getURI (ACE_TEXT ("dc"));
  if (URI == nullptr)
    {
      ACE_DEBUG ((LM_ERROR, ACE_TEXT ("Fail to get URI for \"dc\"\n")));
      status = 1;
    }
  else
  {
    ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("URI for \"dc\" is %s\n"), URI));
  }
  URI = xmlns.getURI (ACE_TEXT ("xc"));
  if (URI == nullptr)
    {
      ACE_DEBUG ((LM_ERROR, ACE_TEXT ("Fail to get URI for \"xc\"\n")));
      status = 1;
    }
  else
  {
    ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("URI for \"xc\" is %s\n"), URI));
  }
  URI = xmlns.getURI (ACE_TEXT ("xml"));
  if (URI == nullptr)
    {
      ACE_DEBUG ((LM_ERROR, ACE_TEXT ("Fail to get URI for \"xml\"\n")));
      status = 1;
    }
  else
  {
    ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("URI for \"xml\" is %s\n"), URI));
  }
  URI = xmlns.getURI (ACE_TEXT (""));
  if (URI == nullptr)
    {
      ACE_DEBUG ((LM_ERROR, ACE_TEXT ("Fail to get default namespace URI\n")));
      status = 1;
    }
  else
  {
    ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("URI for default namespace is %s\n"), URI));
  }

  if (xmlns.popContext () != 0 || xmlns.getURI (ACE_TEXT ("dc")) != nullptr ||
      xmlns.popContext () != -1 || xmlns.getURI (ACE_TEXT ("xml")) == nullptr)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Failed to restore the root namespace context\n")), 1);
    }

  if (xmlns.pushContext () != 0 || xmlns.pushContext () != 0 ||
      xmlns.reset () != 0 || xmlns.init () != 0 ||
      xmlns.popContext () != -1 || xmlns.getURI (ACE_TEXT ("xml")) == nullptr)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Failed to reset and reuse namespace support\n")), 1);
    }

  // Leave saved contexts for the destructor to release.
  if (xmlns.pushContext () != 0 || xmlns.pushContext () != 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Failed to save namespace contexts\n")), 1);
    }

  return status;
}
