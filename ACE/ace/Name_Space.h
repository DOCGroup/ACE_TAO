// -*- C++ -*-

//==========================================================================
/**
 *  @file    Name_Space.h
 *
 *  @author Prashant Jain <pjain@cse.wustl.edu>
 */
//==========================================================================

#ifndef ACE_NAME_SPACE_H
#define ACE_NAME_SPACE_H

#include /**/ "ace/pre.h"

#include /**/ "ace/ACE_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/SString.h"
#include "ace/Unbounded_Set.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

using ACE_WSTRING_SET = ACE_Unbounded_Set<ACE_NS_WString>;

/**
 * @class ACE_Name_Binding
 *
 * @brief Maintains a mapping from name to value and type.
 */
class ACE_Export ACE_Name_Binding
{
public:
  /// Main constructor that initializes all the fields.
  ACE_Name_Binding (ACE_NS_WString const &n,
                    ACE_NS_WString const &v,
                    char const *t);

  /// Default constructor.
  ACE_Name_Binding ();

  /// Copy constructor.
  ACE_Name_Binding (ACE_Name_Binding const &);

  /// Assignment operator.
  ACE_Name_Binding const& operator= (ACE_Name_Binding const &);

  /// Destructor.
  ~ACE_Name_Binding ();

  /// Test for equality.
  bool operator == (ACE_Name_Binding const &s) const;

  /// Name of the binding.
  ACE_NS_WString name_;

  /// Value of the binding.
  ACE_NS_WString value_;

  /// Type of the binding.
  char *type_;
};

using ACE_BINDING_SET = ACE_Unbounded_Set<ACE_Name_Binding>;
using ACE_BINDING_ITERATOR = ACE_Unbounded_Set_Iterator<ACE_Name_Binding>;

using ACE_PWSTRING_SET = ACE_Unbounded_Set<ACE_NS_WString>;
using ACE_PWSTRING_ITERATOR = ACE_Unbounded_Set_Iterator<ACE_NS_WString>;

/**
 * @class ACE_Name_Space
 *
 * @brief Abstract base class that provides an abstract interface to
 * the database without exposing any implementation details.
 *
 * Manages a Naming Service Name Space. Provides the basic
 * methods -- bind, unbind, rebind, find, and listnames.
 */
class ACE_Export ACE_Name_Space
{
public:
  /// virtual destructor to ensure destructors of subclasses get
  /// called.
  virtual ~ACE_Name_Space ();

  /// Bind a new name to a naming context (Wide character strings).
  virtual int bind (ACE_NS_WString const &name_in,
                    ACE_NS_WString const &value_in,
                    char const *type_in = "") = 0;


  /**
   * Overwrite the value or type of an existing name in a
   * ACE_Name_Space or bind a new name to the context, if it didn't
   * exist yet. (Wide character strings interface).
   */
  virtual int rebind (ACE_NS_WString const &name_in,
                      ACE_NS_WString const &value_in,
                      char const *type_in = "") = 0;

  /// Delete a name from a ACE_Name_Space (Wide character strings
  /// Interface).
  virtual int unbind (ACE_NS_WString const &name_in) = 0;

  /// Get value and type of a given name binding (Wide chars).  The
  /// caller is responsible for deleting both <value_out> and <type_out>!
  virtual int resolve (ACE_NS_WString const &name_in,
                       ACE_NS_WString &value_out,
                       char *&type_out) = 0;

  /// Get a set of names matching a specified pattern (wchars). Matching
  /// means the names must begin with the pattern string.
  virtual int list_names (ACE_WSTRING_SET &set_out,
                          ACE_NS_WString const &pattern_in) = 0;

  /// Get a set of values matching a specified pattern (wchars). Matching
  /// means the values must begin with the pattern string.
  virtual int list_values (ACE_WSTRING_SET &set_out,
                           ACE_NS_WString const &pattern_in) = 0;

  /// Get a set of types matching a specified pattern (wchars). Matching
  /// means the types must begin with the pattern string.
  virtual int list_types (ACE_WSTRING_SET &set_out,
                          ACE_NS_WString const &pattern_in) = 0;

  /**
   * Get a set of names matching a specified pattern (wchars). Matching
   * means the names must begin with the pattern string. Returns the
   * complete binding associated each pattern match.
   */
  virtual int list_name_entries (ACE_BINDING_SET &set,
                                 ACE_NS_WString const &pattern) = 0;

  /**
   * Get a set of values matching a specified pattern (wchars). Matching
   * means the values must begin with the pattern string. Returns the
   * complete binding associated each pattern match.
   */
  virtual int list_value_entries (ACE_BINDING_SET &set,
                                  ACE_NS_WString const &pattern) = 0;

  /**
   * Get a set of types matching a specified pattern (wchars). Matching
   * means the types must begin with the pattern string. Returns the
   * complete binding associated each pattern match.
   */
  virtual int list_type_entries (ACE_BINDING_SET &set,
                                 ACE_NS_WString const &pattern) = 0;

  /// Dump the state of the object
  virtual void dump () const = 0;
};

ACE_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"

#endif /* ACE_NAME_SPACE_H */
