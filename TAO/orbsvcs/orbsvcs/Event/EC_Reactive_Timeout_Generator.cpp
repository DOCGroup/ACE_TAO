#include "orbsvcs/Event/EC_Reactive_Timeout_Generator.h"
#include "ace/Reactor.h"
#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_EC_Reactive_Timeout_Generator::
      TAO_EC_Reactive_Timeout_Generator (ACE_Reactor *reactor)
 : reactor_ (reactor)
{
}

TAO_EC_Reactive_Timeout_Generator::~TAO_EC_Reactive_Timeout_Generator ()
{
}

void
TAO_EC_Reactive_Timeout_Generator::activate ()
{
}

void
TAO_EC_Reactive_Timeout_Generator::shutdown ()
{
  this->reactor_->cancel_timer (std::addressof (this->event_handler_));
  this->event_handler_.reactor (nullptr);
}

int
TAO_EC_Reactive_Timeout_Generator::schedule_timer (
      TAO_EC_Timeout_Filter* filter,
      ACE_Time_Value const & delta,
      ACE_Time_Value const & interval)
{
  return this->reactor_->schedule_timer (std::addressof (this->event_handler_),
                                         static_cast<void*> (filter),
                                         delta,
                                         interval);
}

int
TAO_EC_Reactive_Timeout_Generator::cancel_timer (
      TAO_EC_QOS_Info const &,
      int id)
{
  void const *vp;

  return this->reactor_->cancel_timer (id, &vp);
}

TAO_END_VERSIONED_NAMESPACE_DECL
