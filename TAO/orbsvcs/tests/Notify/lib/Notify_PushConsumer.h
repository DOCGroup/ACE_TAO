/**
 *  @file Notify_PushConsumer.h
 *
 * @brief This utility class is used by clients of the Notification
 * Service to implement the servant for CosNotifyComm::PushConsumer
 *
 * @par Usage
 * 1. Derive from Notify_ProxyConsumer and implement @c push().
 * 2. Create the servant on the heap.(refcounted servant).
 * 3. Initialize the object, provide a POA.
 * 4. To connect, call @c connect(), which activates the object in the POA.
 *     You must provide a ConsumerAdmin to @c connect().
 * 5. To disconnect, call @c disconnect(), which also deactivates the object.
 *
 *  @author Pradeep Gore <pradeep@cs.wustl.edu>
 */
//=============================================================================

#ifndef TAO_NOTIFY_PUSHCONSUMER_H
#define TAO_NOTIFY_PUSHCONSUMER_H
#include /**/ "ace/pre.h"

#include "PushConsumer.h"

using TAO_Notify_PushConsumer = TAO_Notify_Tests_PushConsumer;

#include /**/ "ace/post.h"
#endif /* TAO_NOTIFY_PUSHCONSUMER_H */
