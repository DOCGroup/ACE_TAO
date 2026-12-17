/**
 *  @file PushConsumer.h
 *  @author Huang-Ming Huang <hh1@cse.wustl.edu>
 */

#ifndef PUSHCONSUMERIMPL_H
#define PUSHCONSUMERIMPL_H

#include "orbsvcs/RtecEventCommS.h"

class PushConsumer_impl :
public virtual POA_RtecEventComm::PushConsumer
{
public:
  PushConsumer_impl(CORBA::ORB_ptr orb);
  PushConsumer_impl (PushConsumer_impl &&) = delete;
  PushConsumer_impl &operator= (PushConsumer_impl const &) = delete;
  PushConsumer_impl &operator= (PushConsumer_impl &&) = delete;

    void push (
        const RtecEventComm::EventSet & data) override;

    void disconnect_push_consumer () override;
private:
  CORBA::ORB_var orb_ {};
  PushConsumer_impl(const PushConsumer_impl&);
  bool operator==(const PushConsumer_impl&);
};
#endif
