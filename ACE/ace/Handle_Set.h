/* -*- C++ -*- */

//=============================================================================
/**
 *  @file    Handle_Set.h
 *
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */
//=============================================================================

#ifndef ACE_HANDLE_SET_H
#define ACE_HANDLE_SET_H
#include /**/ "ace/pre.h"

#include /**/ "ace/ACE_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/os_include/sys/os_select.h"
#include "ace/os_include/os_limits.h"

// Default size of the ACE Reactor.
#if defined (FD_SETSIZE)
   int const ACE_FD_SETSIZE = FD_SETSIZE;
#else /* !FD_SETSIZE */
#  define ACE_FD_SETSIZE FD_SETSIZE
#endif /* ACE_FD_SETSIZE */

#if defined(FD_SETSIZE) && defined(__FD_SETSIZE) && (FD_SETSIZE > __FD_SETSIZE)
#error FD_SETSIZE definition is too large, please correct!
#endif

#if !defined (ACE_DEFAULT_SELECT_REACTOR_SIZE)
#  define ACE_DEFAULT_SELECT_REACTOR_SIZE ACE_FD_SETSIZE
#endif /* ACE_DEFAULT_SELECT_REACTOR_SIZE */

#if defined (ACE_WIN32) || defined (ACE_MQX)
# define ACE_HANDLE_SET_USES_FD_ARRAY
#endif

#if defined (ACE_HANDLE_SET_USES_FD_ARRAY) && defined (ACE_HAS_BIG_FD_SET)
# error ACE_HAS_BIG_FD_SET is not supported with array-based fd_set implementations
#endif

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_Handle_Set
 *
 * @brief C++ wrapper facade for the socket @c fd_set abstraction.
 *
 * This abstraction is a very efficient wrapper facade over @c fd_set.
 * The legacy set_bit(), clr_bit(), and is_set() operations silently ignore
 * handles that cannot be represented by the @c fd_set: is_set() returns
 * false and set_bit() and clr_bit() leave the set unchanged. The
 * corresponding checked operations reject such handles and report the
 * error.
 */
class ACE_Export ACE_Handle_Set
{
public:
  friend class ACE_Handle_Set_Iterator;

  static constexpr int MAXSIZE = ACE_FD_SETSIZE;

  /// Constructor, initializes the bitmask to all 0s.
  ACE_Handle_Set ();
  ~ACE_Handle_Set () = default;

  /**
   * Constructor, initializes the handle set from a given mask.
   */
  ACE_Handle_Set (fd_set const &mask);

  /// @name Methods for manipulating bitsets
  /// @{
  /// Initialize the bitmask to all 0s and reset the associated fields.
  void reset ();

  /**
   * Checks whether @a handle is enabled. On bitmap-based platforms a
   * handle outside the range [0, ACE_FD_SETSIZE) is never enabled.
   */
  bool is_set (ACE_HANDLE handle) const;

  /**
   * Checks whether @a handle is enabled after validating that it can be
   * represented by this handle set.
   *
   * @retval 1 The handle is enabled.
   * @retval 0 The handle is not enabled.
   * @retval -1 The handle is invalid.
   *
   * On failure, errno is set to @c EBADF for an invalid handle or @c EINVAL
   * when the handle is outside the range represented by this set.
   */
  int is_set_checked (ACE_HANDLE handle) const;

  /// Enables @a handle. An invalid or out-of-range handle is ignored;
  /// the set capacity is not checked.
  void set_bit (ACE_HANDLE handle);

  /**
   * Enables @a handle after validating that it can be represented by this
   * handle set.
   *
   * @retval 0 Success.
   * @retval -1 The handle is invalid or the handle set is full.
   *
   * On failure, errno is set to @c EBADF for an invalid handle, @c EINVAL
   * when the handle is outside the range represented by this set, or
   * @c ENOSPC when an array-based handle set is full.
   */
  int set_bit_checked (ACE_HANDLE handle);

  /// Disables @a handle. An invalid or out-of-range handle is ignored.
  void clr_bit (ACE_HANDLE handle);

  /**
   * Disables @a handle after validating that it can be represented by this
   * handle set.
   *
   * @retval 0 Success.
   * @retval -1 The handle is invalid.
   *
   * On failure, errno is set to @c EBADF for an invalid handle or @c EINVAL
   * when the handle is outside the range represented by this set.
   */
  int clr_bit_checked (ACE_HANDLE handle);

  /// Returns a count of the number of enabled bits.
  int num_set () const;

  /// Returns the number of the large bit.
  ACE_HANDLE max_set () const;

  /**
   * Width argument for a system @c select call using this handle set.
   *
   * On bitmap builds this is the highest handle in the set + 1 (0 for an
   * empty set). On Windows it is always 0, also for a non-empty set,
   * because Winsock ignores the width. On MQX it is the number of
   * entries in the descriptor array. The value is therefore only
   * meaningful as the first argument of @c select() or as the argument
   * of sync(); do not use it as a handle, a handle count, or a loop bound.
   */
  int select_width () const;

