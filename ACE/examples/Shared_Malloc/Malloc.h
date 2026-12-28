#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL
class ACE_Allocator;
ACE_END_VERSIONED_NAMESPACE_DECL

/// Allocator singleton.
class Malloc
{
public:
  Malloc &operator= (Malloc const &) = delete;
  Malloc &operator= (Malloc &&) = delete;
  /// Returns the static instance.
  static ACE_Allocator *instance ();

private:
  /// Singleton-only constructor.
  Malloc ();

  static ACE_Allocator *instance_;
  // Malloc Singleton.
};

#endif /* MY_MALLOC_H */
