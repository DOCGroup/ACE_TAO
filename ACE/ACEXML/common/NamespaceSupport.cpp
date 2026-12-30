#include "ACEXML/common/NamespaceSupport.h"
#include "ace/OS_NS_string.h"

static ACEXML_Char const ACEXML_XMLNS_PREFIX_name[] = ACE_TEXT ("xmlns");

ACEXML_Char const *ACEXML_NamespaceSupport::XMLNS_PREFIX = ACEXML_XMLNS_PREFIX_name;

static ACEXML_Char const ACEXML_DEFAULT_NS_PREFIX[] = {0};

static ACEXML_Char const ACEXML_TABOO_NS_PREFIX[] = ACE_TEXT ("xml");

static ACEXML_Char const ACEXML_XMLNS_URI_name[] = ACE_TEXT ("http://www.w3.org/XML/1998/namespace");
ACEXML_Char const *ACEXML_NamespaceSupport::XMLNS = ACEXML_XMLNS_URI_name;

ACEXML_Namespace_Context_Stack::ACEXML_Namespace_Context_Stack () = default;

ACEXML_Namespace_Context_Stack::~ACEXML_Namespace_Context_Stack ()
{
  // Clean up stuff.
}

int
ACEXML_Namespace_Context_Stack::push (ACEXML_NS_CONTEXT *nsc)
{
  return (this->stack_.push (nsc) < 0);
}

ACEXML_NS_CONTEXT *
ACEXML_Namespace_Context_Stack::pop ()
{
  if (this->stack_.size() <= 0)
    {
      return nullptr;
    }

  ACEXML_NS_CONTEXT *temp {};
  int retval = this->stack_.pop (temp);
  if (retval != 0)
    {
      ACE_ERROR ((LM_ERROR, "Unable to pop Namespace context from stack\n"));
      return nullptr;
    }
  return temp;
}

int
ACEXML_NamespaceSupport::popContext ()
{
  delete this->effective_context_;

  if ((this->effective_context_ = this->ns_stack_.pop ()) == 0)
    {
      return -1;
    }
  return 0;
}

int
ACEXML_NamespaceSupport::pushContext ()
{
  ACEXML_NS_CONTEXT *temp = this->effective_context_;
  ACE_NEW_RETURN (this->effective_context_,
                  ACEXML_NS_CONTEXT (),
                  -1);

  // Copy the current namespace bindings into the new context.
  ACEXML_NS_CONTEXT_ENTRY *entry {};

  for (ACEXML_NS_CONTEXT_ITER iter (*temp);
       iter.next (entry) != 0;
       iter.advance ())
    this->effective_context_->bind (entry->ext_id_,
                                    entry->int_id_);
  this->ns_stack_.push (temp);
  return 0;
}

ACEXML_NamespaceSupport::ACEXML_NamespaceSupport ()
  : ns_stack_ (),
    effective_context_ (0)
{}

int
ACEXML_NamespaceSupport::init ()
{
  // @@ No way to tell if the new fails.
  ACE_NEW_RETURN (effective_context_, ACEXML_NS_CONTEXT(), -1);

  ACEXML_String const prefix (ACEXML_TABOO_NS_PREFIX, nullptr, false);
  ACEXML_String const uri (ACEXML_XMLNS_URI_name, nullptr, false);
  return this->effective_context_->bind (prefix, uri);
}

ACEXML_NamespaceSupport::~ACEXML_NamespaceSupport ()
{
  while (this->popContext () == 0)
    {
      ;
    }
}

int
ACEXML_NamespaceSupport::declarePrefix (ACEXML_Char const *prefix,
                                        ACEXML_Char const *uri)
{
  if (!prefix || !uri)
    {
      return -1;
    }

  // Unless predefined by w3.org(?) NS prefix can never start with
  // "xml".
  if (ACE_OS::strcmp (ACEXML_TABOO_NS_PREFIX, prefix) == 0)
    {
      return -1;
    }

  ACEXML_String const ns_prefix (prefix, nullptr, false);
  ACEXML_String const ns_uri (uri, nullptr, false);

  return this->effective_context_->rebind (ns_prefix, ns_uri);
}

