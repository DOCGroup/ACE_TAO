
#include "ACEXML/common/XMLFilterImpl.h"

#if !defined (__ACEXML_INLINE__)
# include "ACEXML/common/XMLFilterImpl.inl"
#endif /* __ACEXML_INLINE__ */

ACEXML_XMLFilterImpl::ACEXML_XMLFilterImpl ()
  :  parent_ (0),
     // locator_ (0),
     entityResolver_ (0),
     dtdHandler_ (0),
     contentHandler_ (0),
     errorHandler_ (0)
{
}

ACEXML_XMLFilterImpl::ACEXML_XMLFilterImpl (ACEXML_XMLReader *parent)
  : parent_ (parent),
    // locator_ (0),
    entityResolver_ (0),
    dtdHandler_ (0),
    contentHandler_ (0),
    errorHandler_ (0)
{
}

ACEXML_XMLFilterImpl::~ACEXML_XMLFilterImpl ()
{
  // @@ How are all the object lifecycles managed?
}

void
ACEXML_XMLFilterImpl::parse (ACEXML_InputSource *input)
{
  if (this->setupParser () < 0)
    {
      throw ACEXML_SAXException (ACE_TEXT ("No Parent available"));
    }
  this->parent_->parse (input);
}

void
ACEXML_XMLFilterImpl::parse (ACEXML_Char const *systemId)
{
  if (this->setupParser () < 0)
    {
      throw ACEXML_SAXException (ACE_TEXT ("No Parent available"));
    }

  this->parent_->parse (new ACEXML_InputSource (systemId));
}

int
ACEXML_XMLFilterImpl::getFeature (ACEXML_Char const *name)
{
  if (this->parent_ != nullptr)
  {
    return this->parent_->getFeature (name);
  }

  throw ACEXML_SAXNotRecognizedException (name);
}

void *
ACEXML_XMLFilterImpl::getProperty (ACEXML_Char const *name)
{
  if (this->parent_ != nullptr)
  {
    return this->parent_->getProperty (name);
  }

  throw ACEXML_SAXNotRecognizedException (name);
}

void
ACEXML_XMLFilterImpl::setFeature (ACEXML_Char const *name, int boolean_value)
{
  if (this->parent_ != nullptr)
    {
      this->parent_->setFeature (name, boolean_value);
    }
  else
    {
      throw ACEXML_SAXNotRecognizedException (name);
    }
}

void
ACEXML_XMLFilterImpl::setProperty (ACEXML_Char const *name, void *value)
{
  if (this->parent_ != nullptr)
    {
      this->parent_->setProperty (name, value);
    }
  else
    {
      throw ACEXML_SAXNotRecognizedException (name);
    }
}

ACEXML_XMLReader *
ACEXML_XMLFilterImpl::getParent () const
{
  return this->parent_;
}

void
ACEXML_XMLFilterImpl::setParent (ACEXML_XMLReader *parent)
{
  this->parent_ = parent;
}

void
ACEXML_XMLFilterImpl::characters (ACEXML_Char const *ch,
                                  size_t start,
                                  size_t length)
{
  if (this->contentHandler_ != nullptr)
  {
    this->contentHandler_->characters (ch, start, length);
  }
}

void
ACEXML_XMLFilterImpl::endDocument ()
{
  if (this->contentHandler_ != nullptr)
  {
    this->contentHandler_->endDocument ();
  }
}

void
ACEXML_XMLFilterImpl::endElement (ACEXML_Char const *namespaceURI,
                                  ACEXML_Char const *localName,
                                  ACEXML_Char const *qName)
{
  if (this->contentHandler_ != nullptr)
    {
      this->contentHandler_->endElement (namespaceURI,
                                         localName,
                                         qName);
    }
}

void
ACEXML_XMLFilterImpl::endPrefixMapping (ACEXML_Char const *prefix)
{
  if (this->contentHandler_ != nullptr)
  {
    this->contentHandler_->endPrefixMapping (prefix);
  }
}

void
ACEXML_XMLFilterImpl::ignorableWhitespace (ACEXML_Char const *ch,
                                           int start,
                                           int length)
{
  if (this->contentHandler_ != nullptr)
    {
      this->contentHandler_->ignorableWhitespace (ch,
                                                  start,
                                                  length);
    }
}

void
ACEXML_XMLFilterImpl::processingInstruction (ACEXML_Char const *target,
                                             ACEXML_Char const *data)
{
  if (this->contentHandler_ != nullptr)
    {
      this->contentHandler_->processingInstruction (target,
                                                    data);
    }
}

