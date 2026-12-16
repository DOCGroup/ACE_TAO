#include "ace/Log_Msg.h"
// Listing 1 code/ch05
#include "ace/Containers.h"
#include "DataElement.h"

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACE_Array<DataElement> arr (10);
  // Store the elements in the array.
  for (int i = 0; i < 10; ++i)
    {
      arr[i].setData (i);
    }

  // Checked access.
  DataElement elem;
  int const set_result = arr.set (elem, 11);
  ACE_TEST_ASSERT (set_result == -1);
  int const get_result = arr.get (elem, 11);
  ACE_TEST_ASSERT (get_result == -1);

  // Make a copy and compare to the original.
  ACE_Array<DataElement> const copy = arr;
  ACE_ASSERT (copy == arr);

  ACE_Array<DataElement>::ITERATOR iter (arr);
  while (!iter.done ())
    {
      DataElement *data {};
      iter.next (data);
      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("%d\n"), data->getData ()));
      iter.advance ();
    }
  return 0;
}
// Listing 1

