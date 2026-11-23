
/**
 *  @file FT_EventService.h
 *  @author Huang-Ming Huang <hh1@cse.wustl.edu>
 */
#ifndef FT_EVENTSERVICE_H
#define FT_EVENTSERVICE_H

#include "orbsvcs/CosNamingC.h"
#include "orbsvcs/FtRtecEventChannelAdminC.h"
#include "orbsvcs/FtRtEvent/EventChannel/FTEC_Event_Channel.h"
#include "orbsvcs/FtRtEvent/EventChannel/FTEC_Become_Primary_Listener.h"
#include "TP_Task.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL
namespace POA_RtecScheduler
{
  class Scheduler;
}
TAO_END_VERSIONED_NAMESPACE_DECL

class FT_EventService : private TAO_FTEC_Become_Primary_Listener
{
public:
  FT_EventService (FT_EventService const &) = delete;
  FT_EventService &operator= (FT_EventService const &) = delete;
  FT_EventService (FT_EventService &&) = delete;
  FT_EventService &operator= (FT_EventService &&) = delete;
  FT_EventService ();
  ~FT_EventService () override;

  int run (int argc, ACE_TCHAR *argv[]);

private:
  int parse_args (int argc, ACE_TCHAR *argv []);
  void setup_scheduler (CosNaming::NamingContext_ptr naming_context);
  int report_factory (CORBA::ORB_ptr orb,
                      FtRtecEventChannelAdmin::EventChannel_ptr ec);
  void become_primary () override;

  FT_EventService (FT_EventService const &) = delete;
  FT_EventService &operator= (FT_EventService const &) = delete;
  FT_EventService (FT_EventService &&) = delete;
  FT_EventService &operator= (FT_EventService &&) = delete;

  /// Should we use a global scheduler or a local one?
  bool global_scheduler_ {};
  std::unique_ptr<POA_RtecScheduler::Scheduler> sched_impl_ {};
  TAO_FTEC_Event_Channel::MEMBERSHIP membership_ { TAO_FTEC_Event_Channel::UNSPECIFIED };
  int num_threads_ { 1 };
  CORBA::ORB_var orb_ {};
  TP_Task task_;
};

#endif
