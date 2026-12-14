#ifndef FIXED_PRIORITY_SCHEDULER_H
#define FIXED_PRIORITY_SCHEDULER_H

#include "tao/RTScheduling/RTScheduler.h"
#include "tao/CodecFactory/CodecFactory.h"
#include "tao/LocalObject.h"
#include "FP_SchedulingC.h"
#include "Kokyu/Kokyu_dsrt.h"
#include "Kokyu_dsrt_schedulers_export.h"

struct FP_Scheduler_Traits
{
  using Guid_t = RTScheduling::Current::IdType;

  struct _QoSDescriptor_t
  {
    using Priority_t = long;
    Priority_t priority_;
  };

  using QoSDescriptor_t = _QoSDescriptor_t;

  using QoSComparator_t = Kokyu::Fixed_Priority_Comparator<QoSDescriptor_t>;

  class _Guid_Hash
  {
  public:
    u_long operator () (Guid_t const& id)
      {
        return ACE::hash_pjw ((char const *) id.get_buffer (),
                              id.length ());
      }
  };

  using Guid_Hash = _Guid_Hash;
};

class Kokyu_DSRT_Schedulers_Export FP_Segment_Sched_Param_Policy:
public FP_Scheduling::SegmentSchedulingParameterPolicy,
       public ::CORBA::LocalObject
{
 public:
     FP_Segment_Sched_Param_Policy ();
     FP_Segment_Sched_Param_Policy (FP_Segment_Sched_Param_Policy const &rhs);

     FP_Scheduling::SegmentSchedulingParameter value (
      ) override;

     void value (
        FP_Scheduling::SegmentSchedulingParameter const & value
      ) override;

     CORBA::Policy_ptr copy () override;

     CORBA::PolicyType policy_type () override;

     void destroy () override;

 private:
  FP_Scheduling::SegmentSchedulingParameter value_;
};

class Kokyu_DSRT_Schedulers_Export Fixed_Priority_Scheduler:
public FP_Scheduling::FP_Scheduler,
public ::CORBA::LocalObject
{
 public:
  Fixed_Priority_Scheduler (CORBA::ORB_ptr orb,
                 Kokyu::DSRT_Dispatcher_Impl_t,
                 int ace_sched_policy,
                 int ace_sched_scope);

  ~Fixed_Priority_Scheduler ();

  void shutdown ();

  FP_Scheduling::SegmentSchedulingParameterPolicy_ptr
    create_segment_scheduling_parameter (
        FP_Scheduling::SegmentSchedulingParameter const & value
      ) override;

  void begin_new_scheduling_segment (RTScheduling::Current::IdType const & guid,
                                             char const * name,
                                             CORBA::Policy_ptr sched_param,
                                             CORBA::Policy_ptr implicit_sched_param) override;

  void begin_nested_scheduling_segment (RTScheduling::Current::IdType const & guid,
                                                char const * name,
                                                CORBA::Policy_ptr sched_param,
                                                CORBA::Policy_ptr implicit_sched_param) override;

  void update_scheduling_segment (RTScheduling::Current::IdType const & guid,
                                          char const * name,
                                          CORBA::Policy_ptr sched_param,
                                          CORBA::Policy_ptr implicit_sched_param) override;

  void end_scheduling_segment (RTScheduling::Current::IdType const & guid,
                                       char const * name) override;

  void end_nested_scheduling_segment (RTScheduling::Current::IdType const & guid,
                                              char const * name,
                                              CORBA::Policy_ptr outer_sched_param) override;

  void send_request (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_request (PortableInterceptor::ServerRequestInfo_ptr ri,
                                RTScheduling::Current::IdType_out guid,
                                CORBA::String_out name,
                                CORBA::Policy_out sched_param,
                                CORBA::Policy_out implicit_sched_param) override;

  void send_reply (PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_poll (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void send_exception (PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void send_other (PortableInterceptor::ServerRequestInfo_ptr ri) override;

  void receive_reply (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_exception (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void receive_other (PortableInterceptor::ClientRequestInfo_ptr ri) override;

  void cancel (RTScheduling::Current::IdType const & guid) override;

  CORBA::PolicyList * scheduling_policies () override;

  void scheduling_policies (CORBA::PolicyList const & scheduling_policies) override;

  CORBA::PolicyList * poa_policies () override;

  char * scheduling_discipline_name () override;

  RTScheduling::ResourceManager_ptr create_resource_manager (char const * name,
                                                                     CORBA::Policy_ptr scheduling_parameter) override;

  void set_scheduling_parameter (PortableServer::Servant & resource,
                                         char const * name,
                                         CORBA::Policy_ptr scheduling_parameter) override;

 private:
  CORBA::ORB_var orb_;
  IOP::Codec_var codec_;
  RTScheduling::Current_var current_;
  Kokyu::DSRT_Dispatcher_Factory<FP_Scheduler_Traits>::DSRT_Dispatcher_Auto_Ptr
  kokyu_dispatcher_;
  Kokyu::DSRT_Dispatcher_Impl_t disp_impl_type_;
  int ace_sched_policy_;
  int ace_sched_scope_;
};

#endif //FIXED_PRIORITY_SCHEDULER_H
