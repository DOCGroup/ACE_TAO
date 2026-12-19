/**
 *  @file AttributesImpl.h
 *  @author Nanbor Wang <nanbor@cs.wustl.edu>
 */

#ifndef ACEXML_ATTRIBUTESIMPL_H
#define ACEXML_ATTRIBUTESIMPL_H

#include /**/ "ace/pre.h"
#include "ACEXML/common/ACEXML_Export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ACEXML/common/Attributes.h"
#include "ace/Containers_T.h"
#include <memory>

#if !defined ACEXML_AttributesImpl_Default_Size
#define ACEXML_AttributesImpl_Default_Size 20
#endif /* ACEXML_AttributesImpl_Default_Size */

class ACEXML_AttributesImpl;

/**
 * @class ACEXML_Attribute
 *
 * @brief ACEXML_Attribute defines the data structure of an attribute
 *
 * @sa ACEXML_AttributesImpl
 */
class ACEXML_Export ACEXML_Attribute
{
public:
  friend class ACEXML_AttributesImpl;

  ACEXML_Attribute () = default;

  ACEXML_Attribute (ACEXML_Attribute const &attr);
  ACEXML_Attribute (ACEXML_Attribute &&) = default;

  /// Initialize all attribute fields.
  ACEXML_Attribute (ACEXML_Char const *uri,
                    ACEXML_Char const *localName,
                    ACEXML_Char const *qName,
                    ACEXML_Char const *type,
                    ACEXML_Char const *value);

  ~ACEXML_Attribute () = default;

  /// Set all members.
  void setAttribute (ACEXML_Char const *uri,
                     ACEXML_Char const *localName,
                     ACEXML_Char const *qName,
                     ACEXML_Char const *type,
                     ACEXML_Char const *value);

  /// Get \a uri_.
  ACEXML_Char const *uri () const;

  /// Set \a uri_.
  void uri (ACEXML_Char const *uri);

  /// Get \a localName_.
  ACEXML_Char const *localName () const;

  /// Set \a localName_.
  void localName (ACEXML_Char const *localName);

  /// Get \a qName_.
  ACEXML_Char const *qName () const;

  /// Set \a qName_.
  void qName (ACEXML_Char const *qName);

  /// Get \a type_.
  ACEXML_Char const *type () const;

  /// Set \a type_.
  void type (ACEXML_Char const *type);

  /// Get \a value_.
  ACEXML_Char const *value () const;

  /// Set \a value_.
  void value (ACEXML_Char const *value);

  ACEXML_Attribute &operator= (ACEXML_Attribute const &rhs);
  ACEXML_Attribute &operator= (ACEXML_Attribute &&) = default;

  /// Comparison operator.
  bool operator!= (ACEXML_Attribute const&rhs) const;

private:
  static bool equal_field (ACEXML_Char const *lhs, ACEXML_Char const *rhs);

  /// Namespace URI of an attribute
  std::unique_ptr<ACEXML_Char[]> uri_ {};

  std::unique_ptr<ACEXML_Char[]> localName_ {};
  std::unique_ptr<ACEXML_Char[]> qName_ {};
  std::unique_ptr<ACEXML_Char[]> type_ {};
  std::unique_ptr<ACEXML_Char[]> value_ {};
};

/**
 * @typedef ACE_Array<ACEXML_Attribute> ACEXML_Attribute_Array
 */
using ACEXML_Attribute_Array = ACE_Array<ACEXML_Attribute>;

/**
 * @class ACEXML_AttributesImpl AttributesImpl.h "ACEXML/common/AttributesImpl.h"
 *
 * @brief ACEXML_AttributesImpl provides the default implementation
 * of interface ACEXML_Attributes.
 *
 * This class provides a default implementation of the SAX2 Attributes
 * interface, with the addition of manipulators so that the list can
 * be modified or reused.
 *
 * There are two typical uses of this class:
 *
 * - to take a persistent snapshot of an Attributes object in a
 *   startElement event; or
 * - to construct or modify an Attributes object in a SAX2 driver or filter.
 *
 * This class replaces the now-deprecated SAX1 AttributeListImpl
 * class; in addition to supporting the updated Attributes interface
 * rather than the deprecated AttributeList interface, it also
 * includes a much more efficient implementation using a single array
 * rather than a set of Vectors.
 *
 * @sa ACEXML_Attributes
 */
