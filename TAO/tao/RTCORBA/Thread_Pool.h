/**
 *  @file Thread_Pool.h
 *  @author Irfan Pyarali
 *  @author Johnny Willemsen
 */

#ifndef TAO_THREAD_POOL_H
#define TAO_THREAD_POOL_H

#include /**/ "ace/pre.h"
#include "tao/orbconf.h"

#if defined (TAO_HAS_CORBA_MESSAGING) && TAO_HAS_CORBA_MESSAGING != 0

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/RTCORBA/RTCORBA_includeC.h"
#include "tao/RTCORBA/RT_ORBInitializer.h"
#include "ace/Hash_Map_Manager.h"
#include "tao/Thread_Lane_Resources.h"
#include "tao/New_Leader_Generator.h"
#include "ace/Task.h"
#include "ace/Null_Mutex.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Thread_Lane;

/**
 * @class TAO_RT_New_Leader_Generator
 *
 * @brief Class for creating dynamic threads.
 *
 * \nosubgrouping
 *
 **/
class TAO_RTCORBA_Export TAO_RT_New_Leader_Generator
  : public TAO_New_Leader_Generator
{
public:
  explicit TAO_RT_New_Leader_Generator (TAO_Thread_Lane &lane);

  /// Leader/Follower class uses this method to notify the system that
  /// we are out of leaders.
  bool no_leaders_available () override;

private:
  /// Lane associated with this leader generator.
  TAO_Thread_Lane &lane_;
};

/**
 * @class TAO_Thread_Pool_Threads
 *
 * @brief Class representing a static thread running in a thread lane.
 *
 * \nosubgrouping
 *
 **/
class TAO_Thread_Pool_Threads : public ACE_Task_Base
{
public:
  TAO_Thread_Pool_Threads () = delete;
  TAO_Thread_Pool_Threads (TAO_Thread_Pool_Threads const &) = delete;
  TAO_Thread_Pool_Threads &operator= (TAO_Thread_Pool_Threads const &) = delete;
  TAO_Thread_Pool_Threads (TAO_Thread_Pool_Threads &&) = delete;
  TAO_Thread_Pool_Threads &operator= (TAO_Thread_Pool_Threads &&) = delete;
  explicit TAO_Thread_Pool_Threads (TAO_Thread_Lane &lane);

  /// Method executed when a thread is spawned.
  int svc () override;

  /// Accessor to the lane to which this thread belongs to.
  TAO_Thread_Lane &lane () const;

  /// Set TSS resources for the current thread.
  static void set_tss_resources (TAO_ORB_Core &orb_core,
                                 TAO_Thread_Lane &thread_lane);

protected:
  /// Do the real work
  virtual int run (TAO_ORB_Core &orb_core);

  /// Lane to which this thread belongs to.
  TAO_Thread_Lane &lane_;

private:
  TAO_Thread_Pool_Threads () = delete;
  TAO_Thread_Pool_Threads (TAO_Thread_Pool_Threads const &) = delete;
  TAO_Thread_Pool_Threads &operator= (TAO_Thread_Pool_Threads const &) = delete;
  TAO_Thread_Pool_Threads (TAO_Thread_Pool_Threads &&) = delete;
  TAO_Thread_Pool_Threads &operator= (TAO_Thread_Pool_Threads &&) = delete;
};

/**
 * @class TAO_Dynamic_Thread_Pool_Threads
 *
 * @brief Class representing a dynamic thread running in a thread lane.
 *
 * \nosubgrouping
 *
 **/
