/**
 *  @file Builder.h
 *  @brief The builder creates Tasks, Jobs, POAs.
 *  @author Pradeep Gore <pradeep@cs.wustl.edu>
 */
#ifndef BUILDER_H
#define BUILDER_H

#include "orbsvcs/CosNamingC.h"
#include "tao/RTPortableServer/RTPortableServer.h"

#include "ace/Service_Config.h"
#include "ace/Service_Object.h"
#include "ace/Arg_Shifter.h"

class Activity;
class Periodic_Task;
class Job_i;
class POA_Holder;

using POA_LIST = POA_Holder**;
using TASK_LIST = Periodic_Task**;
using JOB_LIST = Job_i**;

/**
 * @class Builder
 *
 * @brief A service object that creates Tasks, Jobs, POAs.
 */
class Builder : public ACE_Service_Object
{
 public:
  Builder ();
  ~Builder () override;
  Builder (Builder const &) = delete;
  Builder (Builder &&) = delete;
  Builder &operator= (Builder const &) = delete;
  Builder &operator= (Builder &&) = delete;

  /// @name Service_Object virtual method overloads
  /// @{
  int init (int argc, ACE_TCHAR *argv[]) override;
  int fini () override;
  /// @}

  /// @name List access
  /// @{
  POA_LIST const &poa_list () const;
  TASK_LIST const &task_list () const;
  JOB_LIST const &job_list () const;
  /// @}

 protected:
  /// Number of POA's declared
  int poa_count_;

  /// The list of POA's.
  POA_LIST poa_list_;

  /// Number of Tasks's declared
  int task_count_;

  /// The list of Tasks.
  TASK_LIST task_list_;

  /// Number of Jobs's declared
  int job_count_;

  /// The list of Jobs
  JOB_LIST job_list_;
};

ACE_STATIC_SVC_DECLARE (Builder)

ACE_FACTORY_DECLARE (ACE_Local_Service, Builder)

#endif /* BUILDER_H */
