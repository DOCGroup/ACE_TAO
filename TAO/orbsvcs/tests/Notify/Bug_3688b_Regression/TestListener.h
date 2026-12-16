#ifndef testListener_h
#define testListener_h

#include "bug3688_export.h"

#include <string>
#include <vector>

#include "orbsvcs/CosNotifyChannelAdminS.h"
#include "orbsvcs/CosNotifyCommC.h"

struct bug3688_Export TestListener
:
  public POA_CosNotifyComm::StructuredPushConsumer
{
  TestListener(
    CORBA::ORB * p_orb,
    std::string const & rc_channelIor,
    std::string const & rc_filterExpression = "");

  ~TestListener() override;

  TestListener (TestListener const&) = delete;
  TestListener (TestListener&&) = delete;
  TestListener& operator= (TestListener const&) = delete;
  TestListener& operator= (TestListener&&) = delete;

  void push_structured_event (
    CosNotification::StructuredEvent const & notification) override;

  void disconnect_structured_push_consumer () override;

  void offer_change(
    CosNotification::EventTypeSeq const & added,
    CosNotification::EventTypeSeq const & removed) override;

  PortableServer::POA_var mv_rootPOA;
  PortableServer::ObjectId_var mv_oid;
  CORBA::Object_var mv_this;
  CosNotifyChannelAdmin::EventChannel_var mv_eventChannel;
  CosNotifyChannelAdmin::ConsumerAdmin_var mv_consumerAdmin;
  CosNotifyComm::StructuredPushConsumer_var mv_structuredPushConsumer;
  CosNotifyChannelAdmin::StructuredProxyPushSupplier_var mv_proxySupplier;
  CosNotifyChannelAdmin::ProxyID m_proxySupplierId;
  CosNotifyChannelAdmin::AdminID m_consumerAdminId;

  std::vector<CORBA::Long> m_receivedData;
};

#endif /* testListener_h */
