/**
 * @file EventType_Test.cpp
 * @brief Verify symmetric domain and type wildcard matching.
 */

#include "orbsvcs/Notify/EventType.h"
#include "ace/Assert.h"
#include "ace/Log_Msg.h"
#include "ace/OS_main.h"

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  TAO_Notify_EventType const event ("domain", "type");
  TAO_Notify_EventType const same_event ("domain", "type");
  TAO_Notify_EventType const domain_wildcard ("*", "type");
  TAO_Notify_EventType const empty_domain ("", "type");

  ACE_TEST_ASSERT (event == same_event);
  ACE_TEST_ASSERT (event == domain_wildcard);
  ACE_TEST_ASSERT (domain_wildcard == event);
  ACE_TEST_ASSERT (event == empty_domain);
  ACE_TEST_ASSERT (empty_domain == event);

  TAO_Notify_EventType const type_wildcard ("domain", "*");
  TAO_Notify_EventType const other_domain ("other", "type");
  TAO_Notify_EventType const other_domain_type_wildcard ("other", "*");

  ACE_TEST_ASSERT (event == type_wildcard);
  ACE_TEST_ASSERT (type_wildcard == event);
  ACE_TEST_ASSERT (event != other_domain);
  ACE_TEST_ASSERT (other_domain != event);
  ACE_TEST_ASSERT (event != other_domain_type_wildcard);
  ACE_TEST_ASSERT (other_domain_type_wildcard != event);

  return 0;
}
