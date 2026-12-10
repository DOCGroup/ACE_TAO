
//=============================================================================
/**
 *  @file    Handle_Set_Test.cpp
 *
 *    This test illustrates the use of ACE_Handle_Set to maintain a
 *    set of handles. No command line arguments are needed to run
 *    the test.
 *
 *  @author Prashant Jain <pjain@cs.wustl.edu>
 */
//=============================================================================

#include "test_config.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_sys_select.h"
#include "ace/Profile_Timer.h"
#include "ace/Handle_Set.h"
#include "ace/ACE.h"
#include "ace/INET_Addr.h"
#include "ace/SOCK_Dgram.h"
#include "ace/Containers.h"

#include <algorithm>
#include <cstdint>
#include <utility>

static ACE_HANDLE
make_handle (int value)
{
#if defined (ACE_WIN32)
  // Array-based sets only store the values, so fake sockets are fine.
  return reinterpret_cast<ACE_HANDLE> (static_cast<std::uintptr_t> (value + 1));
#else
  return static_cast<ACE_HANDLE> (value);
#endif /* ACE_WIN32 */
}

// Verify that @a handle_set holds exactly the @a count handles in
// @a expected, through every observer the class offers.
static void
check_contents (ACE_Handle_Set &handle_set,
                ACE_HANDLE const expected[],
                size_t count)
{
  ACE_TEST_ASSERT (handle_set.num_set () == static_cast<int> (count));
  ACE_TEST_ASSERT ((handle_set.fdset () == nullptr) == (count == 0));
  ACE_TEST_ASSERT (static_cast<fd_set *> (handle_set) == handle_set.fdset ());
  for (size_t i {}; i < count; ++i)
    {
      ACE_TEST_ASSERT (handle_set.is_set (expected[i]));
    }

  bool seen[8] {};
  ACE_TEST_ASSERT (count <= sizeof seen / sizeof seen[0]);
  size_t found {};
  ACE_Handle_Set_Iterator iter (handle_set);
  for (ACE_HANDLE handle = iter (); handle != ACE_INVALID_HANDLE; handle = iter ())
    {
      bool matched = false;
      for (size_t i {}; i < count; ++i)
        {
          if (handle == expected[i])
            {
              ACE_TEST_ASSERT (!seen[i]);
              seen[i] = true;
              matched = true;
            }
        }
      ACE_TEST_ASSERT (matched);
      ++found;
    }
  ACE_TEST_ASSERT (found == count);

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  ACE_HANDLE max_handle = ACE_INVALID_HANDLE;
  for (size_t i {}; i < count; ++i)
    {
      max_handle = (std::max) (max_handle, expected[i]);
    }
  ACE_TEST_ASSERT (handle_set.max_set () == max_handle);
  ACE_TEST_ASSERT (handle_set.select_width () == max_handle + 1);
#else
  if (count == 0)
    {
      ACE_TEST_ASSERT (handle_set.select_width () == 0);
    }
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */

  // Exercise dump() on every state; it only prints with ACE_HAS_DUMP.
  handle_set.dump ();
}

// Append make_handle (@a value) to @a out when it fits in the set and is
// not already present. Keeps the test independent of the set capacity.
static void
add_unique (ACE_HANDLE out[], size_t &count, size_t capacity, int value)
{
  if (value < 0 || value >= ACE_Handle_Set::MAXSIZE || count == capacity)
    {
      return;
    }
  ACE_HANDLE const handle = make_handle (value);
  for (size_t i {}; i < count; ++i)
    {
      if (out[i] == handle)
        {
          return;
        }
    }
  out[count++] = handle;
}

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
// Number of handles in one word of the native bitmap.
static int const word_bits = NFDBITS;
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */

static void
test_construction_and_copy ()
{
  // Ascending, distinct handles that fit: low values, the first handle of
  // the second bitmap word when there is one, and the largest handle.
  ACE_HANDLE handles[4] {};
  size_t handle_count {};
  add_unique (handles, handle_count, 4, 1);
  add_unique (handles, handle_count, 4, 5);
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  add_unique (handles, handle_count, 4, word_bits);
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */
  add_unique (handles, handle_count, 4, ACE_Handle_Set::MAXSIZE - 1);
  ACE_TEST_ASSERT (handle_count >= 2);

  // Default construction gives an empty set.
  ACE_Handle_Set empty;
  check_contents (empty, nullptr, 0);
  ACE_TEST_ASSERT (!empty.is_set (handles[0]));
  ACE_TEST_ASSERT (empty.max_set () == ACE_INVALID_HANDLE);

  ACE_Handle_Set populated;
  for (size_t i {}; i < handle_count; ++i)
    {
      ACE_TEST_ASSERT (populated.set_bit_checked (handles[i]) == 0);
    }
  check_contents (populated, handles, handle_count);

  // Construction from a native fd_set, empty and populated.
  fd_set native;
  FD_ZERO (&native);
  ACE_Handle_Set from_empty_native (native);
  check_contents (from_empty_native, nullptr, 0);
  ACE_TEST_ASSERT (from_empty_native.max_set () == ACE_INVALID_HANDLE);

  ACE_Handle_Set from_native (*populated.fdset ());
  check_contents (from_native, handles, handle_count);

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  // Bits set directly in the native mask, including handle 0 and a
  // handle that is not word aligned, must be found by sync().
  ACE_HANDLE raw[3] {};
  size_t raw_count {};
  add_unique (raw, raw_count, 3, 0);
  add_unique (raw, raw_count, 3, word_bits + 6);
  add_unique (raw, raw_count, 3, ACE_Handle_Set::MAXSIZE - 1);
  FD_ZERO (&native);
  for (size_t i {}; i < raw_count; ++i)
    {
      FD_SET (raw[i], &native);
    }
  ACE_Handle_Set from_raw (native);
  check_contents (from_raw, raw, raw_count);
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */

  // Copy construction is a deep, independent copy.
  ACE_Handle_Set copy (populated);
  check_contents (copy, handles, handle_count);
  copy.clr_bit (handles[0]);
  check_contents (copy, handles + 1, handle_count - 1);
  check_contents (populated, handles, handle_count);

  ACE_Handle_Set copy_of_empty (empty);
  check_contents (copy_of_empty, nullptr, 0);

  // A set emptied with clr_bit() can be copied and reused; only the new
  // bit may show up afterwards.
  ACE_Handle_Set emptied (populated);
  for (size_t i {}; i < handle_count; ++i)
    {
      emptied.clr_bit (handles[i]);
    }
  check_contents (emptied, nullptr, 0);
  ACE_Handle_Set copy_of_emptied (emptied);
  check_contents (copy_of_emptied, nullptr, 0);
  ACE_TEST_ASSERT (copy_of_emptied.set_bit_checked (handles[1]) == 0);
  check_contents (copy_of_emptied, handles + 1, 1);

  // A lower handle than any set before must still be iterated.
  ACE_TEST_ASSERT (copy_of_emptied.set_bit_checked (handles[0]) == 0);
  check_contents (copy_of_emptied, handles, 2);

  // Copy assignment onto an empty and onto a populated target.
  ACE_Handle_Set assigned;
  assigned = populated;
  check_contents (assigned, handles, handle_count);
  assigned = empty;
  check_contents (assigned, nullptr, 0);
  ACE_TEST_ASSERT (assigned.max_set () == ACE_INVALID_HANDLE);
  assigned = populated;
  ACE_Handle_Set const &self = assigned;
  assigned = self;
  check_contents (assigned, handles, handle_count);

  // Move construction and move assignment keep the contents.
  ACE_Handle_Set moved (std::move (assigned));
  check_contents (moved, handles, handle_count);
  ACE_Handle_Set move_assigned;
  ACE_TEST_ASSERT (move_assigned.set_bit_checked (handles[handle_count - 1]) == 0);
  move_assigned = std::move (moved);
  check_contents (move_assigned, handles, handle_count);

  // reset() returns to the default-constructed state, after which a low
  // handle is iterated again.
  move_assigned.reset ();
  check_contents (move_assigned, nullptr, 0);
  ACE_TEST_ASSERT (move_assigned.max_set () == ACE_INVALID_HANDLE);
  ACE_TEST_ASSERT (move_assigned.set_bit_checked (handles[0]) == 0);
  check_contents (move_assigned, handles, 1);
}