  /**
   * Rescan the underlying @c fd_set up to the select @a width to find the
   * new @c max_handle (highest bit set) and @c size (how many bits set)
   * values. This is useful for evaluating the changes after the handle
   * set has been manipulated in some way other than member functions; for
   * example, after @c select() modifies the @c fd_set.
   *
   * @a width is a select width (highest handle + 1), not a handle: pass
   * select_width() (or the width given to @c select()), never max_set().
   * Bits in words above the one that holds handle @a width - 1 are
   * cleared, so the set never contains a handle it does not count; a
   * width that is too small therefore drops the highest handle whenever
   * it starts a new word.
   *
   * A zero width does not empty the set: it rescans the full bitmap and
   * keeps all of its bits, matching @c select() with width 0, which leaves
   * the sets untouched. A negative width resets the set. On fd_array
   * builds (Windows, MQX) the set is maintained by the array itself and
   * sync() ignores @a width.
   */
  void sync (int width);

  /// @}

  /// Returns a pointer to the underlying @c fd_set.  Returns nullptr if
  /// there are no handle bits set (@c num_set() == 0).
  operator fd_set *();

  /// Returns a pointer to the underlying @c fd_set.  Returns nullptr if
  /// there are no handle bits set (@c num_set() == 0).
  fd_set *fdset ();

  ACE_Handle_Set &operator= (ACE_Handle_Set const &) = default;
  ACE_Handle_Set (ACE_Handle_Set const &) = default;
  ACE_Handle_Set &operator= (ACE_Handle_Set &&) = default;
  ACE_Handle_Set (ACE_Handle_Set &&) = default;

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  /// Returns zero when @a handle is valid, otherwise an errno value.
  static int handle_error (ACE_HANDLE handle);

  /// @name Unvalidated operations
  /// The public operations validate @a handle with handle_error() once
  /// and then use these.
  /// @{
  bool is_set_i (ACE_HANDLE handle) const;
  void set_bit_i (ACE_HANDLE handle);
  void clr_bit_i (ACE_HANDLE handle);
  /// @}

#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  /// Converts @a handle to the socket type stored in the native
  /// @c fd_array.
  static SOCKET to_socket (ACE_HANDLE handle);
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  /// Size of the set, i.e., a count of the number of enabled bits.
  /// Array-based sets use the native @c fd_count instead.
  int size_ {};
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */

  /// Current max handle.
  ACE_HANDLE max_handle_ {ACE_INVALID_HANDLE};

#if defined (ACE_HAS_BIG_FD_SET)
  /// Current min handle.
  ACE_HANDLE min_handle_ {NUM_WORDS * WORDSIZE};
#endif /* ACE_HAS_BIG_FD_SET */

  /// Bitmask. Not value-initialized: FD_ZERO is much cheaper than
  /// zeroing an array-based fd_set.
  fd_set mask_;

  static constexpr int WORDSIZE = NFDBITS;
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  static constexpr int NUM_WORDS = howmany (MAXSIZE, NFDBITS);
  // sync() and the iterators index every word below NUM_WORDS; a
  // FD_SETSIZE larger than the native fd_set (e.g. on Darwin) would
  // make them access memory past mask_.
  static_assert (NUM_WORDS * sizeof (fd_mask) <= sizeof (fd_set),
                 "FD_SETSIZE is larger than the native fd_set");
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */

  /// Counts the number of bits enabled in N.
  static int count_bits (u_long n);

#if defined (ACE_HAS_BIG_FD_SET)
  /// Find the position of the bit counting from right to left.
  static int bitpos (u_long bit);
#endif /* ACE_HAS_BIG_FD_SET */

  /// Resets the @c max_handle_ after a clear of the original
  /// @c max_handle_, scanning down from the select @a width.
  void set_max (int width);
};

/**
 * @class ACE_Handle_Set_Iterator
 *
 * @brief Iterator for the ACE_Handle_Set abstraction.
 */
class ACE_Export ACE_Handle_Set_Iterator
{
public:
  /// Constructor.
  ACE_Handle_Set_Iterator (ACE_Handle_Set const &hs);
  ACE_Handle_Set_Iterator () = delete;
  ~ACE_Handle_Set_Iterator () = default;

  /// Reset the state of the iterator by reinitializing the state
  /// that we maintain.
  void reset_state ();

  /**
   * "Next" operator.  Returns the next unseen ACE_HANDLE in the
   * @c Handle_Set up to @c handle_set_.max_handle_. When all the
   * handles have been seen returns @c ACE_INVALID_HANDLE. Advances
   * the iterator automatically, so you need not call @c operator++
   * (which is now obsolete).
   */
  ACE_HANDLE operator () ();

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  /// The Handle_Set we are iterating through.
  ACE_Handle_Set const &handles_;

  /// Index of the bit we're examining in the current word_num_() word.
#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  u_int handle_index_ {};
#elif !defined (ACE_HAS_BIG_FD_SET)
  int handle_index_ {};
#elif defined (ACE_HAS_BIG_FD_SET)
  int handle_index_ {};
  u_long oldlsb_ {};
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */

  /// Number of the word we're iterating over (typically between 0..7).
  int word_num_;

#if defined (ACE_HAS_BIG_FD_SET)
  /// Number max of the words with a possible bit on.
  int word_max_;
#endif /* ACE_HAS_BIG_FD_SET */

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY) && !defined (ACE_HAS_BIG_FD_SET)
  /// Value of the bits in the word we're iterating on.
  fd_mask word_val_;
#elif !defined (ACE_HANDLE_SET_USES_FD_ARRAY) && defined (ACE_HAS_BIG_FD_SET)
  /// Value of the bits in the word we're iterating on.
  u_long word_val_;
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY && !ACE_HAS_BIG_FD_SET */
};

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/Handle_Set.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif /* ACE_HANDLE_SET */
