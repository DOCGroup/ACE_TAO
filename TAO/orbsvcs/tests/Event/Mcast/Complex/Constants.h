#ifndef TAO_EVENT_MCAST_COMPLEX_CONSTANTS_H
#define TAO_EVENT_MCAST_COMPLEX_CONSTANTS_H

#include "orbsvcs/Event_Service_Constants.h"

inline constexpr long A_EVENT_TYPE = ACE_ES_EVENT_UNDEFINED + 1;
inline constexpr long B_EVENT_TYPE = A_EVENT_TYPE + 1;
inline constexpr long C_EVENT_TYPE = B_EVENT_TYPE + 1;

inline constexpr long SOURCE_ID = ACE_ES_EVENT_SOURCE_ANY + 1;

#endif /* TAO_EVENT_MCAST_COMPLEX_CONSTANTS_H */