#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
// Every handle the set reports as present must be counted, iterated and
// covered by max_set(), whatever sync() was given.
static void
check_consistent (ACE_Handle_Set &handle_set)
{
  int members {};
  ACE_HANDLE highest = ACE_INVALID_HANDLE;
  for (ACE_HANDLE handle {}; handle < ACE_Handle_Set::MAXSIZE; ++handle)
    {
      if (handle_set.is_set (handle))
        {
          ++members;
          highest = handle;
        }
    }
  ACE_TEST_ASSERT (handle_set.num_set () == members);
  ACE_TEST_ASSERT (handle_set.max_set () == highest);

  int iterated {};
  ACE_Handle_Set_Iterator iter (handle_set);
  while (iter () != ACE_INVALID_HANDLE)
    {
      ++iterated;
    }
  ACE_TEST_ASSERT (iterated == members);
}

static void
test_partial_sync ()
{
  // A handle in a word above the requested width is discarded rather than
  // left behind uncounted, and can be added again afterwards.
  ACE_HANDLE const high = ACE_Handle_Set::MAXSIZE - 1;
  if (high >= word_bits)
    {
      ACE_Handle_Set handle_set;
      ACE_TEST_ASSERT (handle_set.set_bit_checked (high) == 0);
      handle_set.sync (1);
      check_consistent (handle_set);
      ACE_TEST_ASSERT (handle_set.num_set () == 0 && !handle_set.is_set (high));
      ACE_TEST_ASSERT (handle_set.set_bit_checked (high) == 0);
      check_consistent (handle_set);
      ACE_TEST_ASSERT (handle_set.num_set () == 1);
      ACE_TEST_ASSERT (handle_set.select_width () == high + 1);
    }

  // The word holding handle width - 1 is kept whole. A width one short of
  // the highest handle therefore keeps that handle when it shares a word
  // with a lower handle...
  if (ACE_Handle_Set::MAXSIZE > 7)
    {
      ACE_Handle_Set handle_set;
      ACE_TEST_ASSERT (handle_set.set_bit_checked (3) == 0);
      ACE_TEST_ASSERT (handle_set.set_bit_checked (7) == 0);
      handle_set.sync (handle_set.max_set ());
      check_consistent (handle_set);
      ACE_TEST_ASSERT (handle_set.num_set () == 2 && handle_set.is_set (7));
    }

  // ...but not when it is the first handle of a new word. Callers that
  // want to keep the highest handle must pass select_width ().
  if (ACE_Handle_Set::MAXSIZE > word_bits)
    {
      ACE_Handle_Set handle_set;
      ACE_TEST_ASSERT (handle_set.set_bit_checked (3) == 0);
      ACE_TEST_ASSERT (handle_set.set_bit_checked (word_bits) == 0);
      ACE_Handle_Set short_width (handle_set);
      short_width.sync (short_width.max_set ());
      check_consistent (short_width);
      ACE_TEST_ASSERT (short_width.num_set () == 1 && !short_width.is_set (word_bits));

      handle_set.sync (handle_set.select_width ());
      check_consistent (handle_set);
      ACE_TEST_ASSERT (handle_set.num_set () == 2 && handle_set.is_set (word_bits));
    }

  // Every bit of a native bitmap word is counted, including the upper
  // half of a 64-bit word.
  int const word_handles[] = {word_bits / 2 - 1, word_bits / 2, word_bits / 2 + 8, word_bits - 1};
  for (int value : word_handles)
    {
      if (value < ACE_Handle_Set::MAXSIZE)
        {
          ACE_Handle_Set handle_set;
          ACE_TEST_ASSERT (handle_set.set_bit_checked (value) == 0);
          handle_set.sync (handle_set.select_width ());
          check_consistent (handle_set);
          ACE_TEST_ASSERT (handle_set.num_set () == 1 && handle_set.is_set (value));
          ACE_TEST_ASSERT (handle_set.select_width () == value + 1);
        }
    }
  // A native call can clear bits before the cached count is refreshed.
  ACE_Handle_Set stale;
  stale.set_bit (0);
  stale.set_bit (1);
  FD_CLR (0, stale.fdset ());
  stale.clr_bit (1);
  ACE_TEST_ASSERT (stale.num_set () == 0 && stale.max_set () == ACE_INVALID_HANDLE);

  ACE_Handle_Set full_word;
  for (int value {}; value < word_bits && value < ACE_Handle_Set::MAXSIZE; ++value)
    {
      ACE_TEST_ASSERT (full_word.set_bit_checked (value) == 0);
    }
  full_word.sync (0);
  check_consistent (full_word);
  ACE_TEST_ASSERT (full_word.num_set () == (std::min) (word_bits, static_cast<int> (ACE_Handle_Set::MAXSIZE)));

  // Whatever the width, the result is consistent and every handle below
  // the width survives.
  ACE_HANDLE spread[4] {};
  size_t spread_count {};
  add_unique (spread, spread_count, 4, 0);
  add_unique (spread, spread_count, 4, word_bits - 1);
  add_unique (spread, spread_count, 4, word_bits + 1);
  add_unique (spread, spread_count, 4, ACE_Handle_Set::MAXSIZE - 1);
  ACE_Handle_Set source;
  for (size_t i {}; i < spread_count; ++i)
    {
      ACE_TEST_ASSERT (source.set_bit_checked (spread[i]) == 0);
    }
  int const widths[] = {-1, 0, 1, word_bits, word_bits + 1, word_bits + 2,
                        ACE_Handle_Set::MAXSIZE, ACE_Handle_Set::MAXSIZE + 5};
  for (int width : widths)
    {
      ACE_Handle_Set handle_set (source);
      handle_set.sync (width);
      check_consistent (handle_set);
      for (size_t i {}; i < spread_count; ++i)
        {
          if (width == 0 || spread[i] < width)
            {
              ACE_TEST_ASSERT (handle_set.is_set (spread[i]));
            }
        }
      if (width < 0)
        {
          ACE_TEST_ASSERT (handle_set.num_set () == 0);
        }
    }
}
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */

