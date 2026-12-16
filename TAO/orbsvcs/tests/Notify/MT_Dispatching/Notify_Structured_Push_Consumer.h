/**
 *  @file Notify_Structured_Push_Consumer.h
 * @brief A structured push consumer implementation.
 *  @author Chad Elliott <elliott_c@ociweb.com>
 */

#ifndef TAO_NOTIFY_STRUCTURED_PUSH_CONSUMER_H
#define TAO_NOTIFY_STRUCTURED_PUSH_CONSUMER_H

#include "Notify_StructuredPushConsumer.h"

class Notify_Test_Client;

class Notify_Structured_Push_Consumer : public TAO_Notify_Tests_StructuredPushConsumer
{
public:
  Notify_Structured_Push_Consumer (
                        const char* name,
                        unsigned int expected,
                        Notify_Test_Client& client);

  Notify_Structured_Push_Consumer (Notify_Structured_Push_Consumer const&) = delete;
  Notify_Structured_Push_Consumer (Notify_Structured_Push_Consumer&&) = delete;
  Notify_Structured_Push_Consumer& operator= (Notify_Structured_Push_Consumer const&) = delete;
  Notify_Structured_Push_Consumer& operator= (Notify_Structured_Push_Consumer&&) = delete;
  void set_delay_parameters (unsigned int delay_count, unsigned long delay_period);

protected:
  void push_structured_event (CosNotification::StructuredEvent const&) override;

  ACE_CString name_;
  unsigned int expected_;
  unsigned int count_;
  unsigned int delay_count_;
  unsigned long delay_period_;

  Notify_Test_Client& client_;
};

#endif /* TAO_NOTIFY_STRUCTURED_PUSH_CONSUMER_H */
