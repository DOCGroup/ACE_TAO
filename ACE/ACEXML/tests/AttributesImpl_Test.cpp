#include "ACEXML/common/AttributesImpl.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_main.h"
#include <utility>

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACEXML_Attribute original (ACE_TEXT ("urn:move"), ACE_TEXT ("name"),
                             ACE_TEXT ("p:name"), ACE_TEXT ("CDATA"),
                             ACE_TEXT ("value"));
  ACEXML_Char const * const original_value = original.value ();
  ACEXML_Attribute moved (std::move (original));
  ACEXML_Attribute assigned;
  assigned = std::move (moved);
  if (assigned.value () == nullptr || assigned.value () != original_value ||
      original.value () != nullptr ||
      moved.value () != nullptr ||
      ACE_OS::strcmp (assigned.value (), ACE_TEXT ("value")) != 0)
    {
      return 1;
    }

  ACEXML_Attribute partial;
  partial.value (ACE_TEXT (""));
  ACEXML_Attribute const identical (assigned);
  if (original != moved || assigned != identical || !(original != partial) || !(partial != original))
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Attribute field comparison failed\n")), 1);
    }

  ACEXML_AttributesImpl attributes (1);
  if (attributes.addAttribute (ACE_TEXT ("urn:one"), ACE_TEXT ("one"),
                               ACE_TEXT ("p:one"), ACE_TEXT ("CDATA"),
                               ACE_TEXT ("first")) != 0 ||
      attributes.addAttribute (ACE_TEXT ("urn:two"), ACE_TEXT ("two"),
                               ACE_TEXT ("p:two"), ACE_TEXT ("CDATA"),
                               ACE_TEXT ("second")) != 1 ||
      attributes.addAttribute (ACE_TEXT ("urn:one"), ACE_TEXT ("one"),
                               ACE_TEXT ("p:one"), ACE_TEXT ("CDATA"),
                               ACE_TEXT ("duplicate")) != -1)
    {
      return 1;
    }

  if (attributes.getIndex (ACE_TEXT ("p:two")) != 1 ||
      attributes.getIndex (ACE_TEXT ("urn:two"), ACE_TEXT ("two")) != 1 ||
      attributes.getType (ACE_TEXT ("p:two")) != attributes.getType (1) ||
      attributes.getType (ACE_TEXT ("urn:two"), ACE_TEXT ("two")) != attributes.getType (1) ||
      attributes.getValue (ACE_TEXT ("p:two")) != attributes.getValue (1) ||
      attributes.getValue (ACE_TEXT ("urn:two"), ACE_TEXT ("two")) != attributes.getValue (1) ||
      attributes.getIndex (ACE_TEXT ("missing")) != -1 ||
      attributes.getIndex (ACE_TEXT ("urn:one"), ACE_TEXT ("two")) != -1 ||
      attributes.getType (ACE_TEXT ("missing")) != nullptr ||
      attributes.getType (ACE_TEXT ("urn:one"), ACE_TEXT ("two")) != nullptr ||
      attributes.getValue (ACE_TEXT ("missing")) != nullptr ||
      attributes.getValue (ACE_TEXT ("urn:one"), ACE_TEXT ("two")) != nullptr)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Attribute name lookup failed\n")), 1);
    }

  ACEXML_AttributesImpl copy (attributes);
  if (copy.getLength () != 2 ||
      ACE_OS::strcmp (copy.getValue (ACE_TEXT ("p:two")),
                      ACE_TEXT ("second")) != 0)
    {
      return 1;
    }

  ACEXML_Char const * const retained_value = attributes.getValue (1);
  if (attributes.removeAttribute (0) != 0 ||
      attributes.getLength () != 1 || attributes.getValue (size_t {}) != retained_value ||
      ACE_OS::strcmp (attributes.getValue (size_t {}),
                      ACE_TEXT ("second")) != 0 ||
      attributes.removeAttribute (1) != -1 || attributes.removeAttribute (0) != 0 || attributes.getLength () != 0)
    {
      return 1;
    }

  return copy.getLength () == 2 ? 0 : 1;
}
