/**
 *  @file Transport_Timer.h
 *  @author Carlos O'Ryan <coryan@uci.edu>
 */

#ifndef TAO_TRANSPORT_TIMER_H
#define TAO_TRANSPORT_TIMER_H

#include /**/ "ace/pre.h"
#include "ace/Event_Handler.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include /**/ "tao/Versioned_Namespace.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Transport;

namespace TAO
{
  /**
  * @class Transport_Timer
  *
  * @brief Allows TAO_Transport instances to receive timeout
  *        notifications from the Reactor.  In other words, implements
  *        the Adapter Role, of the Adapter Pattern, where the Adaptee
  *        is a TAO_Transport and the client is the Reactor.
  */
  class Transport_Timer : public ACE_Event_Handler
  {
  public:
    Transport_Timer () = delete;
    /// Constructor
    /**
    * @param transport The adaptee
    */
    explicit Transport_Timer (TAO_Transport *transport);
    Transport_Timer (Transport_Timer const &) = delete;
    Transport_Timer &operator= (Transport_Timer const &) = delete;
    Transport_Timer (Transport_Timer &&) = delete;
    Transport_Timer &operator= (Transport_Timer &&) = delete;

    /// Receive timeout events from the Reactor and forward them to the
    /// TAO_Transport
    int handle_timeout (ACE_Time_Value const &current_time, void const *act) override;
  private:
    /// The Adaptee
    TAO_Transport *transport_;
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"

#endif  /* TAO_TRANSPORT_TIMER_H */
