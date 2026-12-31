#include "ace/Log_Msg.h"

// Listing 1 code/ch05
#include "ace/Containers.h"
#include "DataElement.h"
#include <array>
#include <memory>

// Create a new type of list that can store only DataElements.
using MyList = ACE_DLList<DataElement>;
// Listing 1

// Listing 2 code/ch05
class ListTest
{
public:
  int run ();
  void displayList (MyList &list); // Display all elements.
  void clearList (MyList &list);    // Remove all list entries.
};
// Listing 2
// Listing 3 code/ch05
int
ListTest::run ()
{
  ACE_TRACE ("ListTest::run");

  // Create a list and insert 100 elements.
  std::array<DataElement, 100> elements;
  MyList list1;
  int value {};
  for (DataElement &element : elements)
    {
      element.setData (value++);
      if (list1.insert_tail (std::addressof (element)) == nullptr)
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot insert list entry\n")), -1);
        }
    }

  // Iterate through and display to output.
  this->displayList (list1);

  // Create a copy of list1.
  MyList list2;
  list2 = list1;
  if (list2.size () != list1.size ())
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot copy all list entries\n")), -1);
    }

  // Iterate over the copy and display it to output.
  this->displayList (list2);

  // The lists share the elements, but each has its own list nodes.
  this->clearList (list2);
  ACE_TEST_ASSERT (list1.size () == elements.size ());
  ACE_TEST_ASSERT (list2.is_empty ());
  return 0;
}
// Listing 3
// Listing 4 code/ch05
void
ListTest::clearList (MyList &list)
{
  ACE_TRACE ("ListTest::clearList");

  while (!list.is_empty ())
    {
      list.delete_head ();
    }
}
// Listing 4
// Listing 5 code/ch05
void
ListTest::displayList (MyList &list)
{
  ACE_TRACE ("ListTest::displayList");

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Forward iteration\n")));
  ACE_DLList_Iterator<DataElement> iter (list);
  DataElement *element {};
  while (iter.next (element))
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("%d:"), element->getData ()));
      iter.advance ();
    }
  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n")));

  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Reverse Iteration\n")));
  ACE_DLList_Reverse_Iterator<DataElement> riter (list);
  while (riter.next (element))
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("%d:"), element->getData ()));
      riter.advance ();
    }
  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n")));
}
// Listing 5
int ACE_TMAIN (int, ACE_TCHAR *[])
{
  ListTest test;
  int const result = test.run ();
  ACE_TEST_ASSERT (DataElement::numOfActiveObjects () == 0);
  return result;
}

