/**
 *  @file    ParserInternals.h
 *
 *  @author Krishnakumar B <kitty@cs.wustl.edu>
 */

#ifndef _ACEXML_PARSER_INTERNALS_H_
#define _ACEXML_PARSER_INTERNALS_H_

#include /**/ "ace/pre.h"
#include "ACEXML/parser/parser/Parser_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ACEXML/common/XML_Types.h"

/**
 * @class ACEXML_ParserInt ParserInternals.h "ACEXML/parser/parser/ParserInternals.h"
 *
 * @brief A class to hide some of the internal implementation details of
 *        the parser.
 */
class ACEXML_PARSER_Export ACEXML_ParserInt
{
public:
#if defined (ACE_USES_WCHAR)

  /// @return 1 if @a c matches the XML BaseChar production, otherwise 0.
  static int isBasechar_i (const ACEXML_Char c);

  /// @return 1 if @a c matches the XML Ideographic production, otherwise 0.
  static int isIdeographic_i (const ACEXML_Char c);

  /// @return 1 if @a c matches the XML CombiningChar production, otherwise 0.
  static int isCombiningchar_i (const ACEXML_Char c);

  /// @return 1 if @a c matches the XML Digit production, otherwise 0.
  static int isDigit_i (const ACEXML_Char c);

  /// @return 1 if @a c matches the XML Extender production, otherwise 0.
  static int isExtender_i (const ACEXML_Char c);

#endif /* ACE_USES_WCHAR */

  static const ACEXML_Char base_char_table_[256];

  static const ACEXML_Char* predef_ent_[];

  static const ACEXML_Char* predef_val_[];

  /// Enum describing the position in a document when a reference occurs.
  enum ReferenceState {
    IN_CONTENT,
    IN_ATT_VALUE,
    AS_ATT_VALUE,
    IN_ENTITY_VALUE,
    IN_INT_DTD,
    IN_EXT_DTD,
    IN_NOTATION,
    INVALID = -1
  };
};

#include /**/ "ace/post.h"

#endif /* _ACEXML_PARSER_INTERNALS_H_ */