static void
test_checked_operations ()
{
  ACE_Handle_Set handle_set;
  ACE_TEST_ASSERT (handle_set.select_width () == 0);
  handle_set.sync (0);
  ACE_TEST_ASSERT (handle_set.num_set () == 0);
  ACE_TEST_ASSERT (handle_set.select_width () == 0);
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  ACE_TEST_ASSERT (handle_set.set_bit_checked (0) == 0);
  handle_set.sync (0);
  ACE_TEST_ASSERT (handle_set.is_set (0));
  ACE_TEST_ASSERT (handle_set.num_set () == 1);
  ACE_TEST_ASSERT (handle_set.select_width () == 1);
  ACE_TEST_ASSERT (handle_set.set_bit_checked (ACE_FD_SETSIZE - 1) == 0);
  handle_set.sync (0);
  ACE_TEST_ASSERT (handle_set.num_set () == 2);
  ACE_TEST_ASSERT (handle_set.select_width () == ACE_FD_SETSIZE);
  handle_set.reset ();

  ACE_TEST_ASSERT (handle_set.set_bit_checked (ACE_FD_SETSIZE - 1) == 0);
  FD_SET (0, handle_set.fdset ());
  handle_set.sync (0);
  ACE_TEST_ASSERT (handle_set.num_set () == 2);
  ACE_Handle_Set_Iterator iter (handle_set);
  ACE_TEST_ASSERT (iter () == 0);
  ACE_TEST_ASSERT (iter () == ACE_FD_SETSIZE - 1);
  ACE_TEST_ASSERT (iter () == ACE_INVALID_HANDLE);
  handle_set.reset ();
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */

  ACE_TEST_ASSERT (handle_set.set_bit_checked (ACE_INVALID_HANDLE) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == EBADF);
  ACE_TEST_ASSERT (handle_set.is_set_checked (ACE_INVALID_HANDLE) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == EBADF);
  ACE_TEST_ASSERT (handle_set.clr_bit_checked (ACE_INVALID_HANDLE) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == EBADF);

#if defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  for (int i = 0; i < ACE_FD_SETSIZE; ++i)
    {
#if defined (ACE_WIN32)
      ACE_HANDLE const handle = reinterpret_cast<ACE_HANDLE> (
        static_cast<std::uintptr_t> (i + 1));
#else
      ACE_HANDLE const handle = static_cast<ACE_HANDLE> (i);
#endif /* ACE_WIN32 */
      ACE_TEST_ASSERT (handle_set.set_bit_checked (handle) == 0);
    }
#if defined (ACE_WIN32)
  ACE_TEST_ASSERT (handle_set.select_width () == 0);
#else
  ACE_TEST_ASSERT (handle_set.select_width () == ACE_FD_SETSIZE);
#endif /* ACE_WIN32 */
#if defined (ACE_WIN32)
  ACE_HANDLE const excess_handle = reinterpret_cast<ACE_HANDLE> (
    static_cast<std::uintptr_t> (ACE_FD_SETSIZE + 1));
#else
  ACE_HANDLE const excess_handle = static_cast<ACE_HANDLE> (ACE_FD_SETSIZE);
#endif /* ACE_WIN32 */
  // Reinserting a handle that is already in a full set succeeds and
  // leaves the set unchanged.
#if defined (ACE_WIN32)
  ACE_HANDLE const existing_handle = reinterpret_cast<ACE_HANDLE> (
    static_cast<std::uintptr_t> (1));
#else
  ACE_HANDLE const existing_handle = static_cast<ACE_HANDLE> (0);
#endif /* ACE_WIN32 */
  ACE_TEST_ASSERT (handle_set.set_bit_checked (existing_handle) == 0);
  ACE_TEST_ASSERT (handle_set.num_set () == ACE_FD_SETSIZE);
  ACE_TEST_ASSERT (handle_set.is_set (existing_handle));

  // A new handle does not fit.
  ACE_TEST_ASSERT (handle_set.set_bit_checked (
                     excess_handle) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == ENOSPC);
  ACE_TEST_ASSERT (handle_set.num_set () == ACE_FD_SETSIZE);
  ACE_TEST_ASSERT (!handle_set.is_set (excess_handle));
#else
  ACE_HANDLE const handle = ACE_FD_SETSIZE - 1;
  ACE_TEST_ASSERT (handle_set.set_bit_checked (handle) == 0);
  ACE_TEST_ASSERT (handle_set.select_width () == ACE_FD_SETSIZE);
  handle_set.sync (ACE_FD_SETSIZE + 1);
  ACE_TEST_ASSERT (handle_set.num_set () == 1);
  ACE_TEST_ASSERT (handle_set.is_set_checked (handle) == 1);
  ACE_TEST_ASSERT (handle_set.clr_bit_checked (handle) == 0);
  ACE_TEST_ASSERT (handle_set.is_set_checked (handle) == 0);

  ACE_HANDLE const out_of_range = ACE_FD_SETSIZE;
  ACE_TEST_ASSERT (handle_set.set_bit_checked (out_of_range) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == EINVAL);
  ACE_TEST_ASSERT (handle_set.is_set_checked (out_of_range) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == EINVAL);
  ACE_TEST_ASSERT (handle_set.clr_bit_checked (out_of_range) == -1);
  ACE_TEST_ASSERT (ACE_OS::last_error () == EINVAL);
#endif /* ACE_HANDLE_SET_USES_FD_ARRAY */
}

