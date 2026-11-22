/**
 *  @file DTP_Thread_Lane_Resources_Manager.h
 *  @author  Irfan Pyarali
 */

#ifndef TAO_RT_THREAD_LANE_RESOURCES_MANAGER_H
#define TAO_RT_THREAD_LANE_RESOURCES_MANAGER_H

#include /**/ "ace/pre.h"
#include "tao/orbconf.h"

#if defined (TAO_HAS_CORBA_MESSAGING) && TAO_HAS_CORBA_MESSAGING != 0

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/Dynamic_TP/dynamic_tp_export.h"
#include "tao/Thread_Lane_Resources_Manager.h"
#include "ace/Service_Config.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_DTP_Thread_Pool_Manager;

/**
 * @class TAO_DTP_Thread_Lane_Resources_Manager
 *
 * @brief Manager for thread lane resources.
 *
 * \nosubgrouping
 *
 **/
class TAO_Dynamic_TP_Export TAO_DTP_Thread_Lane_Resources_Manager :
  public TAO_Thread_Lane_Resources_Manager
{
public:
  TAO_DTP_Thread_Lane_Resources_Manager () = delete;
  TAO_DTP_Thread_Lane_Resources_Manager (TAO_DTP_Thread_Lane_Resources_Manager const &) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager &operator= (TAO_DTP_Thread_Lane_Resources_Manager const &) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager (TAO_DTP_Thread_Lane_Resources_Manager &&) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager &operator= (TAO_DTP_Thread_Lane_Resources_Manager &&) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager (TAO_ORB_Core &orb_core);
  ~TAO_DTP_Thread_Lane_Resources_Manager () override;

  /// Finalize resources.
  void finalize () override;

  /// Open default resources.
  int open_default_resources () override;

  /// Shutdown reactor.
  void shutdown_reactor () override;

  /// Certain ORB policies such as dropping replies on shutdown
  /// would need cleanup of transports to wake threads up.
  void close_all_transports () override;

  /// Does @a mprofile belong to us?
  int is_collocated (TAO_MProfile const &mprofile) override;

  /// @name Accessors
  /// @{
  TAO_Thread_Lane_Resources &lane_resources () override;

  TAO_Thread_Lane_Resources &default_lane_resources () override;

  TAO_DTP_Thread_Pool_Manager &tp_manager ();

  /// @}

  TAO_DTP_Thread_Lane_Resources_Manager () = delete;
  TAO_DTP_Thread_Lane_Resources_Manager (TAO_DTP_Thread_Lane_Resources_Manager const &) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager &operator= (
    TAO_DTP_Thread_Lane_Resources_Manager const &) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager (TAO_DTP_Thread_Lane_Resources_Manager &&) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager &operator= (
    TAO_DTP_Thread_Lane_Resources_Manager &&) = delete;

protected:
  /// Default lane resources.
  TAO_Thread_Lane_Resources *default_lane_resources_ {};

  /// Thread Pool Manager.
  TAO_DTP_Thread_Pool_Manager *tp_manager_ {};
};

/**
 * @class TAO_DTP_Thread_Lane_Resources_Manager_Factory
 *
 * @brief This class is a factory for managers of thread resources.
 *
 * \nosubgrouping
 *
 **/
class TAO_Dynamic_TP_Export TAO_DTP_Thread_Lane_Resources_Manager_Factory
  : public TAO_Thread_Lane_Resources_Manager_Factory
{
public:
  TAO_DTP_Thread_Lane_Resources_Manager_Factory (
    TAO_DTP_Thread_Lane_Resources_Manager_Factory const &) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager_Factory &operator= (
    TAO_DTP_Thread_Lane_Resources_Manager_Factory const &) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager_Factory (
    TAO_DTP_Thread_Lane_Resources_Manager_Factory &&) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager_Factory &operator= (
    TAO_DTP_Thread_Lane_Resources_Manager_Factory &&) = delete;
  TAO_DTP_Thread_Lane_Resources_Manager_Factory () = default;

  /// Factory method.
  TAO_Thread_Lane_Resources_Manager *create_thread_lane_resources_manager (TAO_ORB_Core &core) override;
};

ACE_STATIC_SVC_DECLARE_EXPORT (TAO_Dynamic_TP,
                               TAO_DTP_Thread_Lane_Resources_Manager_Factory)
ACE_FACTORY_DECLARE (TAO_Dynamic_TP,
                     TAO_DTP_Thread_Lane_Resources_Manager_Factory)

TAO_END_VERSIONED_NAMESPACE_DECL

#endif /* TAO_HAS_CORBA_MESSAGING && TAO_HAS_CORBA_MESSAGING != 0 */

#include /**/ "ace/post.h"

#endif /* TAO_RT_THREAD_LANE_RESOURCES_MANAGER_H */
