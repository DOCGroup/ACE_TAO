/**
 *  @file Bound_Ptr.h
 *  @author Christopher Kohlhoff <chris@kohlhoff.com>
 *  @author Boris Kolpackov <boris@codesynthesis.com>
 */

#ifndef ACE_BOUND_PTR_H
#define ACE_BOUND_PTR_H

#include /**/ "ace/pre.h"

#include /**/ "ace/config-all.h"

#include <memory>
#include <type_traits>

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_Bound_Ptr_Counter
 *
 * @brief An ACE_Bound_Ptr_Counter&lt;ACE_LOCK&gt; object encapsulates an
 *        object reference count.
 *
 * Do not use this class directly, use ACE_Strong_Bound_Ptr or
 * ACE_Weak_Bound_Ptr instead.
 */
template <class ACE_LOCK>
class ACE_Bound_Ptr_Counter
{
public:
  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

  ACE_Bound_Ptr_Counter (long init_obj_ref_count = 0);
  ~ACE_Bound_Ptr_Counter () = default;

  /// Create an @c ACE_Bound_Ptr_Counter with @c ACE_LOCK and initialize the
  /// reference count to indicate ownership by a strong pointer.
  static ACE_Bound_Ptr_Counter<ACE_LOCK> *create_strong ();

  /// Increase both the object and counter reference counts and return
  /// the new object reference count. A return value of -1 indicates
  /// that the object has already been destroyed.
  static long attach_strong (ACE_Bound_Ptr_Counter<ACE_LOCK> *counter);

  /// Decreases both the object and counter reference counts and
  /// deletes whichever has no more references. Returns the new object
  /// reference count.
  static long detach_strong (ACE_Bound_Ptr_Counter<ACE_LOCK> *counter);

  /// Create an @c ACE_Bound_Ptr_Counter with @c ACE_LOCK and initialize the
  /// reference count to indicate no ownership.
  static ACE_Bound_Ptr_Counter<ACE_LOCK> *create_weak ();

  /// Increase the counter reference count and return argument.
  static void attach_weak (ACE_Bound_Ptr_Counter<ACE_LOCK> *counter);

  /// Decreases the counter reference count and deletes the counter if
  /// it has no more references.
  static void detach_weak (ACE_Bound_Ptr_Counter<ACE_LOCK> *counter);

  /// Determine whether the object has been deleted.
  static bool object_was_deleted (ACE_Bound_Ptr_Counter<ACE_LOCK> *counter);

private:
  /// Allocate a new @c ACE_Bound_Ptr_Counter instance with @c ACE_LOCK,
  /// returning NULL if it cannot be created.
  static ACE_Bound_Ptr_Counter<ACE_LOCK> *internal_create (long init_obj_ref_count);

private:
  /// Reference count of underlying object. Is set to -1 once the
  /// object has been destroyed to indicate to all weak pointers that
  /// it is no longer valid.
  long obj_ref_count_;

  /// Reference count of this counter.
  long self_ref_count_;

  /// Mutex variable to synchronize access to the reference counts.
  ACE_LOCK lock_;
};

// Forward decl.
template <class X, class ACE_LOCK> class ACE_Weak_Bound_Ptr;

/**
 * @class ACE_Strong_Bound_Ptr
 *
 * @brief This class implements support for a reference counted
 *        pointer.
 *
 * Assigning or copying instances of an ACE_Strong_Bound_Ptr will
 * automatically increment the reference count of the underlying object.
 * When the last instance of an ACE_Strong_Bound_Ptr that references a
 * particular object is destroyed or overwritten, it will invoke delete
 * on its underlying pointer.
 * Explicit static and dynamic pointer casts share the reference count;
 * a failed dynamic cast returns an empty pointer.
 */
template <class X, class ACE_LOCK>
class ACE_Strong_Bound_Ptr
{
public:
  /// Take ownership of @a p. If creating the reference counter throws,
  /// delete @a p before propagating the exception.
  explicit ACE_Strong_Bound_Ptr (X *p = nullptr);