#if !defined (ACE_LACKS_SELECT)
static void
test_select_timeout ()
{
  ACE_SOCK_Dgram socket;
  ACE_INET_Addr const address (u_short {}, static_cast<ACE_UINT32> (INADDR_LOOPBACK));
  if (socket.open (address) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("No loopback UDP socket (%p), skipping the select timeout test\n"),
                  ACE_TEXT ("open")));
      return;
    }
  ACE_HANDLE const handle = socket.get_handle ();
  ACE_Handle_Set original;
  ACE_TEST_ASSERT (original.set_bit_checked (handle) == 0);

  // A writable socket lets the default (indefinite) wait complete immediately.
  ACE_Handle_Set writable (original);
  ACE_TEST_ASSERT (ACE_OS::select (writable.select_width (), nullptr, writable.fdset ()) == 1);

  ACE_Handle_Set read_set (*original.fdset ());
  fd_set *native = read_set;
  ACE_TEST_ASSERT (native != nullptr && native == read_set.fdset ());
  ACE_TEST_ASSERT (read_set.num_set () == 1 && read_set.is_set (handle));
  ACE_TEST_ASSERT (ACE::select (read_set.select_width (), read_set,
                                &ACE_Time_Value::zero) == 0);
  ACE_TEST_ASSERT (!read_set.is_set (handle) && read_set.num_set () == 0);
  ACE_TEST_ASSERT (read_set.select_width () == 0 && read_set.fdset () == nullptr);

  ACE_Handle_Set except_set (original);
  read_set = original;
  ACE_TEST_ASSERT (ACE::select (read_set.select_width (), &read_set, nullptr,
                                &except_set, &ACE_Time_Value::zero) == 0);
  ACE_TEST_ASSERT (read_set.num_set () == 0 && read_set.select_width () == 0);
  ACE_TEST_ASSERT (except_set.num_set () == 0 && except_set.select_width () == 0);

  // A populated set passed with a width of 0: POSIX select() leaves the
  // sets untouched, so ACE::select() must still clear them on the
  // timeout.  Cover both overloads.
  read_set = original;
  ACE_TEST_ASSERT (ACE::select (0, read_set, &ACE_Time_Value::zero) == 0);
  ACE_TEST_ASSERT (read_set.num_set () == 0 && !read_set.is_set (handle));
  ACE_TEST_ASSERT (read_set.select_width () == 0);

  read_set = original;
  except_set = original;
  ACE_TEST_ASSERT (ACE::select (0, &read_set, nullptr, &except_set,
                                &ACE_Time_Value::zero) == 0);
  ACE_TEST_ASSERT (read_set.num_set () == 0 && !read_set.is_set (handle));
  ACE_TEST_ASSERT (read_set.select_width () == 0);
  ACE_TEST_ASSERT (except_set.num_set () == 0 && !except_set.is_set (handle));
  ACE_TEST_ASSERT (except_set.select_width () == 0);
  ACE_TEST_ASSERT (socket.close () == 0);
}
#endif /* !ACE_LACKS_SELECT */

