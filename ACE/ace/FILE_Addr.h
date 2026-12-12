// -*- C++ -*-

//=============================================================================
/**
 *  @file    FILE_Addr.h
 *
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */
//=============================================================================

#ifndef ACE_FILE_ADDR_H
#define ACE_FILE_ADDR_H
#include /**/ "ace/pre.h"

#include "ace/Addr.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Flag_Manip.h"
#include "ace/os_include/os_dirent.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_FILE_Addr
 *
 * @brief Defines the FILE address family address format.
 */
class ACE_Export ACE_FILE_Addr : public ACE_Addr
{
public:
  /// Default constructor.
  ACE_FILE_Addr ();

  /// Copy constructor.
  ACE_FILE_Addr (ACE_FILE_Addr const &sa);

  /// Acts like a copy constructor.  If @a sa == ACE_Addr::sap_any then
  /// create a temporary filename using ACE_OS::mktemp.
  int set (ACE_FILE_Addr const &sa);

  /// Create a ACE_FILE_Addr from a pathname.
  explicit ACE_FILE_Addr (ACE_TCHAR const *filename);

  /// Create a ACE_FILE_Addr from a pathname.
  int set (ACE_TCHAR const *filename);

  /// Assignment operator.
  ACE_FILE_Addr &operator= (ACE_FILE_Addr const &);

  /// Return a pointer to the address.
  void *get_addr () const override;

  /// Transform the current address into string format.
  virtual int addr_to_string (ACE_TCHAR *addr, size_t) const;

  /// Compare two addresses for equality.
  bool operator == (ACE_FILE_Addr const &SAP) const;

  /// Compare two addresses for inequality.
  bool operator != (ACE_FILE_Addr const &SAP) const;

  /// Return the path name used for the rendezvous point.
  ACE_TCHAR const *get_path_name () const;

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  /// Name of the file.
  ACE_TCHAR filename_[MAXPATHLEN + 1];
};

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/FILE_Addr.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif /* ACE_FILE_ADDR_H */
