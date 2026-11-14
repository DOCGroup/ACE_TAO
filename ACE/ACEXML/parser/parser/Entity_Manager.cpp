#include "ACEXML/parser/parser/Entity_Manager.h"

#if !defined (__ACEXML_INLINE__)
# include "ACEXML/parser/parser/Entity_Manager.inl"
#endif /* __ACEXML_INLINE__ */

ACEXML_Entity_Manager::ACEXML_Entity_Manager () = default;

ACEXML_Entity_Manager::~ACEXML_Entity_Manager ()
{
  this->reset();
}