static void
test_handle_ready ()
{
  // An invalid handle fails at once with EBADF on every platform, also
  // without a timeout (which would otherwise block forever).
  ACE_Time_Value zero = ACE_Time_Value::zero;
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_read_ready (ACE_INVALID_HANDLE, &zero) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_write_ready (ACE_INVALID_HANDLE, nullptr) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_exception_ready (ACE_INVALID_HANDLE, nullptr) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
#if !defined (ACE_WIN32)
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_read_ready (-2, &zero) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
#endif
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_timed_accept (ACE_INVALID_HANDLE, &zero, false) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
#if !defined (ACE_WIN32)
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_timed_accept (-2, &zero, false) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_timed_complete (-2, &zero) == ACE_INVALID_HANDLE);
  ACE_TEST_ASSERT (errno == EBADF);
#endif
  // A finite timeout makes a regression fail promptly instead of hanging.
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_timed_complete (ACE_INVALID_HANDLE, &zero) == ACE_INVALID_HANDLE);
  ACE_TEST_ASSERT (errno == EBADF);

#if !defined (ACE_HAS_POLL) && !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  // select() based builds cannot represent a handle past the fd_set and
  // must reject it instead of writing outside the set.
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_read_ready (ACE_Handle_Set::MAXSIZE, &zero) == -1);
  ACE_TEST_ASSERT (errno == EINVAL);
#endif /* !ACE_HAS_POLL && !ACE_HANDLE_SET_USES_FD_ARRAY */

