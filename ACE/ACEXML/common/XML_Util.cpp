#include "ACEXML/common/XML_Util.h"

#include <memory>
#include <string_view>

namespace
{
  using XML_String_View = std::basic_string_view<ACEXML_Char>;

  constexpr XML_String_View escaped_entity (ACEXML_Char ch)
  {
    switch (ch)
      {
      case '&':
        return ACE_TEXT ("&amp;");
      case '<':
        return ACE_TEXT ("&lt;");
      case '>':
        return ACE_TEXT ("&gt;");
      case '\'':
        return ACE_TEXT ("&apos;");
      case '"':
        return ACE_TEXT ("&quot;");
      default:
        return {};
      }
  }
}

ACEXML_String ACEXML_escape_string (ACEXML_String const &str)
{
  ACEXML_String result (str.length ());
  ACEXML_escape_string (str, result);
  return result;
}

void ACEXML_escape_string (ACEXML_String const &in, ACEXML_String &out)
{
  if (std::addressof (in) == std::addressof (out))
    {
      ACEXML_String const copy (in);
      ACEXML_escape_string (copy, out);
      return;
    }

  out.clear ();
  size_t start {};
  for (size_t i {}; i < in.length (); ++i)
    {
      XML_String_View const entity = escaped_entity (in[i]);
      if (!entity.empty ())
        {
          out.append (in.c_str () + start, i - start);
          out.append (entity.data (), entity.size ());
          start = i + 1;
        }
    }
  out.append (in.c_str () + start, in.length () - start);
}
