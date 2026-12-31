/**
 * @file
 *
 * @brief Unit test for unbounded sequences of octet types using the TAO
 * specific no copy specialization
 *
 * @author Johnny Willemsen
 */
#include "testing_allocation_traits.hpp"
#include "testing_range_checking.hpp"

#include "tao/Unbounded_Octet_Sequence_T.h"

#include "value_sequence_tester.hpp"

#include "test_macros.h"

#include "tao/Basic_Types.h"
#include "tao/CDR.h"

#include <cstring>
#include <type_traits>
#include <utility>

using namespace TAO_VERSIONED_NAMESPACE_NAME::TAO;

using tested_sequence = unbounded_value_sequence<CORBA::Octet>;
static_assert (std::is_move_constructible_v<tested_sequence>);
static_assert (!std::is_nothrow_move_constructible_v<tested_sequence>);
static_assert (std::is_move_assignable_v<tested_sequence>);
static_assert (!std::is_nothrow_move_assignable_v<tested_sequence>);
using tested_element_traits = tested_sequence::element_traits;
using tested_allocation_traits = tested_sequence::allocation_traits;
using range = details::range_checking<CORBA::Octet,true>;

struct Tester
{
  using value_type = tested_sequence::value_type;

  int test_copy_constructor_from_ulong()
  {
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence x(16);
      FAIL_RETURN_IF_NOT(a.expect(1), a);
      x.length(8);

      CHECK_EQUAL(CORBA::ULong(16), x.maximum());
      CHECK_EQUAL(CORBA::ULong(8), x.length());
      CHECK_EQUAL(true, x.release());

      tested_sequence const y(x);
      FAIL_RETURN_IF_NOT(a.expect(1), a);
      CHECK_EQUAL(CORBA::ULong(16), y.maximum());
      CHECK_EQUAL(CORBA::ULong(8), y.length());
      CHECK_EQUAL(true, y.release());
    }
    FAIL_RETURN_IF_NOT(f.expect(2), f);
    return 0;
  }

  int test_assignment_from_ulong()
  {
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence x(16);
      x.length(8);
      FAIL_RETURN_IF_NOT(a.expect(1), a);
      CHECK_EQUAL(CORBA::ULong(16), x.maximum());
      CHECK_EQUAL(CORBA::ULong(8), x.length());
      CHECK_EQUAL(true, x.release());

      tested_sequence y;
      FAIL_RETURN_IF_NOT(a.expect(0),  a);

      y = x;
      FAIL_RETURN_IF_NOT(a.expect(1), a);
      // Since above no allocation for y was done then
      // no deallocation needed during assignment.
      FAIL_RETURN_IF_NOT(f.expect(0), f);
      CHECK_EQUAL(CORBA::ULong(16), y.maximum());
      CHECK_EQUAL(CORBA::ULong(8), y.length());
      CHECK_EQUAL(true, y.release());
    }
    FAIL_RETURN_IF_NOT(f.expect(2), f);
    return 0;
  }

  int test_move_constructor()
  {
    tested_sequence source (8);
    source.length (4);
    source[0] = 1;
    source[1] = 4;
    source[2] = 9;
    source[3] = 16;
    value_type * const buffer = source.get_buffer ();

    tested_sequence destination (std::move (source));

    CHECK_EQUAL (buffer, destination.get_buffer ());
    CHECK_EQUAL (CORBA::ULong (8), destination.maximum ());
    CHECK_EQUAL (CORBA::ULong (4), destination.length ());
    CHECK_EQUAL (CORBA::Octet (1), destination[0]);
    CHECK_EQUAL (CORBA::Octet (16), destination[3]);
    CHECK_EQUAL (CORBA::ULong (0), source.maximum ());
    CHECK_EQUAL (CORBA::ULong (0), source.length ());
    CHECK_EQUAL (false, source.release ());
    return 0;
  }

  int test_move_assignment()
  {
    tested_sequence source (8);
    source.length (4);
    source[0] = 1;
    source[1] = 4;
    source[2] = 9;
    source[3] = 16;
    value_type * const buffer = source.get_buffer ();
    tested_sequence destination (2);

    destination = std::move (source);

    CHECK_EQUAL (buffer, destination.get_buffer ());
    CHECK_EQUAL (CORBA::ULong (8), destination.maximum ());
    CHECK_EQUAL (CORBA::ULong (4), destination.length ());
    CHECK_EQUAL (CORBA::Octet (1), destination[0]);
    CHECK_EQUAL (CORBA::Octet (16), destination[3]);
    CHECK_EQUAL (CORBA::ULong (0), source.maximum ());
    CHECK_EQUAL (CORBA::ULong (0), source.length ());
    CHECK_EQUAL (false, source.release ());
    return 0;
  }

  int test_move_borrowed_buffer ()
  {
    value_type const initial[] {1, 4, 9, 16};
    value_type buffer[8] {1, 4, 9, 16};
    tested_sequence source;
    source.replace (8, 4, buffer, false);

    tested_sequence destination (std::move (source));

    CHECK (destination.get_buffer () != buffer);
    CHECK_EQUAL (true, destination.release ());
    CHECK_EQUAL (CORBA::ULong (8), destination.maximum ());
    CHECK_EQUAL (CORBA::ULong (4), destination.length ());
    CHECK_EQUAL (initial[0], destination[0]);
    CHECK_EQUAL (initial[3], destination[3]);
    CHECK_EQUAL (buffer, source.get_buffer ());
    CHECK_EQUAL (false, source.release ());

    buffer[0] = 25;
    CHECK_EQUAL (initial[0], destination[0]);

    value_type assignment_buffer[8] {1, 4, 9, 16};
    tested_sequence assignment_source;
    assignment_source.replace (8, 4, assignment_buffer, false);
    tested_sequence assignment_destination (2);

    assignment_destination = std::move (assignment_source);

    CHECK (assignment_destination.get_buffer () != assignment_buffer);
    CHECK_EQUAL (true, assignment_destination.release ());
    CHECK_EQUAL (CORBA::ULong (8), assignment_destination.maximum ());
    CHECK_EQUAL (CORBA::ULong (4), assignment_destination.length ());
    CHECK_EQUAL (assignment_buffer, assignment_source.get_buffer ());
    assignment_buffer[0] = 25;
    CHECK_EQUAL (initial[0], assignment_destination[0]);
    return 0;
  }

  int test_ulong_constructor()
  {
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence const x(16);

      CHECK_EQUAL(CORBA::ULong(16), x.maximum());
      CHECK_EQUAL(CORBA::ULong(0), x.length());
      CHECK_EQUAL(true, x.release());
    }
    FAIL_RETURN_IF_NOT(a.expect(1), a);
    FAIL_RETURN_IF_NOT(f.expect(1), f);
    return 0;
  }

  int test_exception_in_ulong_constructor()
  {
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_allocation_traits::allocbuf_calls.failure_countdown(1);
      CHECK_THROW(tested_sequence x(16), testing_exception);
      FAIL_RETURN_IF_NOT(a.expect(1), a);
    }
    FAIL_RETURN_IF_NOT(f.expect(0), f);
    return 0;
  }

  int test_set_length_less_than_maximum()
  {
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence x(16);

      x.length(8);
      CHECK_EQUAL(CORBA::ULong(16), x.maximum());
      CHECK_EQUAL(CORBA::ULong(8), x.length());
      CHECK_EQUAL(true, x.release());
    }
    FAIL_RETURN_IF_NOT(a.expect(1), a);
    FAIL_RETURN_IF_NOT(f.expect(1), f);
    return 0;
  }

  int test_set_length_more_than_maximum()
  {
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence x(16);
      FAIL_RETURN_IF_NOT(a.expect(1), a);

      x.length(32);
      FAIL_RETURN_IF_NOT(a.expect(1), a);
      FAIL_RETURN_IF_NOT(f.expect(1), f);

      CHECK_EQUAL(CORBA::ULong(32), x.maximum());
      CHECK_EQUAL(CORBA::ULong(32), x.length());
      CHECK_EQUAL(true, x.release());
    }
    FAIL_RETURN_IF_NOT(f.expect(1), f);
    return 0;
  }

  int test_exception_in_set_length()
  {
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence x;

      expected_calls a(tested_allocation_traits::allocbuf_calls);
      tested_allocation_traits::allocbuf_calls.failure_countdown(1);
      CHECK_THROW(x.length(8), testing_exception);
      FAIL_RETURN_IF_NOT(a.expect(1), a);
    }
    // length() above tried to allocate a buffer but it didn't reach
    // new[] and sequence was not changed, thus no need to deallocate.
    FAIL_RETURN_IF_NOT(f.expect(0), f);
    return 0;
  }

  value_type * alloc_and_init_buffer()
  {
    value_type * buf = tested_sequence::allocbuf(8);
    buf[0] = 1; buf[1] = 4; buf[2] = 9; buf[3] = 16;

    return buf;
  }

  ACE_Message_Block_Unique_Ptr alloc_and_init_mb()
  {
    char const buf[] = "testing ";
    size_t const n = sizeof (buf);
    ACE_Message_Block_Unique_Ptr mb {new ACE_Message_Block (n)};
    mb->copy (buf, n);

    return mb;
  }

  int test_buffer_constructor_default()
  {
    value_type * buffer = alloc_and_init_buffer();

    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence a(8, 4, buffer);
      CHECK_EQUAL(CORBA::ULong(8), a.maximum());
      CHECK_EQUAL(CORBA::ULong(4), a.length());
      CHECK_EQUAL(buffer, a.get_buffer());
      CHECK_EQUAL(CORBA::Octet( 1), a[0]);
      CHECK_EQUAL(CORBA::Octet( 4), a[1]);
      CHECK_EQUAL(CORBA::Octet( 9), a[2]);
      CHECK_EQUAL(CORBA::Octet(16), a[3]);
      CHECK_EQUAL(false, a.release());
    }
    FAIL_RETURN_IF_NOT(a.expect(0), a);
    FAIL_RETURN_IF_NOT(f.expect(0), f);
    tested_sequence::freebuf(buffer);
    return 0;
  }

  int test_buffer_constructor_false()
  {
    value_type * buffer = alloc_and_init_buffer();
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence a(8, 4, buffer, false);
      CHECK_EQUAL(CORBA::ULong(8), a.maximum());
      CHECK_EQUAL(CORBA::ULong(4), a.length());
      CHECK_EQUAL(buffer, a.get_buffer());
      CHECK_EQUAL(CORBA::Octet( 1), a[0]);
      CHECK_EQUAL(CORBA::Octet( 4), a[1]);
      CHECK_EQUAL(CORBA::Octet( 9), a[2]);
      CHECK_EQUAL(CORBA::Octet(16), a[3]);
      CHECK_EQUAL(false, a.release());
    }
    FAIL_RETURN_IF_NOT(a.expect(0), a);
    FAIL_RETURN_IF_NOT(f.expect(0), f);
    tested_sequence::freebuf(buffer);
    return 0;
  }

  int test_buffer_constructor_true()
  {
    value_type * buffer = alloc_and_init_buffer();
    expected_calls a(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence a(8, 4, buffer, true);
      CHECK_EQUAL(CORBA::ULong(8), a.maximum());
      CHECK_EQUAL(CORBA::ULong(4), a.length());
      CHECK_EQUAL(buffer, a.get_buffer());
      CHECK_EQUAL(CORBA::Octet( 1), a[0]);
      CHECK_EQUAL(CORBA::Octet( 4), a[1]);
      CHECK_EQUAL(CORBA::Octet( 9), a[2]);
      CHECK_EQUAL(CORBA::Octet(16), a[3]);
      CHECK_EQUAL(true, a.release());
    }
    FAIL_RETURN_IF_NOT(a.expect(0), a);
    FAIL_RETURN_IF_NOT(f.expect(1), f);
    return 0;
  }

  int test_replace_default()
  {
    value_type * buffer = alloc_and_init_buffer();

    expected_calls c(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence a;
      a.replace(8, 4, buffer);
      FAIL_RETURN_IF_NOT(c.expect(0), c);
      // Default constructed sequence doesn't allocate a buffer.
      FAIL_RETURN_IF_NOT(f.expect(0), f);

      CHECK_EQUAL(CORBA::ULong(8), a.maximum());
      CHECK_EQUAL(CORBA::ULong(4), a.length());
      CHECK_EQUAL(buffer, a.get_buffer());
      CHECK_EQUAL(CORBA::Octet( 1), a[0]);
      CHECK_EQUAL(CORBA::Octet( 4), a[1]);
      CHECK_EQUAL(CORBA::Octet( 9), a[2]);
      CHECK_EQUAL(CORBA::Octet(16), a[3]);
      CHECK_EQUAL(false, a.release());
    }
    FAIL_RETURN_IF_NOT(c.expect(0), c);
    FAIL_RETURN_IF_NOT(f.expect(0), f);
    tested_sequence::freebuf(buffer);
    return 0;
  }

  int test_replace_false()
  {
    value_type * buffer = alloc_and_init_buffer();
    expected_calls c(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);

    {
      tested_sequence a;
      a.replace(8, 4, buffer, false);
      FAIL_RETURN_IF_NOT(c.expect(0), c);
      // Default constructed sequence doesn't allocate a buffer.
      FAIL_RETURN_IF_NOT(f.expect(0), f);

      CHECK_EQUAL(CORBA::ULong(8), a.maximum());
      CHECK_EQUAL(CORBA::ULong(4), a.length());
      CHECK_EQUAL(buffer, a.get_buffer());
      CHECK_EQUAL(CORBA::Octet( 1), a[0]);
      CHECK_EQUAL(CORBA::Octet( 4), a[1]);
      CHECK_EQUAL(CORBA::Octet( 9), a[2]);
      CHECK_EQUAL(CORBA::Octet(16), a[3]);
      CHECK_EQUAL(false, a.release());
    }
    FAIL_RETURN_IF_NOT(c.expect(0), c);
    FAIL_RETURN_IF_NOT(f.expect(0), f);
    tested_sequence::freebuf(buffer);
    return 0;
  }

  int test_replace_true()
  {
    value_type * buffer = alloc_and_init_buffer();
    expected_calls c(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);

    {
      tested_sequence a;
      a.replace(8, 4, buffer, true);
      FAIL_RETURN_IF_NOT(c.expect(0), c);
      // Default constructed sequence doesn't allocate a buffer.
      FAIL_RETURN_IF_NOT(f.expect(0), f);

      CHECK_EQUAL(CORBA::ULong(8), a.maximum());
      CHECK_EQUAL(CORBA::ULong(4), a.length());
      CHECK_EQUAL(buffer, a.get_buffer());
      CHECK_EQUAL(CORBA::Octet( 1), a[0]);
      CHECK_EQUAL(CORBA::Octet( 4), a[1]);
      CHECK_EQUAL(CORBA::Octet( 9), a[2]);
      CHECK_EQUAL(CORBA::Octet(16), a[3]);
      CHECK_EQUAL(true, a.release());
    }
    FAIL_RETURN_IF_NOT(c.expect(0), c);
    FAIL_RETURN_IF_NOT(f.expect(1), f);
    return 0;
  }

  int test_get_buffer_default()
  {
    value_type * buffer = alloc_and_init_buffer();
    tested_sequence a(8, 4, buffer, true);
    CHECK_EQUAL(a.get_buffer(), buffer);
    return 0;
  }

  int test_get_buffer_false()
  {
    value_type * buffer = alloc_and_init_buffer();
    tested_sequence a(8, 4, buffer, true);
    CHECK_EQUAL(a.get_buffer(), buffer);
    return 0;
  }

  int test_get_buffer_true_with_release_false()
  {
    value_type * buffer = alloc_and_init_buffer();
    tested_sequence a(8, 4, buffer, false);
    CHECK(nullptr == a.get_buffer(true));
    tested_sequence::freebuf(buffer);
    return 0;
  }

  int test_get_buffer_true_with_release_true()
  {
    value_type * buffer = alloc_and_init_buffer();
    expected_calls c(tested_allocation_traits::allocbuf_calls);
    expected_calls f(tested_allocation_traits::freebuf_calls);
    {
      tested_sequence a(8, 4, buffer, true);
      CHECK_EQUAL(buffer, a.get_buffer(true));

      tested_sequence const & b = a;
      CHECK_EQUAL(0UL, b.maximum());
      CHECK_EQUAL(0UL, b.length());
      CHECK(nullptr != b.get_buffer());
      CHECK_EQUAL(true, b.release());

      FAIL_RETURN_IF_NOT(c.expect(1), c);

      CHECK(buffer != b.get_buffer());
    }
    FAIL_RETURN_IF_NOT(c.expect(0), c);
    FAIL_RETURN_IF_NOT(f.expect(1), f);
    tested_sequence::freebuf(buffer);
    return 0;
  }

  int test_empty_equality ()
  {
    tested_sequence empty;
    tested_sequence other_empty;
    tested_sequence reserved (4);
    CHECK (empty == other_empty);
    CHECK (empty == reserved);
    CHECK (reserved == empty);
    return 0;
  }

  int test_copy_message_block_prefix ()
  {
#if (TAO_NO_COPY_OCTET_SEQUENCES == 1)
    ACE_Message_Block_Unique_Ptr const mb {new ACE_Message_Block (4)};
    CHECK_EQUAL (0, mb->copy ("abcd", 4));
    mb->cont (new ACE_Message_Block (4));
    CHECK_EQUAL (0, mb->cont ()->copy ("WXYZ", 4));

    tested_sequence prefix (2, mb.get ());
    tested_sequence copy (prefix);
    CHECK_EQUAL (CORBA::ULong (2), copy.length ());
    CHECK_EQUAL (CORBA::ULong (2), copy.maximum ());
    CHECK_EQUAL (CORBA::Octet ('a'), copy[0]);
    CHECK_EQUAL (CORBA::Octet ('b'), copy[1]);
    CHECK (copy == prefix);
    copy[0] = 'A';
    CHECK_EQUAL (CORBA::Octet ('a'), prefix[0]);
    CHECK_EQUAL ('W', *mb->cont ()->rd_ptr ());
#endif
    return 0;
  }

  int test_borrowed_chain ()
  {
#if (TAO_NO_COPY_OCTET_SEQUENCES == 1)
    tested_sequence full;
    tested_sequence prefix;
    {
      ACE_Message_Block storage (5);
      CHECK_EQUAL (0, storage.copy ("_ABCD", 5));
      ACE_Message_Block borrowed (storage.data_block (), ACE_Message_Block::DONT_DELETE);
      borrowed.wr_ptr (5);
      borrowed.rd_ptr (1);
      ACE_Message_Block tail (4);
      CHECK_EQUAL (0, tail.copy ("EFGH", 4));
      borrowed.cont (&tail);
      full.replace (8, &borrowed);
      prefix.replace (6, &borrowed);
    }

    CHECK_EQUAL (CORBA::ULong (8), full.length ());
    CHECK_EQUAL (CORBA::ULong (6), prefix.length ());
    CHECK (full.mb () != nullptr);
    CHECK (prefix.mb () != nullptr);
    CHECK (full.mb ()->cont () == nullptr);
    CHECK (prefix.mb ()->cont () == nullptr);
    CHECK_EQUAL (size_t (8), full.mb ()->length ());
    CHECK_EQUAL (size_t (6), prefix.mb ()->length ());
    CHECK (std::memcmp (full.mb ()->rd_ptr (), "ABCDEFGH", 8) == 0);
    CHECK (std::memcmp (prefix.mb ()->rd_ptr (), "ABCDEF", 6) == 0);
    tested_sequence copy (full);
    CHECK (std::memcmp (copy.get_buffer (), "ABCDEFGH", 8) == 0);
    CHECK (std::memcmp (prefix.get_buffer (), "ABCDEF", 6) == 0);
#endif
    return 0;
  }

  int test_copy_message_block_chain ()
  {
#if (TAO_NO_COPY_OCTET_SEQUENCES == 1)
    ACE_Message_Block_Unique_Ptr const mb {new ACE_Message_Block (4)};
    CHECK_EQUAL (0, mb->copy ("abcd", 4));
    mb->cont (new ACE_Message_Block (size_t {}));
    mb->cont ()->cont (new ACE_Message_Block (4));
    CHECK_EQUAL (0, mb->cont ()->cont ()->copy ("WXYZ", 4));

    char const expected[] = "abcdWXYZ";
    CORBA::ULong const length = static_cast<CORBA::ULong> (mb->total_length ());
    tested_sequence source;
    source.replace (length, mb.get ());
    tested_sequence copy (source);
    CHECK_EQUAL (length, copy.length ());
    CHECK_EQUAL (length, copy.maximum ());
    CHECK (copy.release ());
    CHECK (copy.mb () == nullptr);
    for (CORBA::ULong i {}; i < length; ++i)
      {
        CHECK_EQUAL (expected[i], copy[i]);
      }

    tested_sequence prefix (6, mb.get ());
    tested_sequence prefix_copy (prefix);
    CHECK_EQUAL (CORBA::ULong (6), prefix_copy.length ());
    for (CORBA::ULong i {}; i < prefix_copy.length (); ++i)
      {
        CHECK_EQUAL (expected[i], prefix_copy[i]);
      }

    tested_sequence assigned;
    assigned = source;
    for (CORBA::ULong i {}; i < length; ++i)
      {
        CHECK_EQUAL (expected[i], assigned[i]);
      }
    copy[0] = 'A';
    CHECK_EQUAL ('a', *mb->rd_ptr ());
#endif
    return 0;
  }

  int test_copy_cdr_chain ()
  {
#if (TAO_NO_COPY_OCTET_SEQUENCES == 1)
    constexpr CORBA::ULong length = 2000;
    TAO_OutputCDR stream (72);
    for (CORBA::ULong i {}; i < length; ++i)
      {
        CHECK (stream.write_octet (static_cast<CORBA::Octet> (i % 251)));
      }
    CHECK (stream.begin ()->cont () != nullptr);
    CHECK_EQUAL (length, stream.total_length ());

    tested_sequence source;
    source.replace (length, stream.begin ());
    tested_sequence copy (source);
    CHECK_EQUAL (length, copy.length ());
    for (CORBA::ULong i {}; i < length; ++i)
      {
        CHECK_EQUAL (static_cast<CORBA::Octet> (i % 251), copy[i]);
      }
#endif
    return 0;
  }

  int test_no_copy_octet()
  {
#if (TAO_NO_COPY_OCTET_SEQUENCES == 1)
    ACE_Message_Block_Unique_Ptr const mb {alloc_and_init_mb ()};
    tested_sequence a (8, mb.get ());
    CHECK_EQUAL(CORBA::Octet( 't'), a[0]);
    CHECK_EQUAL(CORBA::Octet( 'g'), a[6]);
    tested_sequence copy (a);
    CHECK_EQUAL (a.length (), copy.length ());
    CHECK_EQUAL (a.maximum (), copy.maximum ());
    CHECK (copy == a);
    copy[0] = 'T';
    CHECK_EQUAL (CORBA::Octet ('t'), a[0]);

    ACE_Message_Block borrowed (mb->data_block (), ACE_Message_Block::DONT_DELETE);
    borrowed.wr_ptr (mb->length ());
    borrowed.rd_ptr (1);
    tested_sequence detached (3, &borrowed);
    CHECK_EQUAL (CORBA::Octet ('e'), detached[0]);
    detached[0] = 'E';
    CHECK_EQUAL ('e', *borrowed.rd_ptr ());
    tested_sequence detached_copy (detached);
    CHECK (detached_copy == detached);

    ACE_Message_Block * const retained_mb = a.mb ();
    tested_sequence moved (std::move (a));
    CHECK_EQUAL (retained_mb, moved.mb ());
    CHECK_EQUAL (CORBA::Octet ('t'), moved[0]);
    CHECK_EQUAL (CORBA::ULong (0), a.length ());

    char const upperbuf[] = "THIS IS A TEST";
    size_t const n = sizeof (upperbuf);
    ACE_Message_Block_Unique_Ptr const upper_mb {new ACE_Message_Block (n)};
    // Copy the string into the Message_Block and update the write pointer.
    upper_mb->copy (upperbuf, n);
    moved.replace (n, upper_mb.get ());
    CHECK_EQUAL(CORBA::Octet( 'T'), moved[0]);
    CHECK_EQUAL(CORBA::Octet( 'S'), moved[6]);
#endif
    return 0;
  }

  int test_all()
  {
    int status {};
    status += this->test_empty_equality ();
    status += this->test_copy_message_block_prefix ();
    status += this->test_borrowed_chain ();
    status += this->test_copy_message_block_chain ();
    status += this->test_copy_cdr_chain ();
    status += this->test_no_copy_octet();
    status += this->test_ulong_constructor();
    status += this->test_copy_constructor_from_ulong();
    status += this->test_assignment_from_ulong();
    status += this->test_move_constructor();
    status += this->test_move_assignment();
    status += this->test_move_borrowed_buffer ();
    status += this->test_exception_in_ulong_constructor();
    status += this->test_set_length_less_than_maximum();
    status += this->test_set_length_more_than_maximum();
    status += this->test_exception_in_set_length();
    status += this->test_buffer_constructor_default();
    status += this->test_buffer_constructor_false();
    status += this->test_buffer_constructor_true();
    status += this->test_replace_default();
    status += this->test_replace_false();
    status += this->test_replace_true();
    status += this->test_get_buffer_false();
    status += this->test_get_buffer_true_with_release_false();
    status += this->test_get_buffer_true_with_release_true();
   return status;
  }

  Tester () = default;
};

int ACE_TMAIN(int,ACE_TCHAR*[])
{
  int status {};
  try
    {
      {
        Tester tester;
        status += tester.test_all();
      }

      {
        using common = value_sequence_tester<tested_sequence,tested_allocation_traits>;
        common tester;
        status += tester.test_all ();
      }
    }
  catch (const ::CORBA::Exception &ex)
    {
      ex._tao_print_exception("ERROR : unexpected CORBA exception caugth :");
      ++status;
    }

  return status;
}