#if defined (ACE_HAS_POLL) || !defined (ACE_LACKS_SELECT)
  // A valid handle behaves as before: an idle UDP socket is writable and
  // times out for reading.
  ACE_SOCK_Dgram socket;
  ACE_INET_Addr const address (u_short {}, static_cast<ACE_UINT32> (INADDR_LOOPBACK));
  if (socket.open (address) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("No loopback UDP socket (%p), skipping the valid handle_ready checks\n"),
                  ACE_TEXT ("open")));
      return;
    }
  ACE_HANDLE const handle = socket.get_handle ();
  ACE_TEST_ASSERT (ACE::handle_write_ready (handle, &zero) == 1);
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_read_ready (handle, &zero) == -1);
  ACE_TEST_ASSERT (errno == ETIME);
  ACE_TEST_ASSERT (socket.close () == 0);
#if defined (ACE_HAS_POLL)
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_read_ready (handle, &zero) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_timed_complete (handle, &zero) == ACE_INVALID_HANDLE);
  ACE_TEST_ASSERT (errno == EBADF);
  errno = 0;
  ACE_TEST_ASSERT (ACE::handle_timed_accept (handle, &zero, false) == -1);
  ACE_TEST_ASSERT (errno == EBADF);
#endif
#endif /* ACE_HAS_POLL || !ACE_LACKS_SELECT */
}

static void
test_duplicates (size_t count)
{
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("Testing %B duplicates\n"), count));

  size_t duplicates = 0;
  size_t sets = 0;
  size_t clears = 0;

  ACE_Handle_Set handle_set;

  u_int seed = (u_int) ACE_OS::time (nullptr);

  for (size_t i {}; i < count; ++i)
    {
      size_t const handle = static_cast<size_t> (ACE_OS::rand_r (&seed) % ACE_Handle_Set::MAXSIZE);

      if (ACE_ODD (handle))
        {
          if (handle_set.is_set ((ACE_HANDLE) handle))
            {
              ++duplicates;
            }

          handle_set.set_bit ((ACE_HANDLE) handle);
          ++sets;
        }
      else
        {
          if (handle_set.is_set ((ACE_HANDLE) handle))
            {
              --duplicates;
            }

          handle_set.clr_bit ((ACE_HANDLE) handle);
          ++clears;
        }
    }

  ACE_TEST_ASSERT (count == sets + clears);
  ACE_TEST_ASSERT (handle_set.num_set () + duplicates == sets);

  ACE_Handle_Set copy_set (handle_set);
  ACE_TEST_ASSERT (copy_set.num_set () + duplicates == sets);

  ACE_Handle_Set const move_set (std::move (handle_set));
  ACE_TEST_ASSERT (move_set.num_set () + duplicates == sets);

  ACE_Handle_Set const move_assign = std::move (copy_set);
  ACE_TEST_ASSERT (move_assign.num_set () + duplicates == sets);
}

// This is the vector of handles to test.  These numbers are chosen to
// test for boundaries conditions.  Values at or above
// <ACE_Handle_Set::MAXSIZE> (the native fd_set capacity) are ignored by
// <test_boundaries>.
#if defined (ACE_WIN64)
  // The casts below are legit...
#  pragma warning(push)
#  pragma warning(disable : 4312)
#endif /* ACE_WIN64 */
static ACE_HANDLE handle_vector[] =
{
  (ACE_HANDLE) 0,
  (ACE_HANDLE) 1,
  (ACE_HANDLE) 31,
  (ACE_HANDLE) 32,
  (ACE_HANDLE) 63,
  (ACE_HANDLE) 64,
  (ACE_HANDLE) 65,
  (ACE_HANDLE) 127,
  (ACE_HANDLE) 128,
  (ACE_HANDLE) 129,
  (ACE_HANDLE) 254,
  (ACE_HANDLE) 255,
  (ACE_HANDLE) (ACE_Handle_Set::MAXSIZE - 1),
  (ACE_HANDLE) ACE_Handle_Set::MAXSIZE,
  ACE_INVALID_HANDLE
};
#if defined (ACE_WIN64)
#  pragma warning(pop)
#endif /* ACE_WIN64 */

