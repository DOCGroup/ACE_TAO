#include "ACEXML/common/LocatorImpl.h"

#if !defined (__ACEXML_INLINE__)
# include "ACEXML/common/LocatorImpl.inl"
#endif /* __ACEXML_INLINE__ */

ACEXML_LocatorImpl::ACEXML_LocatorImpl ()
  : publicId_ (0),
    systemId_ (0),
    lineNumber_ (1),
    columnNumber_ (0)
{
}

ACEXML_LocatorImpl::ACEXML_LocatorImpl (ACEXML_Char const* systemId,
                                        ACEXML_Char const* publicId)
  : publicId_ (publicId ? ACE::strnew (publicId) : nullptr),
    systemId_ (systemId ? ACE::strnew (systemId) : 0),
    lineNumber_ (1),
    columnNumber_ (0)
{
}

ACEXML_LocatorImpl::ACEXML_LocatorImpl (ACEXML_Locator const& locator)
  : publicId_ (locator.getPublicId() ? ACE::strnew(locator.getPublicId ()): nullptr),
    systemId_ (locator.getSystemId() ? ACE::strnew(locator.getSystemId ()): nullptr),
    lineNumber_ (locator.getLineNumber ()),
    columnNumber_ (locator.getColumnNumber ())
{
}

ACEXML_LocatorImpl::~ACEXML_LocatorImpl ()
{
  this->reset();
}

void
ACEXML_LocatorImpl::reset ()
{
  delete[] this->publicId_;
  this->publicId_ = 0;
  delete[] this->systemId_;
  this->systemId_ = 0;
  this->columnNumber_ = 0;
  this->lineNumber_ = 1;
}