class TAO_Dynamic_Thread_Pool_Threads : public TAO_Thread_Pool_Threads
{
public:
  explicit TAO_Dynamic_Thread_Pool_Threads (TAO_Thread_Lane &lane);

protected:
  /// Do the real work
  int run (TAO_ORB_Core &orb_core) override;

private:
  TAO_Dynamic_Thread_Pool_Threads () = delete;
  TAO_Dynamic_Thread_Pool_Threads (TAO_Dynamic_Thread_Pool_Threads const &) = delete;
  TAO_Dynamic_Thread_Pool_Threads &operator= (
    TAO_Dynamic_Thread_Pool_Threads const &) = delete;
  TAO_Dynamic_Thread_Pool_Threads (TAO_Dynamic_Thread_Pool_Threads &&) = delete;
  TAO_Dynamic_Thread_Pool_Threads &operator= (
    TAO_Dynamic_Thread_Pool_Threads &&) = delete;
  explicit TAO_Dynamic_Thread_Pool_Threads (TAO_Thread_Lane &lane);

protected:
  /// Do the real work
  int run (TAO_ORB_Core &orb_core) override;
};

class TAO_Thread_Pool;

/**
 * @class TAO_Thread_Lane
 *
 * @brief Class representing the thread lane inside a thread pool.
 *
 * \nosubgrouping
 *
 **/
class TAO_RTCORBA_Export TAO_Thread_Lane
{
public:
  TAO_Thread_Lane (TAO_Thread_Pool &pool,
                   CORBA::ULong id,
                   CORBA::Short lane_priority,
                   CORBA::ULong static_threads,
                   CORBA::ULong dynamic_threads,
                   TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                   ACE_Time_Value const &dynamic_thread_time);
  ~TAO_Thread_Lane ();

  /// Open the lane.
  void open ();

  /// Finalize the resources.
  void finalize ();

  /// Shutdown the reactor.
  void shutdown_reactor ();

  /// Wait for threads to exit.
  void wait ();

  /// Does @a mprofile belong to us?
  int is_collocated (TAO_MProfile const &mprofile);

  /// Create the static threads - only called once.
  int create_static_threads ();

  /// Mark that this lane is shutting down, we then don't create any
  /// dynamic threads anymore. When the pool is shutting down the leader
  /// follower loop is called which can cause a request to create a
  /// new dynamic thread but we shouldn't create a new one.
  void shutting_down ();

  /// Called by the TAO_RT_New_Leader_Generator to request a new dynamic
  /// thread.
  /**
   * It can be that no thread can be created because the number of
   * threads is equal to the maximum we can have or the Thread Lane
   * is shutting down.
   * @retval true A new thread is created
   * @retval false No thread could be created
   */
  bool new_dynamic_thread ();

  /// @name Accessors
  /// @{
  TAO_Thread_Pool &pool () const;
  CORBA::ULong id () const;

  CORBA::Short lane_priority () const;
  CORBA::ULong static_threads () const;
  CORBA::ULong dynamic_threads () const;

  CORBA::ULong current_threads () const;

  CORBA::Short native_priority () const;

  TAO_Thread_Lane_Resources &resources ();

  TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan () const;

  ACE_Time_Value const &dynamic_thread_time () const;
  /// @}

private:
  /// Validate lane's priority and map it to a native value.
  void validate_and_map_priority ();

  int create_threads_i (TAO_Thread_Pool_Threads &thread_pool,
                        CORBA::ULong number_of_threads,
                        long thread_flags);

  /// Create @a number_of_threads of dynamic threads.  Can be called
  /// multiple times.
  int create_dynamic_threads (CORBA::ULong number_of_threads);

  /// The Thread Pool to which this lane belongs.
  TAO_Thread_Pool &pool_;

  /// The id of this lane
  CORBA::ULong const id_;

  CORBA::Short lane_priority_;

  /// This boolean is set when we are shutting down, then we will not create
  /// any new dynamic threads
  bool shutdown_ {};

  /// Number of static threads
  CORBA::ULong const static_threads_number_;

  /// Maximum number of threads we are allowed to create
  CORBA::ULong const dynamic_threads_number_;

  /// Array with all static threads
  TAO_Thread_Pool_Threads static_threads_;

  /// Array with all dynamic threads
  TAO_Dynamic_Thread_Pool_Threads dynamic_threads_;

