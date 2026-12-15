//=============================================================================
/**
 *  @file    SAXExceptions.h
 *
 *  @author Nanbor Wang <nanbor@cs.wustl.edu>
 */
//=============================================================================

#ifndef _ACEXML_SAXEXCEPTIONS_H_
#define _ACEXML_SAXEXCEPTIONS_H_

#include /**/ "ace/pre.h"
#include "ACEXML/common/ACEXML_Export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ACEXML/common/Exception.h"

/**
 * @class ACEXML_SAXException
 *
 * @brief ACEXML_SAXException
 *
 * ACEXML_SAXException is the mother of all SAX related exceptions.
 */
class ACEXML_Export ACEXML_SAXException : public ACEXML_Exception
{
public:
  /// Default constructor.
  ACEXML_SAXException ();

  /// Constructor initializing the exception message.
  ACEXML_SAXException (ACEXML_Char const *msg);

  /// Assignment operator
  ACEXML_SAXException& operator= (ACEXML_SAXException const& src);

  /// Copy constructor.
  ACEXML_SAXException (ACEXML_SAXException const &ex);

  /// Destructor.
  ~ACEXML_SAXException () override;

  /// Throw the exception.
  void _raise () override;

  /// Static narrow operation.
  static ACEXML_SAXException* _downcast (ACEXML_Exception* ex);

  /// Return the name of the exception.
  ACEXML_Char const *id () const override;

  /// Return the extra message accompanying the exception.
  ACEXML_Char const *message () const;

  ACEXML_Exception *duplicate () const override;

  int is_a (ACEXML_Char const *name) override;

  void print () const override;

protected:
  static ACEXML_Char const * exception_name_;

  /// A message providing more information about the exception being thrown.
  ACEXML_Char *message_;
};

/**
 * @class ACEXML_SAXNotSupportedException SAXExceptions.h "ACEXML/common/SAXExceptions.h"
 *
 * @brief ACEXML_SAXNotSupportedException
 */
class ACEXML_Export ACEXML_SAXNotSupportedException
  : public ACEXML_SAXException
{
public:
  /// Default constructor.
  ACEXML_SAXNotSupportedException ();

  /// Copy constructor.
  ACEXML_SAXNotSupportedException (ACEXML_SAXNotSupportedException const &ex);

  /// Assignment operator
  ACEXML_SAXNotSupportedException& operator= (ACEXML_SAXNotSupportedException const &ex);

  /// Constructor which accepts an informational message
  ACEXML_SAXNotSupportedException (ACEXML_Char const* msg);

  /// Destructor.
  ~ACEXML_SAXNotSupportedException () override;

  /// Throw the exception.
  void _raise () override;

  /// Static narrow operation.
  static ACEXML_SAXNotSupportedException* _downcast (ACEXML_Exception* ex);

  ACEXML_Char const *id () const override;

  ACEXML_Exception *duplicate () const override;

  int is_a (ACEXML_Char const *name) override;

  void print () const override;

protected:
  static ACEXML_Char const exception_name_[];
};

/**
 * @class ACEXML_SAXNotRecognizedException SAXExceptions.h "ACEXML/common/SAXExceptions.h"
 *
 * @brief ACEXML_SAXNotRecognizedException
 */
class ACEXML_Export ACEXML_SAXNotRecognizedException
  : public ACEXML_SAXException
{
public:
  /// Default constructor.
  ACEXML_SAXNotRecognizedException ();

  /// Constructor with an initializing exception message.
  ACEXML_SAXNotRecognizedException (ACEXML_Char const *msg);

  /// Copy constructor.
  ACEXML_SAXNotRecognizedException (ACEXML_SAXNotRecognizedException const &ex);

  /// Assignment operator.
  ACEXML_SAXNotRecognizedException& operator= (ACEXML_SAXNotRecognizedException const &ex);

  /// Destructor.
  ~ACEXML_SAXNotRecognizedException () override;

  /// Throw the exception.
  void _raise () override;

  /// Static narrow operation.
  static ACEXML_SAXNotRecognizedException* _downcast (ACEXML_Exception* ex);

  ACEXML_Char const *id () const override;

  ACEXML_Exception *duplicate () const override;

  int is_a (ACEXML_Char const *name) override;

  void print () const override;

protected:
  static ACEXML_Char const exception_name_[];
};

/**
 * @class ACEXML_SAXParseException SAXExceptions.h "ACEXML/common/SAXExceptions.h"
 *
 * @brief ACEXML_SAXParseException
 */
class ACEXML_Export ACEXML_SAXParseException
  : public ACEXML_SAXException
{
public:
  /// Default constructor.
  ACEXML_SAXParseException ();

  /// Constructor with an initializing exception message.
  ACEXML_SAXParseException (ACEXML_Char const *msg);

  /// Copy constructor.
  ACEXML_SAXParseException (ACEXML_SAXParseException const &ex);

  /// Assignment operator.
  ACEXML_SAXParseException& operator= (ACEXML_SAXParseException const &ex);

  /// Destructor.
  ~ACEXML_SAXParseException () override;

  /// Throw the exception.
  void _raise () override;

  /// Static narrow operation.
  static ACEXML_SAXParseException* _downcast (ACEXML_Exception* ex);

  ACEXML_Char const *id () const override;

  ACEXML_Exception *duplicate () const override;

  int is_a (ACEXML_Char const *name) override;

  void print () const override;

protected:
  static ACEXML_Char const exception_name_[];
};

#if defined (__ACEXML_INLINE__)
# include "ACEXML/common/SAXExceptions.inl"
#endif /* __ACEXML_INLINE__ */

#include /**/ "ace/post.h"

#endif /* _ACEXML_SAXEXCEPTIONS_H_ */
