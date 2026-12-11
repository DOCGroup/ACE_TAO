// -*- C++ -*-

//=============================================================================
/**
 *  @file    UNIX_Addr.h
 *
 *  @author Doug Schmidt
 */
//=============================================================================


#ifndef ACE_UNIX_ADDR_H
#define ACE_UNIX_ADDR_H

#include /**/ "ace/pre.h"

#include /**/ "ace/ACE_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if !defined (ACE_LACKS_UNIX_DOMAIN_SOCKETS)

#include "ace/Addr.h"
#include "ace/Log_Category.h"
#include "ace/ACE.h"
#include "ace/os_include/sys/os_un.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_UNIX_Addr
 *
 * @brief Defines the ``UNIX domain address family'' address format.
 */
class ACE_Export ACE_UNIX_Addr : public ACE_Addr
{
public:
  /// Default constructor.
  ACE_UNIX_Addr ();

  /// Copy constructor.
  ACE_UNIX_Addr (ACE_UNIX_Addr const &sa);

  /// Assignment operator
  ACE_UNIX_Addr& operator= (ACE_UNIX_Addr const&) = default;

  /// Creates an ACE_UNIX_Addr from a string.
  ACE_UNIX_Addr (char const rendezvous_point[]);

  /// Creates an ACE_INET_Addr from a sockaddr_un structure.
  ACE_UNIX_Addr (sockaddr_un const *, int len);

  /// Creates an ACE_UNIX_Addr from another ACE_UNIX_Addr.
  int set (ACE_UNIX_Addr const &sa);

  /// Creates an ACE_UNIX_Addr from a string.
  int set (char const rendezvous_point[]);

  /// Creates an ACE_UNIX_Addr from a sockaddr_un structure.
  int set (sockaddr_un const *, int len);

  /// Return a pointer to the underlying network address.
  void *get_addr () const override;

  /// Set a pointer to the underlying network address.
  void set_addr (void const *addr, int len) override;

  /// Transform the current address into string format.
  virtual int addr_to_string (ACE_TCHAR addr[], size_t) const;

  /// Transform the string into the current addressing format.
  virtual int string_to_addr (char const addr[]);

#if defined (ACE_HAS_WCHAR)
  /// Creates an ACE_UNIX_Addr from a string.
  ACE_UNIX_Addr (wchar_t const rendezvous_point[]);

  /// Creates an ACE_UNIX_Addr from a string.
  int set (wchar_t const rendezvous_point[]);
#endif /* ACE_HAS_WCHAR */

  /// Compare two addresses for equality.
  bool operator == (ACE_UNIX_Addr const &SAP) const;

  /// Compare two addresses for inequality.
  bool operator != (ACE_UNIX_Addr const &SAP) const;

  /// Return the path name of the underlying rendezvous point.
  char const *get_path_name () const;

  /// Computes and returns hash value.
  u_long hash () const override;

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  /// Underlying socket address.
  sockaddr_un unix_addr_;
};

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/UNIX_Addr.inl"
#endif /* __ACE_INLINE__ */

#endif /* ACE_LACKS_UNIX_DOMAIN_SOCKETS */

#include /**/ "ace/post.h"

#endif /* ACE_UNIX_ADDR_H */