  TAO_RT_New_Leader_Generator new_thread_generator_;

  TAO_Thread_Lane_Resources resources_;

  CORBA::Short native_priority_ {TAO_INVALID_PRIORITY};

  TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan const lifespan_;

  ACE_Time_Value const dynamic_thread_time_;

  /// Lock to guard all members of the lane
  mutable TAO_SYNCH_MUTEX lock_;
};

class TAO_Thread_Pool_Manager;

/**
 * @class TAO_Thread_Pool
 *
 * @brief Class representing the thread pool inside a thread pool
 * manager.
 *
 * \nosubgrouping
 *
 **/
class TAO_RTCORBA_Export TAO_Thread_Pool
{
public:
  TAO_Thread_Pool () = delete;
  /// Constructor (for pools without lanes).
  TAO_Thread_Pool (TAO_Thread_Pool_Manager &manager,
                   CORBA::ULong id,
                   CORBA::ULong stack_size,
                   CORBA::ULong static_threads,
                   CORBA::ULong dynamic_threads,
                   CORBA::Short default_priority,
                   CORBA::Boolean allow_request_buffering,
                   CORBA::ULong max_buffered_requests,
                   CORBA::ULong max_request_buffer_size,
                   TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                   ACE_Time_Value const &dynamic_thread_time);

  /// Constructor (for pools with lanes).
  TAO_Thread_Pool (TAO_Thread_Pool_Manager &manager,
                   CORBA::ULong id,
                   CORBA::ULong stack_size,
                   RTCORBA::ThreadpoolLanes const &lanes,
                   CORBA::Boolean allow_borrowing,
                   CORBA::Boolean allow_request_buffering,
                   CORBA::ULong max_buffered_requests,
                   CORBA::ULong max_request_buffer_size,
                   TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                   ACE_Time_Value const &dynamic_thread_time);
  ~TAO_Thread_Pool ();

  TAO_Thread_Pool () = delete;
  TAO_Thread_Pool (TAO_Thread_Pool const &) = delete;
  TAO_Thread_Pool &operator= (TAO_Thread_Pool const &) = delete;
  TAO_Thread_Pool (TAO_Thread_Pool &&) = delete;
  TAO_Thread_Pool &operator= (TAO_Thread_Pool &&) = delete;

  /// Open the pool.
  void open ();

  /// Finalize the resources.
  void finalize ();

  /// Shutdown the reactor.
  void shutdown_reactor ();

  /// Wait for threads to exit.
  void wait ();

  /// Mark this thread pool that we are shutting down.
  void shutting_down ();

  /// Does @a mprofile belong to us?
  int is_collocated (TAO_MProfile const &mprofile);

  /// Create the static threads - only called once.
  int create_static_threads ();

  /// Check if this thread pool has (explicit) lanes.
  bool with_lanes () const;

  /// @name Accessors
  /// @{
  TAO_Thread_Pool_Manager &manager () const;
  CORBA::ULong id () const;

  CORBA::ULong stack_size () const;
  CORBA::Boolean allow_borrowing () const;
  CORBA::Boolean allow_request_buffering () const;
  CORBA::ULong max_buffered_requests () const;
  CORBA::ULong max_request_buffer_size () const;

  TAO_Thread_Lane **lanes ();
  CORBA::ULong number_of_lanes () const;
  /// @}

private:
  TAO_Thread_Pool_Manager &manager_;
  CORBA::ULong id_;

  CORBA::ULong stack_size_;
  CORBA::Boolean allow_borrowing_;
  CORBA::Boolean allow_request_buffering_;
  CORBA::ULong max_buffered_requests_;
  CORBA::ULong max_request_buffer_size_;
  ACE_Time_Value const dynamic_thread_time_;

  TAO_Thread_Lane **lanes_;
  CORBA::ULong number_of_lanes_;
  bool with_lanes_;
};

class TAO_ORB_Core;

