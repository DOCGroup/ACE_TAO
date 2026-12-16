#include "ACEXML/common/AttributesImpl.h"
#include <limits>
#include <utility>

#if !defined (__ACEXML_INLINE__)
# include "ACEXML/common/AttributesImpl.inl"
#endif /* __ACEXML_INLINE__ */

ACEXML_AttributesImpl::ACEXML_AttributesImpl (int size)
  : attrs_ (size)
{
  this->attrs_.size (0);
}

ACEXML_AttributesImpl::ACEXML_AttributesImpl (
  ACEXML_AttributesImpl const &attrs)
  : ACEXML_Attributes (attrs),
    attrs_ (attrs.attrs_.size ())
{
  for (size_t i = 0; i < attrs.attrs_.size (); ++i)
    {
      this->attrs_[i] = attrs.attrs_[i];
    }
}

ACEXML_AttributesImpl::~ACEXML_AttributesImpl () = default;

int
ACEXML_AttributesImpl::addAttribute (ACEXML_Char const *uri,
                                     ACEXML_Char const *localName,
                                     ACEXML_Char const *qName,
                                     ACEXML_Char const *type,
                                     ACEXML_Char const *value)
{
  if (this->isDuplicate (uri, localName, qName))
  {
    return -1;
  }
  size_t const length = this->attrs_.size ();
  if (length > static_cast<size_t> ((std::numeric_limits<int>::max) ()) ||
      this->attrs_.size (length + 1) != 0)
    {
      return -1;
    }
  this->setAttribute (length, uri, localName, qName, type, value);
  return static_cast<int> (length);
}

int
ACEXML_AttributesImpl::addAttribute (ACEXML_Attribute const &att)
{
  if (this->isDuplicate (att.uri(), att.localName(), att.qName()))
  {
    return -1;
  }
  size_t const length = this->attrs_.size ();
  if (length > static_cast<size_t> ((std::numeric_limits<int>::max) ()) ||
      this->attrs_.size (length + 1) != 0)
    {
      return -1;
    }
  this->attrs_[length] = att;
  return static_cast<int> (length);
}

int
ACEXML_AttributesImpl::isDuplicate (ACEXML_Char const *uri,
                                    ACEXML_Char const *localName,
                                    ACEXML_Char const *qName)
{
  for (size_t i = 0; i < this->attrs_.size (); ++i)
    {
      if (ACE_OS::strcmp (this->attrs_[i].localName(), localName) == 0)
        {
          if (qName != nullptr && this->attrs_[i].qName() != nullptr
              && ACE_OS::strcmp (this->attrs_[i].qName(), qName) == 0)
            {
              if (uri != nullptr && this->attrs_[i].uri() != nullptr
                  && ACE_OS::strcmp (this->attrs_[i].uri(), uri) == 0)
              {
                return 1;
              }
            }
        }
    }
  return 0;
}

int
ACEXML_AttributesImpl::removeAttribute (size_t index)
{
  size_t const length = this->attrs_.size ();

  if (index >= length)
  {
    return -1;
  }

  if (index != length - 1)
    {
      this->attrs_[index] = std::move (this->attrs_[length - 1]);
    }
  else
    {
      // Shrinking ACE_Array retains the storage for this slot.
      this->attrs_[index] = ACEXML_Attribute {};
    }
  this->attrs_.size (length - 1);

  return 0;
}

size_t
ACEXML_AttributesImpl::find_index (ACEXML_Char const *qName) const
{
  for (size_t i = 0; i < this->attrs_.size (); ++i)
    {
      if (ACE_OS::strcmp (qName, this->attrs_[i].qName ()) == 0)
        {
          return i;
        }
    }

  return this->attrs_.size ();
}

int
ACEXML_AttributesImpl::getIndex (ACEXML_Char const *qName)
{
  size_t const index = this->find_index (qName);
  return index == this->attrs_.size () ? -1 : static_cast<int> (index);
}

size_t
ACEXML_AttributesImpl::find_index (ACEXML_Char const *uri,
                                   ACEXML_Char const *localPart) const
{
  for (size_t i = 0; i < this->attrs_.size (); ++i)
    {
      if (ACE_OS::strcmp (uri, this->attrs_[i].uri ()) == 0 &&
          ACE_OS::strcmp (localPart, this->attrs_[i].localName ()) == 0)
        {
          return i;
        }
    }

  return this->attrs_.size ();
}

