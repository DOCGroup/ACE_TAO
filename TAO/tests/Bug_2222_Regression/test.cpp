#include "TestCaseC.h"

/**
 * This test exercises generated slice allocation, duplication, and free APIs.
 */
int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  Array_Typedef_slice*  body3 = Array_Typedef_alloc();
  Array_Typedef_slice* body31 = Array_Typedef_dup (body3);
  Array_Typedef_free (body3);
  Array_Typedef_free (body31);

  Typedef_Of_Imported_Array_Typedef_slice*  body4 = Typedef_Of_Imported_Array_Typedef_alloc ();
  Typedef_Of_Imported_Array_Typedef_slice*  body41 = Typedef_Of_Imported_Array_Typedef_dup (body4);
  Typedef_Of_Imported_Array_Typedef_free (body4);
  Typedef_Of_Imported_Array_Typedef_free (body41);

  return 0;
}