/**
 * @class TAO_Thread_Pool_Manager
 *
 * @brief Class for managing thread pools.
 *
 * \nosubgrouping
 *
 **/
class TAO_RTCORBA_Export TAO_Thread_Pool_Manager
{
public:
  explicit TAO_Thread_Pool_Manager (TAO_ORB_Core &orb_core);
  ~TAO_Thread_Pool_Manager ();

  /// Finalize the resources.
  void finalize ();

  /// Shutdown the reactor.
  void shutdown_reactor ();

  /// Wait for threads to exit.
  void wait ();

  /// Does @a mprofile belong to us?
  int is_collocated (TAO_MProfile const &mprofile);

  /// Create a threadpool without lanes.
  RTCORBA::ThreadpoolId
  create_threadpool (CORBA::ULong stacksize,
                     CORBA::ULong static_threads,
                     CORBA::ULong dynamic_threads,
                     RTCORBA::Priority default_priority,
                     CORBA::Boolean allow_request_buffering,
                     CORBA::ULong max_buffered_requests,
                     CORBA::ULong max_request_buffer_size,
                     TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                     ACE_Time_Value const &dynamic_thread_time);

  /// Create a threadpool with lanes.
  RTCORBA::ThreadpoolId
  create_threadpool_with_lanes (CORBA::ULong stacksize,
                                RTCORBA::ThreadpoolLanes const & lanes,
                                CORBA::Boolean allow_borrowing,
                                CORBA::Boolean allow_request_buffering,
                                CORBA::ULong max_buffered_requests,
                                CORBA::ULong max_request_buffer_size,
                                TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                                ACE_Time_Value const &dynamic_thread_time);

  /// Destroy a threadpool.
  void destroy_threadpool (RTCORBA::ThreadpoolId threadpool);

  TAO_Thread_Pool *get_threadpool (RTCORBA::ThreadpoolId thread_pool_id);

  /// Collection of thread pools.
  using THREAD_POOLS = ACE_Hash_Map_Manager<RTCORBA::ThreadpoolId, TAO_Thread_Pool *, ACE_Null_Mutex>;

  /// @name Accessors
  /// @{
  TAO_ORB_Core &orb_core () const;
  /// @}

private:
  /// @name Helpers
  /// @{
  RTCORBA::ThreadpoolId
  create_threadpool_i (CORBA::ULong stacksize,
                       CORBA::ULong static_threads,
                       CORBA::ULong dynamic_threads,
                       RTCORBA::Priority default_priority,
                       CORBA::Boolean allow_request_buffering,
                       CORBA::ULong max_buffered_requests,
                       CORBA::ULong max_request_buffer_size,
                       TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                       ACE_Time_Value const &dynamic_thread_time);

  RTCORBA::ThreadpoolId
  create_threadpool_with_lanes_i (CORBA::ULong stacksize,
                                  RTCORBA::ThreadpoolLanes const & lanes,
                                  CORBA::Boolean allow_borrowing,
                                  CORBA::Boolean allow_request_buffering,
                                  CORBA::ULong max_buffered_requests,
                                  CORBA::ULong max_request_buffer_size,
                                  TAO_RT_ORBInitializer::TAO_RTCORBA_DT_LifeSpan lifespan,
                                  ACE_Time_Value const &dynamic_thread_time);

  RTCORBA::ThreadpoolId
  create_threadpool_helper (TAO_Thread_Pool *thread_pool);
  /// @}

private:
  TAO_ORB_Core &orb_core_;

  THREAD_POOLS thread_pools_;
  RTCORBA::ThreadpoolId thread_pool_id_counter_;
  TAO_SYNCH_MUTEX lock_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "tao/RTCORBA/Thread_Pool.inl"
#endif /* __ACE_INLINE__ */

#endif /* TAO_HAS_CORBA_MESSAGING && TAO_HAS_CORBA_MESSAGING != 0 */

#include /**/ "ace/post.h"

#endif /* TAO_THREAD_POOL_H */
