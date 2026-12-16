#ifndef JAWS_HEADERS_H
#define JAWS_HEADERS_H

#include "JAWS/Export.h"
#include "ace/Containers.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

// Use scenario --

// Parse_Headers will parse out a header name and then will want to
// update "last header data" in Header_Info.  At this point, only the
// header name is strdup'd.

// Parse_Headers will then append additional data to the header value
// until the header value of "last header data" is done.

// Parse_Headers will notify Header_Info that "last header data" is
// done and is ready to be inserted into the Headers data structure.
// At this point, the header value is strdup'd.

class JAWS_Export JAWS_Header_Data
{
public:
  JAWS_Header_Data (char const *name, char const *value = nullptr, int type = 0);
  JAWS_Header_Data (char const *name, int type, char const *value = nullptr);
  ~JAWS_Header_Data ();

  JAWS_Header_Data (JAWS_Header_Data const &) = delete;
  JAWS_Header_Data (JAWS_Header_Data &&) = delete;
  JAWS_Header_Data &operator= (JAWS_Header_Data const &) = delete;
  JAWS_Header_Data &operator= (JAWS_Header_Data &&) = delete;

  char const * header_name () const;
  char const * header_value () const;
  int header_type () const;

  void header_name (char const *name);
  void header_value (char const *value);
  void header_type (int type);

private:
  const char * header_name_;
  const char * header_value_;
  int header_type_;
};

using JAWS_Header_Table = ACE_DLList<JAWS_Header_Data>;
using JAWS_Header_Table_Iterator = ACE_DLList_Iterator<JAWS_Header_Data>;

class JAWS_Export JAWS_Headers : public JAWS_Header_Table
{
public:
  JAWS_Headers ();
  ~JAWS_Headers ();

  /// Insert the new data; return 0 on success and -1 on failure.
  int insert (JAWS_Header_Data *new_data);

  /// Find a header from the beginning of the list; return nullptr if absent.
  JAWS_Header_Data * find (char const *const &header_name);

  /// Continue searching from the previous find position; return nullptr if
  /// absent.
  JAWS_Header_Data * find_next (char const *const &header_name);

  /// Remove all headers matching header_name.
  void remove_all (char const *const &header_name);

  /// Return an iterator over the header table.
  JAWS_Header_Table_Iterator &iter ();

private:
  JAWS_Header_Table_Iterator iter_;
};

#endif /* !defined (JAWS_HEADERS_H) */
