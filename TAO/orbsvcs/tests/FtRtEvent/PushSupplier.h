/**
 *  @file PushSupplier.h
 *  @author Huang-Ming Huang <hh1@cse.wustl.edu>
 */

#ifndef PUSHSUPPLIER_H
#define PUSHSUPPLIER_H

#include "orbsvcs/RtecEventCommS.h"
#include "orbsvcs/RtecEventChannelAdminC.h"
#include "ace/Event_Handler.h"
#include "ace/Task.h"
#include "ace/Reactor.h"
#include "ace/Time_Value.h"

class PushSupplier_impl :
   public virtual ACE_Event_Handler
 , public virtual POA_RtecEventComm::PushSupplier
{
public:
  PushSupplier_impl(CORBA::ORB_ptr orb);
  ~PushSupplier_impl() override;
  PushSupplier_impl (PushSupplier_impl &&) = delete;
  PushSupplier_impl &operator= (PushSupplier_impl const &) = delete;
  PushSupplier_impl &operator= (PushSupplier_impl &&) = delete;

  int init (RtecEventChannelAdmin::EventChannel_ptr);

  void disconnect_push_supplier () override;
private:
  class ReactorTask : public ACE_Task_Base
  {
  public:
    // ctor
    ReactorTask(ACE_Event_Handler* handler) : reactor_(0), handler_(handler){}
    ReactorTask (ReactorTask const &) = delete;
    ReactorTask (ReactorTask &&) = delete;
    ReactorTask &operator= (ReactorTask const &) = delete;
    ReactorTask &operator= (ReactorTask &&) = delete;
    int svc () override;
    // The thread entry point.

    ACE_Reactor* reactor_ {};
    ACE_Event_Handler* handler_ {};
  };

  int handle_timeout (ACE_Time_Value const &current_time,
                    void const *act = nullptr) override;
  CORBA::ORB_var orb_ {};
  CORBA::ULong seq_no_ {};
  ReactorTask reactor_task_;
  RtecEventChannelAdmin::ProxyPushConsumer_var consumer_ {};
  PushSupplier_impl(const PushSupplier_impl&);
  bool operator==(const PushSupplier_impl&);
};
#endif
