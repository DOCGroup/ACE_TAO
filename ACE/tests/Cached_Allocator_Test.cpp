/**
 *  @file Cached_Allocator_Test.cpp
 *  @brief Simple test of ACE_Dynamic_Cached_Allocator and ACE_Cached_Allocator.
 *  @author Jaroslaw Nozderko <jareknz@polbox.com>
 */

#include "test_config.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/Malloc_T.h"
#include "ace/Free_List.h"
#include "ace/High_Res_Timer.h"

#include "ace/Synch_Traits.h"
#include "ace/Null_Mutex.h"

#include <cstring>

namespace
{
  unsigned destroyed_nodes {};

  class Free_List_Node
  {
  public:
    ~Free_List_Node () { ++destroyed_nodes; }
    void set_next (Free_List_Node *next) { this->next_ = next; }
    Free_List_Node *get_next () const { return this->next_; }

  private:
    Free_List_Node *next_ {};
  };

  void test_free_list_ownership ()
  {
    using Free_List = ACE_Locked_Free_List<Free_List_Node, ACE_Null_Mutex>;

    destroyed_nodes = 0;
    {
      Free_List owning (ACE_FREE_LIST_WITH_POOL, 0, 0, 1, 0);
      Free_List_Node * const retained = new Free_List_Node;
      owning.add (retained);
      owning.add (new Free_List_Node);
      ACE_TEST_ASSERT (owning.size () == 1);
      ACE_TEST_ASSERT (destroyed_nodes == 1);
      ACE_TEST_ASSERT (owning.remove () == retained);
      owning.add (retained);
    }
    ACE_TEST_ASSERT (destroyed_nodes == 2);

    destroyed_nodes = 0;
    {
      Free_List_Node first;
      Free_List_Node second;
      {
        Free_List pure (ACE_PURE_FREE_LIST, 0, 0, 1, 0);
        pure.add (&first);
        pure.add (&second);
        ACE_TEST_ASSERT (pure.size () == 2);
        ACE_TEST_ASSERT (destroyed_nodes == 0);
        ACE_TEST_ASSERT (pure.remove () == &second);
        ACE_TEST_ASSERT (pure.remove () == &first);
        ACE_TEST_ASSERT (pure.remove () == nullptr);
        pure.add (&first);
      }
      ACE_TEST_ASSERT (destroyed_nodes == 0);
    }
    ACE_TEST_ASSERT (destroyed_nodes == 2);
  }
}

using DYNAMIC_ALLOCATOR = ACE_Dynamic_Cached_Allocator<ACE_MT_SYNCH::NULL_MUTEX>;

static int
speed_test (ACE_UINT32 loops)
{
  double tt    = 0.0,
    ut    = 0.0,
    utus  = 0.0,
    speed = 0.0;

  ACE_Time_Value tc;
  void *ptr {};
  ACE_UINT32 i = loops;
  size_t n_chunks = 10;
  size_t chunk_size = 8;

  ACE_DEBUG ((LM_INFO,
              ACE_TEXT (" (%t) ACE_Dynamic_Cached_Allocator ")
              ACE_TEXT ("speed test...\n")));

  DYNAMIC_ALLOCATOR allocator (n_chunks, chunk_size);

  ACE_High_Res_Timer timer;
  timer.reset ();

  timer.start ();

  while (i--)
    {
      ptr = allocator.malloc (chunk_size);
      allocator.free (ptr);
    }

  timer.stop ();

  timer.elapsed_time (tc);

  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Iterations : %d\n"), loops));
  tt    = tc.sec () + tc.usec ()*1.0e-6;
  ut    = tt/loops;
  utus  = ut*1.0e6;
  speed = loops/tt;

  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Total time : %.6g [s]\n"), tt));
  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Unit time  : %.6g [us]\n"), utus));
  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Speed      : %.6g [1/s]\n"), speed));

  return 0;
}

using MEMBLOCK = char[8];
using STATIC_ALLOCATOR = ACE_Cached_Allocator<MEMBLOCK, ACE_MT_SYNCH::NULL_MUTEX>;

static int
stdspeed_test (ACE_UINT32 loops)
{
  double tt    = 0.0,
    ut    = 0.0,
    utus  = 0.0,
    speed = 0.0;

  ACE_Time_Value tc;
  void *ptr {};
  ACE_UINT32 i = loops;
  size_t n_chunks   = 10,
    chunk_size = 8;

  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) ACE_Cached_Allocator ")
                       ACE_TEXT ("speed test...\n")));

  STATIC_ALLOCATOR allocator (n_chunks);

  ACE_High_Res_Timer timer;
  timer.reset ();

  timer.start ();
  while (i--)
    {
      ptr = allocator.malloc (chunk_size);
      allocator.free (ptr);
    }
  timer.stop ();

  timer.elapsed_time (tc);

  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Iterations : %d\n"), loops));
  tt    = tc.sec () + tc.usec ()*1.0e-6;
  ut    = tt/loops;
  utus  = ut*1.0e6;
  speed = loops/tt;

  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Total time : %.6g [s]\n"), tt));
  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Unit time  : %.6g [us]\n"), utus));
  ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Speed      : %.6g [1/s]\n"), speed));

  return 0;
}

