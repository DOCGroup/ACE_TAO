/**
 *  @file File_Parser.h
 *  @author Doug Schmidt
 */

#ifndef _FILE_PARSER
#define _FILE_PARSER

#include "ace/Basic_Types.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

/**
 * @class FPRT
 *
 * @brief This class serves as a namespace for the @c Return_Type.
 */
class FPRT
{
public:
  enum Return_Type
  {
    RT_EOLINE,
    RT_EOFILE,
    RT_SUCCESS,
    RT_COMMENT,
    RT_DEFAULT,
    RT_PARSE_ERROR
  };
};

/**
 * @class File_Parser
 *
 * @brief Class used to parse the configuration file for the
 * @c Consumer_Map.
 */
template <class ENTRY>
class File_Parser
{
public:
  File_Parser &operator= (File_Parser const &) = delete;
  File_Parser &operator= (File_Parser &&) = delete;
  virtual ~File_Parser ();

  // Open or close the configured input file.
  int open (ACE_TCHAR const filename[]);
  int close ();

  /// Pure virtual hook for subclasses to fill in an entry using the
  /// protected parsing methods.
  virtual FPRT::Return_Type read_entry (ENTRY &entry,
                                        int &line_number) = 0;

protected:
  /// Read the next ASCII word.
  FPRT::Return_Type getword (char buf[]);

  /// Read the next integer.
  FPRT::Return_Type getint (ACE_INT32 &value);

  /**
   * Read the next "word," which is demarcated by @c delimiters.
   *
   * @@ This function is inherently flawed since it doesn't take a
   * count of the size of @c buf...
   */
  FPRT::Return_Type readword (char buf[]);

  /// Returns true if @a ch is a delimiter: a space, comma, or tab.
  int delimiter (char ch);

  /// Returns true if @a ch is the comment character, i.e., '#'.
  int comments (char ch);

  /// Skips to the remainder of a line, e.g., when we find a comment
  /// character.
  int skipline ();

  /// Pointer to the file we're reading.
  FILE *infile_;
};

#include "File_Parser.cpp"

#endif /* _FILE_PARSER */