int
ACEXML_AttributesImpl::getIndex (ACEXML_Char const *uri,
                                 ACEXML_Char const *localPart)
{
  size_t const index = this->find_index (uri, localPart);
  return index == this->attrs_.size () ? -1 : static_cast<int> (index);
}

size_t
ACEXML_AttributesImpl::getLength ()
{
  return this->attrs_.size ();
}

ACEXML_Char const *
ACEXML_AttributesImpl::getLocalName (size_t index)
{
  if (index < this->attrs_.size ())
  {
    return this->attrs_[index].localName ();
  }
  return nullptr;
}

ACEXML_Char const *
ACEXML_AttributesImpl::getQName (size_t index)
{
  if (index < this->attrs_.size ())
  {
    return this->attrs_[index].qName ();
  }
  return nullptr;
}

ACEXML_Char const *
ACEXML_AttributesImpl::getType (size_t index)
{
  if (index < this->attrs_.size ())
  {
    return this->attrs_[index].type ();
  }
  return nullptr;
}

ACEXML_Char const *
ACEXML_AttributesImpl::getType (ACEXML_Char const *qName)
{
  size_t const index = this->find_index (qName);
  return index == this->attrs_.size () ? nullptr : this->attrs_[index].type ();
}

ACEXML_Char const *
ACEXML_AttributesImpl::getType (ACEXML_Char const *uri,
                                ACEXML_Char const *localPart)
{
  size_t const index = this->find_index (uri, localPart);
  return index == this->attrs_.size () ? nullptr : this->attrs_[index].type ();
}

ACEXML_Char const *
ACEXML_AttributesImpl::getURI (size_t index)
{
  if (index < this->attrs_.size ())
  {
    return this->attrs_[index].uri ();
  }
  return nullptr;
}

ACEXML_Char const *
ACEXML_AttributesImpl::getValue (size_t index)
{
  if (index < this->attrs_.size ())
  {
    return this->attrs_[index].value ();
  }
  return nullptr;
}

ACEXML_Char const *
ACEXML_AttributesImpl::getValue (ACEXML_Char const *qName)
{
  size_t const index = this->find_index (qName);
  return index == this->attrs_.size () ? nullptr : this->attrs_[index].value ();
}

ACEXML_Char const *
ACEXML_AttributesImpl::getValue (ACEXML_Char const *uri,
                                 ACEXML_Char const *localPart)
{
  size_t const index = this->find_index (uri, localPart);
  return index == this->attrs_.size () ? nullptr : this->attrs_[index].value ();
}

int
ACEXML_AttributesImpl::setAttribute (size_t index,
                                     ACEXML_Char const *uri,
                                     ACEXML_Char const *localName,
                                     ACEXML_Char const *qName,
                                     ACEXML_Char const *type,
                                     ACEXML_Char const *value)
{
  if (index < this->attrs_.size ())
    {
      this->attrs_[index].setAttribute (uri,
                                        localName,
                                        qName,
                                        type,
                                        value);
      return 0;
    }

  return -1;
}

int
ACEXML_AttributesImpl::setLocalName (size_t index,
                                     ACEXML_Char const *localName)
{
  if (index < this->attrs_.size ())
    {
      this->attrs_[index].localName (localName);
      return 0;
    }
  return -1;
}

int
ACEXML_AttributesImpl::setQName (size_t index,
                                 ACEXML_Char const *qName)
{
  if (index < this->attrs_.size ())
    {
      this->attrs_[index].qName (qName);
      return 0;
    }
  return -1;
}

int
ACEXML_AttributesImpl::setURI (size_t index,
                               ACEXML_Char const *uri)
{
  if (index < this->attrs_.size ())
    {
      this->attrs_[index].uri (uri);
      return 0;
    }
  return -1;
}

int
ACEXML_AttributesImpl::setType (size_t index,
                                ACEXML_Char const *type)
{
  if (index < this->attrs_.size ())
    {
      this->attrs_[index].type (type);
      return 0;
    }
  return -1;
}

int
ACEXML_AttributesImpl::setValue (size_t index,
                                 ACEXML_Char const *value)
{
  if (index < this->attrs_.size ())
    {
      this->attrs_[index].value (value);
      return 0;
    }
  return -1;
}