int
run_main (int argc, ACE_TCHAR *argv[])
{
  ACE_START_TEST (ACE_TEXT ("Cached_Allocator_Test"));

  test_free_list_ownership ();

  size_t chunk_size {};
  size_t n_chunks {};
  size_t requested_size {};
  size_t depth {};
  char *ptr1 {};
  char *ptr2 {};
  char *ptr3 {};
  char *ptr4 {};
  ACE_UINT32 loops {};

  constexpr char str1[] = "12345678";
  constexpr char str3[] = "ABCDEFGH";

  static_assert (sizeof str1 == sizeof str3);

  if (argc < 2)
    {
      loops = 10000000;
    }
  else
    {
      loops = ACE_OS::atoi (argv[1]);
    }

  n_chunks = 2;

  for (chunk_size = 1; chunk_size <= sizeof str1; ++chunk_size)
    {
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT (" (%t) Creating allocator: ")
                  ACE_TEXT ("%B chunks, %B bytes each\n"),
                  n_chunks,
                  chunk_size));

      DYNAMIC_ALLOCATOR allocator (n_chunks, chunk_size);

      if ((depth = allocator.pool_depth ()) != n_chunks)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("Expected pool depth %B but reported %B\n"),
                      n_chunks, depth));
        }
      requested_size = chunk_size;
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT (" (%t) Allocating chunk 1: %B bytes, should succeed...\n"),
                  requested_size));

      ptr1 = static_cast<char *> (allocator.malloc (requested_size));
      if (!ptr1)
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT (" (%t) Failed, exiting.\n")), -1);
        }

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) OK, succeeded.\n")));
      if ((depth = allocator.pool_depth ()) != (n_chunks - 1))
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("Expected pool depth %B but reported %B\n"),
                      n_chunks - 1, depth));
        }

      requested_size = chunk_size + 1;
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT (" (%t) Allocating chunk 2: %B bytes, too big, should fail...\n"),
                  requested_size));

      ptr2 = static_cast<char *> (allocator.malloc (requested_size));
      if (!ptr2)
        {
          ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) OK, failed.\n")));
        }
      else
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT (" (%t) Something is wrong...\n")), -1);
        }

      requested_size = chunk_size - 1;
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT (" (%t) Allocating chunk 3: %B bytes, ")
                  ACE_TEXT ("should succeed...\n"),
                  requested_size));
      ptr3 = static_cast<char *> (allocator.malloc (requested_size));
      if (!ptr3)
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT (" (%t) Failed, exiting.\n")), -1);
        }

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) OK, succeeded.\n")));

      // One chunk too far...
      if ((depth = allocator.pool_depth ()) != 0)
        {
          ACE_ERROR ((LM_ERROR,
                      ACE_TEXT ("Expected pool depth 0 but reported %B\n"),
                      depth));
        }
      requested_size = chunk_size;
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT (" (%t) Allocating chunk 4: %B bytes, no free chunks,")
                  ACE_TEXT (" should fail...\n"),
                  requested_size));

      ptr4 = static_cast<char *> (allocator.malloc (requested_size));
      if (!ptr4)
        {
          ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) OK, failed.\n")));
        }
      else
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT (" (%t) Something is wrong\n")), -1);
        }

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Writing to chunk 1:   %C\n"), str1));
      std::memcpy (ptr1, str1, chunk_size);
      ptr1[chunk_size - 1] = '\0';
      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Reading from chunk 1: %C\n"), ptr1));

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Writing to chunk 3:   %C\n"), str3));
      std::memcpy (ptr3, str3, chunk_size);
      ptr3[chunk_size - 1] = '\0';
      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Reading from chunk 3: %C\n"), ptr3));

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Deallocating chunk 1\n")));
      allocator.free (ptr1);

      requested_size = chunk_size;
      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Allocating chunk: %B bytes, ")
                  ACE_TEXT ("should succeed...\n"),
                  requested_size));
      ptr1 = static_cast<char *> (allocator.malloc (requested_size));
      if (!ptr1)
      {
        ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT (" (%t) Failed, exiting.\n")), -1);
      }

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) OK, succeeded.\n")));

      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Deallocating chunk 1\n")));
      allocator.free (ptr1);
      ACE_DEBUG ((LM_INFO, ACE_TEXT (" (%t) Deallocating chunk 3\n")));
      allocator.free (ptr3);
    }

  speed_test (loops);
  stdspeed_test (loops);

  ACE_END_TEST;
  return 0;
}

