#include "Supplier.h"
#include "orbsvcs/Event_Service_Constants.h"
#include "orbsvcs/Event/EC_Event_Channel.h"
#include "orbsvcs/RtecEventCommC.h"

Supplier::Supplier (RtecEventComm::EventSourceID id,
                    RtecEventChannelAdmin::ProxyPushConsumer_ptr const consumer_proxy)
  : id_ (id),
    consumer_proxy_ (consumer_proxy)
{
}

void
Supplier::timeout_occurred ()
{
  RtecEventComm::EventSet event (1);
  if (id_ == 1)
    {
      event.length (1);
      event[0].header.type   = ACE_ES_EVENT_UNDEFINED;
      event[0].header.source = id_;
      event[0].header.ttl = 1;
    }
  else
    {
      event.length (1);
      event[0].header.type   = ACE_ES_EVENT_UNDEFINED + 1;
      event[0].header.source = id_;
      event[0].header.ttl    = 1;
    }

  this->consumer_proxy_->push (event);
}

void
Supplier::disconnect_push_supplier ()
{
}

Timeout_Consumer::Timeout_Consumer (Supplier *supplier)
  : supplier_impl_ (supplier)
{
}

void
Timeout_Consumer::push (RtecEventComm::EventSet const &events)
{
  if (events.length () == 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "TimeoutConsumer (%t) no events\n"));
      return;
    }

  ACE_DEBUG ((LM_DEBUG, "(%t) Timeout Event received\n"));
  this->supplier_impl_->timeout_occurred ();
}

void
Timeout_Consumer::disconnect_push_consumer ()
{
}

