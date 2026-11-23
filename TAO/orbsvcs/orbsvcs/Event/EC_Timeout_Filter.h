
/**
 *  @file EC_Timeout_Filter.h
 *  @author Carlos O'Ryan (coryan@cs.wustl.edu)
 *
 * Based on previous work by Tim Harrison (harrison@cs.wustl.edu) and
 * other members of the DOC group. More details can be found in:
 *
 * http://doc.ece.uci.edu/~coryan/EC/index.html
 */

#ifndef TAO_EC_TIMEOUT_FILTER_H
#define TAO_EC_TIMEOUT_FILTER_H

#include /**/ "ace/pre.h"

#include "orbsvcs/Event/EC_Filter.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/Event/EC_QOS_Info.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_EC_Event_Channel_Base;
class TAO_EC_ProxyPushSupplier;

/**
 * @class TAO_EC_Timeout_Filter
 *
 * @brief A filter based on event type/source
 *
 * This filter only accept events with a predefined type/source,
 * both the source and the type can be wildcards.
 */
class TAO_RTEvent_Serv_Export TAO_EC_Timeout_Filter : public TAO_EC_Filter
{
public:
  TAO_EC_Timeout_Filter (TAO_EC_Timeout_Filter const &) = delete;
  TAO_EC_Timeout_Filter (TAO_EC_Timeout_Filter &&) = delete;
  TAO_EC_Timeout_Filter& operator= (TAO_EC_Timeout_Filter const &) = delete;
  TAO_EC_Timeout_Filter& operator= (TAO_EC_Timeout_Filter &&) = delete;
  TAO_EC_Timeout_Filter (TAO_EC_Event_Channel_Base *event_channel,
                         TAO_EC_ProxyPushSupplier *supplier,
                         TAO_EC_QOS_Info const &qos_info,
                         RtecEventComm::EventType type,
                         RtecEventComm::Time period);
  virtual ~TAO_EC_Timeout_Filter () override;

  /// Return the QOS_Info for this Timeout filter.
  TAO_EC_QOS_Info const &qos_info () const;

  /// The type of timeout event that we generate.
  RtecEventComm::EventType type () const;

  /// Callback from the Timeout_Generator
  void push_to_proxy (RtecEventComm::EventSet const &event, TAO_EC_QOS_Info& qos_info);

  /// @name The TAO_EC_Filter methods
  /// @{
  int filter (RtecEventComm::EventSet const &event,
              TAO_EC_QOS_Info& qos_info) override;
  int filter_nocopy (RtecEventComm::EventSet& event,
                     TAO_EC_QOS_Info& qos_info) override;
  void push (RtecEventComm::EventSet const &event,
             TAO_EC_QOS_Info& qos_info) override;
  void push_nocopy (RtecEventComm::EventSet& event,
                    TAO_EC_QOS_Info& qos_info) override;
  void clear () override;
  CORBA::ULong max_event_size () const override;
  int can_match (RtecEventComm::EventHeader const &header) const override;
  int add_dependencies (RtecEventComm::EventHeader const &header,
                        TAO_EC_QOS_Info const &qos_info) override;

  /// @}
private:
  TAO_EC_Timeout_Filter (TAO_EC_Timeout_Filter const &) = delete;
  TAO_EC_Timeout_Filter (TAO_EC_Timeout_Filter &&) = delete;
  TAO_EC_Timeout_Filter& operator= (TAO_EC_Timeout_Filter const &) = delete;
  TAO_EC_Timeout_Filter& operator= (TAO_EC_Timeout_Filter &&) = delete;

private:
  /// The event channel.
  TAO_EC_Event_Channel_Base* event_channel_;

  /// The supplier that finally receives the timeout event.
  TAO_EC_ProxyPushSupplier *supplier_;

  /// Events "generated" by this filter use this QOS_Info.
  TAO_EC_QOS_Info qos_info_;

  /// The type of timeout event...
  RtecEventComm::EventType type_;

  /// The period for deadline timeouts...
  RtecEventComm::Time period_;

  /// The ID of the timeout in the Timeout_Generator, for
  /// cancellation.
  long id_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "orbsvcs/Event/EC_Timeout_Filter.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_EC_TIMEOUT_FILTER_H */