class ACEXML_Export ACEXML_AttributesImpl
  : public ACEXML_Attributes
{
public:
  /**
   * Initialize an AttributesImpl that holds @a size attributes.
   */
  explicit ACEXML_AttributesImpl (int size = ACEXML_AttributesImpl_Default_Size);
  ACEXML_AttributesImpl (ACEXML_AttributesImpl const &attrs);
  ~ACEXML_AttributesImpl () override;

  /**
   * Add a new attribute using the argument(s) supplied.
   * Return -1 if an attribute with the same name already exists.
   */
  virtual int addAttribute (ACEXML_Char const *uri,
                            ACEXML_Char const *localName,
                            ACEXML_Char const *qName,
                            ACEXML_Char const *type,
                            ACEXML_Char const *value);
  virtual int addAttribute (ACEXML_Attribute const &att);

  /**
   *  Check for duplicate attributes.
   */
  virtual int isDuplicate (ACEXML_Char const *uri,
                              ACEXML_Char const *localName,
                              ACEXML_Char const *qName);
  /**
   * Remove an attribute from the array.  Notice that this
   * operation can invalidate previously acquired @a index
   * value.  (It will repack the array.)
   */
  virtual int removeAttribute (size_t index);

  /**
   * Look up the index of an attribute by XML 1.0 qualified name.
   * Return -1 if we fail to find a match.
   */
  int getIndex (ACEXML_Char const *qName) override;

  /**
   * Look up the index of an attribute by Namespace name.
   * Return -1 if we fail to find a match.
   */
  int getIndex (ACEXML_Char const *uri,
                ACEXML_Char const *localPart) override;

  /**
   * Return the number of attributes in the list.
   */
  size_t getLength () override;

  /**
   * Look up an attribute's local name by index.
   * Return 0 if index is out of range.
   */
  ACEXML_Char const *getLocalName (size_t index) override;

  /**
   * Look up an attribute's XML 1.0 qualified name by index.
   * Return 0 if index is out of range.
   */
  ACEXML_Char const *getQName (size_t index) override;

  /**
   * Look up an attribute's type by index.
   * Return 0 if index is out of range.
   */
  ACEXML_Char const *getType (size_t index) override;

  /**
   * Look up an attribute's type by XML 1.0 qualified name.
   * Return 0 if we fail to find a match.
   */
  ACEXML_Char const *getType (ACEXML_Char const *qName) override;

  /**
   * Look up an attribute's type by Namespace name.
   * Return 0 if we fail to find a match.
   */
  ACEXML_Char const *getType (ACEXML_Char const *uri,
                              ACEXML_Char const *localPart) override;

  /**
   * Look up an attribute's Namespace URI by index.
   * Return 0 if index is out of range.
   */
  ACEXML_Char const *getURI (size_t index) override;

  /**
   * Look up an attribute's value by index.
   * Return 0 if index is out of range.
   */
  ACEXML_Char const *getValue (size_t index) override;

  /**
   * Look up an attribute's value by XML 1.0 qualified name.
   * Return 0 if we fail to find a match.
   */
  ACEXML_Char const *getValue (ACEXML_Char const *qName) override;

  /**
   * Look up an attribute's value by Namespace name.
   * Return 0 if we fail to find a match.
   */
  ACEXML_Char const *getValue (ACEXML_Char const *uri,
                               ACEXML_Char const *localPart) override;

  /**
   * Set an attribute at index.  Return -1 if index is out of
   * range.
   */
  virtual int setAttribute (size_t index,
                            ACEXML_Char const *uri,
                            ACEXML_Char const *localName,
                            ACEXML_Char const *qName,
                            ACEXML_Char const *type,
                            ACEXML_Char const *value);

  /**
   * Set the localName of the attribute at @a index.
   * return -1 if @a index is out of range.
   */
  virtual int setLocalName (size_t index,
                            ACEXML_Char const *localName);

  /**
   * Set the qName of the attribute at @a index.
   * return -1 if @a index is out of range.
   */
  virtual int setQName (size_t index,
                        ACEXML_Char const *qName);

  /**
   * Set the URI of the attribute at @a index.
   * return -1 if @a index is out of range.
   */
  virtual int setURI (size_t index,
                      ACEXML_Char const *uri);

  /**
   * Set the type of the attribute at @a index.
   * return -1 if @a index is out of range.
   */
  virtual int setType (size_t index,
                       ACEXML_Char const *type);

  /**
   * Set the value of the attribute at @a index.
   * return -1 if @a index is out of range.
   */
  virtual int setValue (size_t index,
                        ACEXML_Char const *value);
private:
  // Return attrs_.size () when the name is absent.
  size_t find_index (ACEXML_Char const *qName) const;
  size_t find_index (ACEXML_Char const *uri, ACEXML_Char const *localPart) const;

  /// Container for all attributes.
  ACEXML_Attribute_Array attrs_;
};

#if defined (__ACEXML_INLINE__)
# include "ACEXML/common/AttributesImpl.inl"
#endif /* __ACEXML_INLINE__ */

#include /**/ "ace/post.h"

#endif /* ACEXML_ATTRIBUTESIMPL_H */
