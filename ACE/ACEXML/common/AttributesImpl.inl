#include "ace/ACE.h"
#include "ace/OS_NS_string.h"
#include <memory>

ACEXML_INLINE
ACEXML_Attribute::ACEXML_Attribute ()
  : uri_ (0),
    localName_ (0),
    qName_ (0),
    type_ (0),
    value_ (0)
{
}

ACEXML_INLINE
ACEXML_Attribute::ACEXML_Attribute (ACEXML_Attribute const &attr)
  : uri_ (ACE::strnew (attr.uri_)),
    localName_ (ACE::strnew (attr.localName_)),
    qName_ (ACE::strnew (attr.qName_)),
    type_ (ACE::strnew (attr.type_)),
    value_ (ACE::strnew (attr.value_))
{
}

ACEXML_INLINE
ACEXML_Attribute::ACEXML_Attribute (ACEXML_Char const *uri,
                                    ACEXML_Char const *localName,
                                    ACEXML_Char const *qName,
                                    ACEXML_Char const *type,
                                    ACEXML_Char const *value)
  : uri_ (ACE::strnew (uri)),
    localName_ (ACE::strnew (localName)),
    qName_ (ACE::strnew (qName)),
    type_ (ACE::strnew (type)),
    value_ (ACE::strnew (value))
{
}

ACEXML_INLINE
ACEXML_Attribute::~ACEXML_Attribute ()
{
  delete[] this->uri_;
  delete[] this->localName_;
  delete[] this->qName_;
  delete[] this->type_;
  delete[] this->value_;
}

ACEXML_INLINE ACEXML_Char const *
ACEXML_Attribute::uri () const
{
  return this->uri_;
}

ACEXML_INLINE void
ACEXML_Attribute::uri (ACEXML_Char const *uri)
{
  delete[] this->uri_;
  this->uri_ = ACE::strnew (uri);
}

ACEXML_INLINE ACEXML_Char const *
ACEXML_Attribute::localName () const
{
  return this->localName_;
}

ACEXML_INLINE void
ACEXML_Attribute::localName (ACEXML_Char const *localName)
{
  delete[] this->localName_;
  this->localName_ = ACE::strnew (localName);
}

ACEXML_INLINE ACEXML_Char const *
ACEXML_Attribute::qName () const
{
  return this->qName_;
}

ACEXML_INLINE void
ACEXML_Attribute::qName (ACEXML_Char const *qName)
{
  delete[] this->qName_;
  this->qName_ = ACE::strnew (qName);
}

ACEXML_INLINE ACEXML_Char const *
ACEXML_Attribute::type () const
{
  return this->type_;
}

ACEXML_INLINE void
ACEXML_Attribute::type (ACEXML_Char const *type)
{
  delete[] this->type_;
  this->type_ = ACE::strnew (type);
}

ACEXML_INLINE ACEXML_Char const *
ACEXML_Attribute::value () const
{
  return this->value_;
}

ACEXML_INLINE void
ACEXML_Attribute::value (ACEXML_Char const *value)
{
  delete[] this->value_;
  this->value_ = ACE::strnew (value);
}

ACEXML_INLINE void
ACEXML_Attribute::setAttribute (ACEXML_Char const *uri,
                                ACEXML_Char const *localName,
                                ACEXML_Char const *qName,
                                ACEXML_Char const *type,
                                ACEXML_Char const *value)
{
  this->uri (uri);
  this->qName (qName);
  this->localName (localName);
  this->type (type);
  this->value (value);
}

ACEXML_INLINE ACEXML_Attribute &
ACEXML_Attribute::operator= (ACEXML_Attribute const &rhs)
{
  if (this != std::addressof (rhs))             // Check for self assignment
    {
      this->uri (rhs.uri ());
      this->qName (rhs.qName ());
      this->localName (rhs.localName ());
      this->type (rhs.type ());
      this->value (rhs.value ());
    }
  return *this;
}

ACEXML_INLINE bool
ACEXML_Attribute::operator!= (ACEXML_Attribute const &rhs) const
{
  return (ACE_OS::strcmp (this->uri_, rhs.uri ()) == 0 &&
          ACE_OS::strcmp (this->localName_, rhs.localName ()) == 0 &&
          ACE_OS::strcmp (this->qName_, rhs .qName ()) == 0 &&
          ACE_OS::strcmp (this->type_, rhs.type ()) == 0 &&
          ACE_OS::strcmp (this->value_, rhs.value ()) == 0 ? false : true);

}