static void
test_boundaries ()
{
  ACE_Handle_Set handle_set;
  ACE_Unbounded_Set<ACE_HANDLE> set;
  ACE_HANDLE handle;

  // First test an empty set.

  for (ACE_Handle_Set_Iterator i1 (handle_set);
       (handle = i1 ()) != ACE_INVALID_HANDLE;
       )
    {
      ACE_TEST_ASSERT (nullptr ==
                  ACE_TEXT ("this shouldn't get called since ")
                  ACE_TEXT ("the set is empty!\n"));
    }

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("ACE_Handle_Set::MAXSIZE %d\n"),
              ACE_Handle_Set::MAXSIZE));

  // Insert the vector of <ACE_HANDLE>s into the set.

#if defined (ACE_WIN64)
  // The casts below are legit...
#  pragma warning(push)
#  pragma warning(disable : 4312)
#endif /* ACE_WIN64 */
  for (int i = 0;
       handle_vector[i] != ACE_INVALID_HANDLE;
       ++i)
    {
      if (handle_vector[i] < (ACE_HANDLE) ACE_Handle_Set::MAXSIZE)
        {
          ACE_TEST_ASSERT (handle_set.set_bit_checked (handle_vector[i]) == 0);
          set.insert (handle_vector[i]);
        }
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
      else
        {
          ACE_TEST_ASSERT (handle_set.set_bit_checked (handle_vector[i]) == -1);
        }
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */
    }
#if defined (ACE_WIN64)
#  pragma warning(pop)
#endif /* ACE_WIN64 */

  int count = 0;

  for (ACE_Handle_Set_Iterator i2 (handle_set);
       (handle = i2 ()) != ACE_INVALID_HANDLE;
       )
    {
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("obtained handle %H\n"),
                  handle));
      int const done = set.remove (handle);
      ACE_TEST_ASSERT (done == 0);
      ++count;
    }

  ACE_TEST_ASSERT (count == handle_set.num_set ());
}

static void
test_performance (size_t max_handles,
                  size_t max_iterations)
{
  ACE_Handle_Set handle_set;
  size_t i;

  for (i = 0; i < max_handles; ++i)
    {
      handle_set.set_bit ((ACE_HANDLE) i);
    }

  ACE_Profile_Timer timer;
  size_t count = 0;

  timer.start ();

  for (i = 0; i < max_iterations; ++i)
    {
      ACE_Handle_Set_Iterator iter (handle_set);

      // Only iterate up to <handle_set.max_set ()>.
      while (iter () != ACE_INVALID_HANDLE)
        {
          ++count;
        }
    }

  timer.stop ();

  ACE_TEST_ASSERT (count == max_handles * max_iterations);

  ACE_Profile_Timer::ACE_Elapsed_Time et;

  timer.elapsed_time (et);

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("real time = %f secs, user time = %f secs, ")
                ACE_TEXT ("system time = %f secs\n"),
              et.real_time,
              et.user_time,
              et.system_time));

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("time per each of the %B calls = %f usecs\n"),
              count,
              et.real_time / double (count) * 1000000));
}

int
run_main (int argc, ACE_TCHAR *argv[])
{
  ACE_START_TEST (ACE_TEXT ("Handle_Set_Test"));

  test_construction_and_copy ();
#if !defined (ACE_HANDLE_SET_USES_FD_ARRAY)
  test_partial_sync ();
#endif /* !ACE_HANDLE_SET_USES_FD_ARRAY */
  test_checked_operations ();
#if !defined (ACE_LACKS_SELECT)
  test_select_timeout ();
#endif /* !ACE_LACKS_SELECT */
  test_handle_ready ();

  int const count = argc > 1
    ? ACE_OS::atoi (argv[1])
    : ACE_Handle_Set::MAXSIZE;
  size_t const max_handles =
    argc > 2
    ? ACE_OS::atoi (argv[2])
    : ACE_Handle_Set::MAXSIZE;
  size_t const max_iterations =
    argc > 3
    ? ACE_OS::atoi (argv[3])
    : ACE_MAX_ITERATIONS;

  test_duplicates (count);
  test_boundaries ();
  test_performance (max_handles,
                    max_iterations);
  ACE_END_TEST;
  return 0;
}

