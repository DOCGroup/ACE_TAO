/**
 *  @file Refcountable_T.h
 * @author Doug Schmidt
 * @author Johnny Willemsen
 */
#ifndef ACE_REFCOUNTABLE_T_H
#define ACE_REFCOUNTABLE_T_H
#include /**/ "ace/pre.h"

#include /**/ "ace/ACE_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Synch_Traits.h"
#include "ace/Null_Mutex.h"

#include <atomic>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_Refcountable_T
 *
 * @brief Base class providing an atomic reference count.
 *
 * The count is a @c std::atomic<long>; @a ACE_LOCK is retained for
 * source compatibility and no longer affects synchronization.
 */
template <class ACE_LOCK>
class ACE_Refcountable_T
{
public:
  virtual ~ACE_Refcountable_T () = default;

  /// Copy the current reference count.
  ACE_Refcountable_T (ACE_Refcountable_T const &rhs)
    : refcount_ (rhs.refcount_.load ())
  {
  }

  /// Copy the current reference count.
  ACE_Refcountable_T &operator= (ACE_Refcountable_T const &rhs)
  {
    this->refcount_.store (rhs.refcount_.load ());
    return *this;
  }

  /// Increment refcount
  long increment ();

  /// Decrement refcount
  long decrement ();

  /// Returns the current refcount.
  long refcount () const;

protected:
  /// Protected constructor.
  explicit ACE_Refcountable_T (long refcount);

  /// Current refcount.
  std::atomic<long> refcount_;
};

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/Refcountable_T.inl"
#endif /* __ACE_INLINE__ */

#include "ace/Refcountable_T.cpp"

#include /**/ "ace/post.h"
#endif /*ACE_REFCOUNTABLE_T_H*/