  /// Copy constructor binds @c this and @a r to the same object.
  ACE_Strong_Bound_Ptr (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Constructor binds @c this and @a r to the same object.
  ACE_Strong_Bound_Ptr (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Copy constructor binds @c this and @a r to the same object if
  /// Y* can be implicitly converted to X*.
  template <class Y, std::enable_if_t<std::is_convertible_v<Y *, X *>, int> = 0>
  ACE_Strong_Bound_Ptr (ACE_Strong_Bound_Ptr<Y, ACE_LOCK> const &r)
      : counter_ (r.counter_),
        ptr_ (r.ptr_)
  {
    COUNTER::attach_strong (this->counter_);
  }

  /// Cast with static_cast while sharing the source's reference count.
  template <class Y>
  static ACE_Strong_Bound_Ptr static_pointer_cast (
    ACE_Strong_Bound_Ptr<Y, ACE_LOCK> const &r)
  {
    return ACE_Strong_Bound_Ptr (r, static_cast<X *> (r.ptr_));
  }

  template <class Y>
  static ACE_Strong_Bound_Ptr dynamic_pointer_cast (
    ACE_Strong_Bound_Ptr<Y, ACE_LOCK> const &r)
  {
    X * const p = dynamic_cast<X *> (r.ptr_);
    if (p != nullptr)
      {
        return ACE_Strong_Bound_Ptr (r, p);
      }
    return ACE_Strong_Bound_Ptr ();
  }

  ~ACE_Strong_Bound_Ptr ();

  /// Assignment operator that binds @c this and @a r to the same object.
  void operator = (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Assignment operator that binds @c this and @a r to the same object.
  void operator = (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Assignment operator that binds @c this and @a r to the same object
  /// if Y* can be implicitly converted to X*.
  template <class Y, std::enable_if_t<std::is_convertible_v<Y *, X *>, int> = 0>
  ACE_Strong_Bound_Ptr<X, ACE_LOCK>&
  operator= (ACE_Strong_Bound_Ptr<Y, ACE_LOCK> const &r)
  {
    COUNTER *new_counter = r.counter_;
    X* new_ptr = r.ptr_;
    COUNTER::attach_strong (new_counter);
    if (COUNTER::detach_strong (this->counter_) == 0)
      {
        delete this->ptr_;
      }
    this->counter_ = new_counter;
    this->ptr_ = new_ptr;

    return *this;
  }

  /// Equality operator that returns @c true if both
  /// ACE_Strong_Bound_Ptr instances point to the same underlying
  /// object.
  /**
   * @note It also returns @c true if both objects have just been
   *       instantiated and not used yet.
   */
  bool operator == (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Equality operator that returns true if the ACE_Strong_Bound_Ptr
  /// and ACE_Weak_Bound_Ptr objects point to the same underlying
  /// object.
  /**
   * @note It also returns @c true if both objects have just been
   *       instantiated and not used yet.
   */
  bool operator == (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Equality operator that returns @c true if the
  /// ACE_Strong_Bound_Ptr and the raw pointer point to the same
  /// underlying object.
  bool operator == (X *p) const;

  /// Inequality operator, which is the opposite of equality.
  bool operator != (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Inequality operator, which is the opposite of equality.
  bool operator != (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Inequality operator, which is the opposite of equality.
  bool operator != (X *p) const;

  /// Redirection operator
  X *operator-> () const;

  /// Dereference operator
  X &operator * () const;

  /// Get the pointer value.
  X *get () const;

  /// Replace the managed object with @a p. Passing the current non-null
  /// pointer has no effect. If creating the new reference counter throws,
  /// delete the incoming object and retain the current one.
  void reset (X *p = nullptr);

  /// Allows us to check for NULL on all ACE_Strong_Bound_Ptr
  /// objects.
  bool null () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  friend class ACE_Weak_Bound_Ptr<X, ACE_LOCK>;

  template <class Y, class L>
  friend class ACE_Strong_Bound_Ptr;

  /// The ACE_Bound_Ptr_Counter type.
  using COUNTER = ACE_Bound_Ptr_Counter<ACE_LOCK>;

  template <class Y>
  ACE_Strong_Bound_Ptr (ACE_Strong_Bound_Ptr<Y, ACE_LOCK> const &r, X *p)
    : counter_ (r.counter_), ptr_ (p)
  {
    COUNTER::attach_strong (this->counter_);
  }

  /// The reference counter.
  COUNTER *counter_;

  /// The underlying object.
  X *ptr_;
};

/**
 * @class ACE_Weak_Bound_Ptr
 *
 * @brief This class implements support for a weak pointer that complements
 * ACE_Strong_Bound_Ptr.
 *
 * Unlike ACE_Strong_Bound_Ptr, assigning or copying instances of an
 * ACE_Weak_Bound_Ptr will not automatically increment the reference
 * count of the underlying object. What ACE_Weak_Bound_Ptr does is
 * preserve the knowledge that the object is in fact reference
 * counted, and thus provides an alternative to raw pointers where
 * non-ownership associations must be maintained. When the last
 * instance of an ACE_Strong_Bound_Ptr that references a particular
 * object is destroyed or overwritten, the corresponding
 * ACE_Weak_Bound_Ptr instances are set to NULL.
 */
template <class X, class ACE_LOCK>
class ACE_Weak_Bound_Ptr
{
public:
  /// Constructor that initializes an ACE_Weak_Bound_Ptr to point to
  /// the object \<p\> immediately.
  explicit ACE_Weak_Bound_Ptr (X *p = nullptr);

  /// Copy constructor binds @c this and @a r to the same object.
  ACE_Weak_Bound_Ptr (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Constructor binds @c this and @a r to the same object.
  ACE_Weak_Bound_Ptr (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r);

  ~ACE_Weak_Bound_Ptr ();

  /// Assignment operator that binds @c this and @a r to the same object.
  void operator = (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Assignment operator that binds @c this and @a r to the same object.
  void operator = (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r);

  /// Equality operator that returns @c true if both
  /// ACE_Weak_Bound_Ptr objects point to the same underlying object.
  /**
   * @note It also returns @c true if both objects have just been
   *       instantiated and not used yet.
   */
  bool operator == (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Equality operator that returns @c true if the ACE_Weak_Bound_Ptr
  /// and ACE_Strong_Bound_Ptr objects point to the same underlying
  /// object.
  /**
   * @note It also returns @c true if both objects have just been
   *       instantiated and not used yet.
   */
  bool operator == (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Equality operator that returns @c true if the ACE_Weak_Bound_Ptr
  /// and the raw pointer point to the same underlying object.
  bool operator == (X *p) const;

  /// Inequality operator, which is the opposite of equality.
  bool operator != (ACE_Weak_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Inequality operator, which is the opposite of equality.
  bool operator != (ACE_Strong_Bound_Ptr<X, ACE_LOCK> const &r) const;

  /// Inequality operator, which is the opposite of equality.
  bool operator != (X *p) const;

  /// Redirection operator.
  /**
   * It returns a temporary strong pointer and makes use of the
   * chaining properties of operator-> to ensure that the underlying
   * object does not disappear while you are using it.  If you are
   * certain of the lifetimes of the object, and do not want to incur
   * the locking overhead, then use the unsafe_get method instead.
   */
  ACE_Strong_Bound_Ptr<X, ACE_LOCK> operator-> () const;

  /// Obtain a strong pointer corresponding to this weak pointer. This
  /// function is useful to create a temporary strong pointer for
  /// conversion to a reference.
  ACE_Strong_Bound_Ptr<X, ACE_LOCK> strong () const;

  /// Get the pointer value. Warning: this does not affect the
  /// reference count of the underlying object, so it may disappear on
  /// you while you are using it if you are not careful.
  X *unsafe_get () const;

  /// Resets the ACE_Weak_Bound_Ptr to refer to a different underlying
  /// object.
  void reset (X *p = nullptr);

  /// Increment the reference count on the underlying object.
  /**
   * Returns the new reference count on the object. This function may
   * be used to integrate the bound pointers into an external
   * reference counting mechanism such as those used by COM or CORBA
   * servants.
   */
  long add_ref ();

  /// Decrement the reference count on the underlying object, which is deleted
  /// if the count has reached zero.
  /**
   * Returns the new reference count on the object.  This function may
   * be used to integrate the bound pointers into an external
   * reference counting mechanism such as those used by COM or CORBA
   * servants.
   */
  long remove_ref ();

  /// Allows us to check for NULL on all ACE_Weak_Bound_Ptr objects.
  bool null () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  friend class ACE_Strong_Bound_Ptr<X, ACE_LOCK>;

  /// The ACE_Bound_Ptr_Counter type.
  using COUNTER = ACE_Bound_Ptr_Counter<ACE_LOCK>;

  /// The reference counter.
  COUNTER *counter_;

  /// The underlying object.
  X *ptr_;
};

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/Bound_Ptr.inl"
#endif /* __ACE_INLINE__ */

#include "ace/Bound_Ptr.cpp"

#include /**/ "ace/post.h"

#endif /* ACE_BOUND_PTR_H */
