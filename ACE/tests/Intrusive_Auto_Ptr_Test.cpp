/**
 *  @file Intrusive_Auto_Ptr_Test.cpp
 *
 *  @brief This test verifies the functionality of the @c ACE_Intrusive_Auto_Ptr
 *  implementation.
 *
 *  @author Iliyan Jeliazkov <iliyan@ociweb.com>
 */

#include "test_config.h"
#include "ace/Intrusive_Auto_Ptr.h"
#include "ace/Thread_Manager.h"

class One {
  static bool released;

  int ref;

public:
  explicit One (int refcount) : ref(refcount)
  {
    released = false;
  }

  ~One ()
  {
    released = true;
  }

  bool has_refs (int howmany)
  {
    return this->ref == howmany;
  }

  static bool was_released ()
  {
    return released;
  }

  static void intrusive_add_ref (One *);
  static void intrusive_remove_ref (One *);
};

bool One::released = true;

void
One::intrusive_add_ref (One *one) {
  ++one->ref;
}

void
One::intrusive_remove_ref (One *one) {
  --one->ref;
  if (one->ref == 0)
  {
    delete one;
  }
}

int run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Intrusive_Auto_Ptr_Test"));

  One *theone (new One(0));

  {
    ACE_TEST_ASSERT (theone->has_refs (0));
    ACE_TEST_ASSERT (!One::was_released ());

    ACE_Intrusive_Auto_Ptr<One> ip2(theone);

    {
      ACE_TEST_ASSERT (theone->has_refs (1));
      ACE_TEST_ASSERT (!One::was_released ());

      ACE_Intrusive_Auto_Ptr<One> nested_ptr(theone);
      ACE_TEST_ASSERT (theone->has_refs (2));
      ACE_TEST_ASSERT (!One::was_released ());
    }

    ACE_TEST_ASSERT (theone->has_refs (1));
    ACE_TEST_ASSERT (!One::was_released ());
  }

  ACE_TEST_ASSERT (One::was_released ());

  theone = new One (0);
  {
    ACE_Intrusive_Auto_Ptr<One> source (theone);
    ACE_Intrusive_Auto_Ptr<One> copied (source);
    ACE_Intrusive_Auto_Ptr<One> assigned (new One (0));
    assigned = source;
    ACE_TEST_ASSERT (theone->has_refs (3));
    ACE_TEST_ASSERT (source.get () == theone);
    ACE_Intrusive_Auto_Ptr<One> empty;
    empty = source;
    ACE_TEST_ASSERT (theone->has_refs (4));
    ACE_TEST_ASSERT (empty.get () == theone);
  }
  ACE_TEST_ASSERT (One::was_released ());

  // Test assigning zero.
  theone = new One(0);
  {
    ACE_TEST_ASSERT (theone->has_refs (0));
    ACE_TEST_ASSERT (!One::was_released ());

    // Transfer object to instrusive auto ptr.
    // The reference is expected to increment to 1.
    ACE_Intrusive_Auto_Ptr<One> ip2(theone);

    ACE_TEST_ASSERT (theone->has_refs (1));
    ACE_TEST_ASSERT (!One::was_released ());

    // Assign a zero instrusive auto ptr.
    // The reference is expected to decrement to 0, so that the object is
    // expected to be released.
    ACE_Intrusive_Auto_Ptr<One> ip3;
    ACE_TEST_ASSERT (static_cast<bool> (ip2));
    ACE_Intrusive_Auto_Ptr<One> const &const_ip = ip2;
    ACE_TEST_ASSERT (!(const_ip != theone));
    ACE_TEST_ASSERT (const_ip != static_cast<One *> (nullptr));
    ACE_TEST_ASSERT (!ip3);
    ip2 = ip3;
    ACE_TEST_ASSERT (!ip2);
    ACE_TEST_ASSERT (One::was_released ());
  }

  ACE_END_TEST;
  return 0;
}
