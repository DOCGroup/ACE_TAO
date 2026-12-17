#ifndef _CONSUMER_ROUTER_H
#define _CONSUMER_ROUTER_H

#include "ace/SOCK_Acceptor.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/UPIPE_Acceptor.h"
#include "ace/Svc_Handler.h"
#include "ace/RW_Thread_Mutex.h"
#include "Peer_Router.h"

/**
 * @brief Routes messages between consumers and the event server's ACE_Stream.
 *
 * On the reader side, the router forwards messages upstream from supplier
 * routers to the connected consumers. If a consumer sends data back, the
 * writer side queues it for delivery downstream to the suppliers. A separate
 * thread handles this uncommon path so it does not delay normal traffic.
 *
 * ACE_Stream invokes the task methods through base-class pointers, so the
 * router can keep those methods protected.
 */
class Consumer_Router : public Peer_Router
{
public:
  Consumer_Router (Peer_Router_Context *prc);
  Consumer_Router (Consumer_Router const &) = delete;
  Consumer_Router (Consumer_Router &&) = delete;
  Consumer_Router &operator= (Consumer_Router const &) = delete;
  Consumer_Router &operator= (Consumer_Router &&) = delete;
  // Initialization method.

protected:
  // = ACE_Task hooks.
  int open (void *a = nullptr) override;
  // Called by the Stream to initialize the router.

  /// Shut down the router when it is removed from the stream.
  int close (u_long flags = 0) override;
  // Called by the Stream to shutdown the router.

  /// Broadcast reader messages to consumers and queue writer messages for forwarding.
  int put (ACE_Message_Block *msg, ACE_Time_Value * = nullptr) override;
  // Called by the <Peer_Handler> to pass a message to the
  // <Consumer_Router>.  The <Consumer_Router> queues up this message,
  // which is then processed in the <svc> method in a separate thread.

  /// Dequeue writer messages and forward them down the stream.
  int svc () override;
  // Runs in a separate thread to dequeue messages and pass them up
  // the stream.

  // = Dynamic linking hooks.
  int info (ACE_TCHAR **info_string, size_t length) const override;
  // Returns information about this service.
};

#endif /* _CONSUMER_ROUTER_H */