void
ACEXML_XMLFilterImpl::setDocumentLocator (ACEXML_Locator *locator)
{
  if (this->contentHandler_ != nullptr)
  {
    this->contentHandler_->setDocumentLocator (locator);
  }
}

void
ACEXML_XMLFilterImpl::skippedEntity (ACEXML_Char const *name)
{
  if (this->contentHandler_ != nullptr)
  {
    this->contentHandler_->skippedEntity (name);
  }
}

void
ACEXML_XMLFilterImpl::startDocument ()
{
  if (this->contentHandler_ != nullptr)
  {
    this->contentHandler_->startDocument ();
  }
}

void
ACEXML_XMLFilterImpl::startElement (ACEXML_Char const *namespaceURI,
                                    ACEXML_Char const *localName,
                                    ACEXML_Char const *qName,
                                    ACEXML_Attributes *atts)
{
  if (this->contentHandler_ != nullptr)
    {
      this->contentHandler_->startElement (namespaceURI,
                                           localName,
                                           qName,
                                           atts);
    }
}

void
ACEXML_XMLFilterImpl::startPrefixMapping (ACEXML_Char const *prefix,
                                          ACEXML_Char const *uri)
{
  if (this->contentHandler_ != nullptr)
    {
      this->contentHandler_->startPrefixMapping (prefix,
                                                 uri);
    }
}

void
ACEXML_XMLFilterImpl::notationDecl (ACEXML_Char const *name,
                                    ACEXML_Char const *publicId,
                                    ACEXML_Char const *systemId)
{
  if (this->dtdHandler_ != nullptr)
    {
      this->dtdHandler_->notationDecl (name,
                                       publicId,
                                       systemId);
    }
}

void
ACEXML_XMLFilterImpl::unparsedEntityDecl (ACEXML_Char const *name,
                                          ACEXML_Char const *publicId,
                                          ACEXML_Char const *systemId,
                                          ACEXML_Char const *notationName)
{
  if (this->dtdHandler_ != nullptr)
    {
      this->dtdHandler_->unparsedEntityDecl (name,
                                             publicId,
                                             systemId,
                                             notationName);
    }
}

ACEXML_InputSource *
ACEXML_XMLFilterImpl::resolveEntity (ACEXML_Char const *publicId,
                                     ACEXML_Char const *systemId)
{
  if (this->entityResolver_ != nullptr)
    {
      return this->entityResolver_->resolveEntity (publicId,
                                                   systemId);
    }
  return nullptr;
}

void
ACEXML_XMLFilterImpl::error (ACEXML_SAXParseException &exception)
{
  if (this->errorHandler_ != nullptr)
  {
    this->errorHandler_->error (exception);
  }
}

void
ACEXML_XMLFilterImpl::fatalError (ACEXML_SAXParseException &exception)
{
  if (this->errorHandler_ != nullptr)
  {
    this->errorHandler_->fatalError (exception);
  }
}

void
ACEXML_XMLFilterImpl::warning (ACEXML_SAXParseException &exception)
{
  if (this->errorHandler_ != nullptr)
  {
    this->errorHandler_->warning (exception);
  }
}

ACEXML_DTDHandler *
ACEXML_XMLFilterImpl::getDTDHandler () const
{
  return this->dtdHandler_;
}

ACEXML_ContentHandler *
ACEXML_XMLFilterImpl::getContentHandler () const
{
  return this->contentHandler_;
}

ACEXML_EntityResolver *
ACEXML_XMLFilterImpl::getEntityResolver () const
{
  return this->entityResolver_;
}

ACEXML_ErrorHandler *
ACEXML_XMLFilterImpl::getErrorHandler () const
{
  return this->errorHandler_;
}

void
ACEXML_XMLFilterImpl::setDTDHandler (ACEXML_DTDHandler *handler)
{
  this->dtdHandler_ = handler;
}

void
ACEXML_XMLFilterImpl::setContentHandler (ACEXML_ContentHandler *handler)
{
  this->contentHandler_ = handler;
}

void
ACEXML_XMLFilterImpl::setEntityResolver (ACEXML_EntityResolver *handler)
{
  this->entityResolver_ = handler;
}

void
ACEXML_XMLFilterImpl::setErrorHandler (ACEXML_ErrorHandler *handler)
{
  this->errorHandler_ = handler;
}