int
ACEXML_NamespaceSupport::getDeclaredPrefixes (ACEXML_STR_LIST &prefixes) const
{
  ACEXML_NS_CONTEXT_ENTRY *entry {};

  // The prefix for default namespace (empty string) is included in
  // the return list.
  for (ACEXML_NS_CONTEXT_ITER iter (*this->effective_context_);
       iter.next (entry) != 0;
       iter.advance ())
    {
      prefixes.enqueue_tail (entry->ext_id_.c_str ());
    }

  return 0;
}

ACEXML_Char const *
ACEXML_NamespaceSupport::getPrefix (ACEXML_Char const *uri) const
{
  if (!uri || *uri == 0)
    return 0;

  ACEXML_NS_CONTEXT_ENTRY *entry {};

  for (ACEXML_NS_CONTEXT_ITER iter (*this->effective_context_);
       iter.next (entry) != 0;
       iter.advance ())
    {
      if (entry->int_id_ == ACEXML_String (uri, nullptr, false))
        {
          return entry->ext_id_.c_str ();
        }
    }

  return nullptr;               // Nothing found.
}

int
ACEXML_NamespaceSupport::getPrefixes (ACEXML_STR_LIST &prefixes) const
{
  ACEXML_NS_CONTEXT_ENTRY *entry {};

  // The prefix for default namespace (empty string) is not included
  // in the return list.
  for (ACEXML_NS_CONTEXT_ITER iter (*this->effective_context_);
       iter.next (entry) != 0;
       iter.advance ())
    {
      prefixes.enqueue_tail (entry->ext_id_.c_str ());
    }
  return 0;
}

int
ACEXML_NamespaceSupport::getPrefixes (ACEXML_Char const *uri,
                                      ACEXML_STR_LIST &prefixes) const
{
  if (!uri)
    {
      return -1;
    }

  ACEXML_NS_CONTEXT_ENTRY *entry {};

  for (ACEXML_NS_CONTEXT_ITER iter (*this->effective_context_);
       iter.next (entry) != 0;
       iter.advance ())
    {
      if (entry->int_id_ == ACEXML_String (uri, nullptr, false) &&
          entry->ext_id_ != ACEXML_String (ACEXML_DEFAULT_NS_PREFIX, nullptr, false))
        {
          prefixes.enqueue_tail (entry->ext_id_.c_str ());
        }
      else
        {
          continue;
        }
    }

  return 0;                     // Nothing found.
}

ACEXML_Char const *
ACEXML_NamespaceSupport::getURI (ACEXML_Char const *prefix) const
{
  if (!prefix)
    return 0;

  ACEXML_NS_CONTEXT_ENTRY *entry {};

  if (this->effective_context_->find (ACEXML_String (prefix, nullptr, false),
                                      entry) == 0)
    {
      return entry->int_id_.c_str ();
    }
  return nullptr;
}

int
ACEXML_NamespaceSupport::processName (ACEXML_Char const *qName,
                                      ACEXML_Char const *&uri,
                                      ACEXML_Char const *&name,
                                      bool is_attribute) const
{
  int qlen = static_cast<int> (ACE_OS::strlen (qName));
  int len = -1;
  for (int i = 0; i < qlen; ++i)
    if (qName [i] == ':')
      {
        len = i;
        break;
      }

  ACEXML_String prefix (ACE_TEXT (""), nullptr, false);
  if (len == -1)
    {
      name = qName;
    }
  else
    {
      prefix.set (qName, len, 1);
      name = qName + len + 1;
    }

  if (is_attribute && len == -1)
    {
      uri = ACEXML_DEFAULT_NS_PREFIX;
      return 0;
    }

  ACEXML_NS_CONTEXT_ENTRY *entry {};

  if (this->effective_context_->find (prefix, entry) == 0)
    {
      uri = entry->int_id_.c_str ();
    }
  else
    {
      uri = ACEXML_DEFAULT_NS_PREFIX;
      return -1;
    }
  return 0;
}

int
ACEXML_NamespaceSupport::reset ()
{
  while (this->popContext() != -1)
    {
      ;
    }
  return 0;
}

