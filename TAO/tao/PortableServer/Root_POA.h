/**
 *  @file Root_POA.h
 *  @brief Header file for CORBA's ORB type.
 *  @author  Irfan Pyarali <irfan@cs.wustl.edu>
 */

#ifndef TAO_ROOT_POA_H
#define TAO_ROOT_POA_H

#include /**/ "ace/pre.h"

#include "tao/PortableServer/portableserver_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

// Object Adapter
#include "tao/PortableServer/Object_Adapter.h"

// POA Policy Set
#include "tao/PortableServer/POA_Policy_Set.h"

// Cached POA Policies
#include "tao/PortableServer/POA_Cached_Policies.h"
#include "tao/PortableServer/Active_Policy_Strategies.h"

#include "tao/PortableServer/ORT_Adapter.h"

#include "tao/PortableServer/PortableServer.h"

// Object_Key
#include "tao/Object_KeyC.h"

// Local Object
#include "tao/LocalObject.h"

// Portable Interceptor
#include "tao/PI_ForwardC.h"

// OctetSeq
#include "tao/OctetSeqC.h"

#include "ace/SString.h"

#include <string>
#include <utility>
#include <vector>
#include "ace/Hash_Map_Manager_T.h"
#include "ace/Synch_Traits.h"
#include "ace/Thread_Mutex.h"
#include "ace/Recursive_Thread_Mutex.h"
#include "ace/Null_Mutex.h"

// This is to remove "inherits via dominance" warnings from MSVC.
// MSVC is being a little too paranoid.
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

// Forward Declaration
class TAO_Acceptor_Filter;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
class TAO_Acceptor_Filter_Factory;
class TAO_POAManager_Factory;
#endif

class TAO_Network_Priority_Hook;
class TAO_Acceptor_Registry;
class TAO_IORInfo;
class TAO_Regular_POA;
class TAO_Active_Object_Map;

namespace PortableInterceptor
{
  class IORInfo;
  using IORInfo_ptr = IORInfo *;
}

namespace TAO
{
  class ORT_Adapter;
  class ORT_Adapter_Factory;

  namespace Portable_Server
  {
    class Servant_Upcall;
    class POA_Current_Impl;
    class Temporary_Creation_Time;
  }
}

namespace PortableServer
{
  class POAManager;
  using POAManager_ptr = POAManager *;
}

/**
 * @class TAO_Root_POA
 *
 * @brief Implementation of the PortableServer::POA interface.
 *
 * Implementation of the PortableServer::POA interface.
 */
class TAO_PortableServer_Export TAO_Root_POA
  : public virtual PortableServer::POA,
    public virtual ::CORBA::LocalObject
{
public:
  friend class TAO_Object_Adapter;
  friend class TAO::Portable_Server::Servant_Upcall;
  friend class TAO::Portable_Server::Non_Servant_Upcall;
  friend class TAO_POA_Manager;
  friend class TAO_RT_Collocation_Resolver;
  friend class TAO_IORInfo;

  using String = ACE_CString;

  /// @note Temporarily for debugging, useful for debugging and status retrieval,
  /// could be removed with future rework of the AOM.
  TAO_Active_Object_Map * get_active_object_map() const;

#if !defined (CORBA_E_MICRO)
  PortableServer::POA_ptr create_POA (
      char const *adapter_name,
      PortableServer::POAManager_ptr poa_manager,
      CORBA::PolicyList const &policies) override;

  PortableServer::POA_ptr find_POA (char const *adapter_name,
                                    CORBA::Boolean activate_it) override;
#endif

  void destroy (CORBA::Boolean etherealize_objects,
                CORBA::Boolean wait_for_completion) override;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  PortableServer::ThreadPolicy_ptr create_thread_policy (
      PortableServer::ThreadPolicyValue value) override;
#endif /* TAO_HAS_MINIMUM_POA == 0 */

#if !defined (CORBA_E_MICRO)
  PortableServer::LifespanPolicy_ptr create_lifespan_policy (
      PortableServer::LifespanPolicyValue value) override;
#endif

#if !defined (CORBA_E_MICRO)
  PortableServer::IdUniquenessPolicy_ptr create_id_uniqueness_policy (
      PortableServer::IdUniquenessPolicyValue value) override;
#endif

#if !defined (CORBA_E_MICRO)
  PortableServer::IdAssignmentPolicy_ptr create_id_assignment_policy (
      PortableServer::IdAssignmentPolicyValue value) override;
#endif

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  PortableServer::ImplicitActivationPolicy_ptr
  create_implicit_activation_policy (
      PortableServer::ImplicitActivationPolicyValue value) override;

  PortableServer::ServantRetentionPolicy_ptr
  create_servant_retention_policy (
      PortableServer::ServantRetentionPolicyValue value) override;

  PortableServer::RequestProcessingPolicy_ptr
  create_request_processing_policy (
      PortableServer::RequestProcessingPolicyValue value) override;
#endif /* TAO_HAS_MINIMUM_POA == 0 && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO) */

  char * the_name () override;

  PortableServer::POA_ptr the_parent () override;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  PortableServer::POAList *the_children () override;
#endif /* TAO_HAS_MINIMUM_POA == 0 && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO) */

  PortableServer::POAManager_ptr the_POAManager () override;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  PortableServer::POAManagerFactory_ptr the_POAManagerFactory () override;
#endif

  /// This method returns the adapter_name as a sequence of strings of
  /// length one or more or just a fixed name depending on the Object
  /// Adapter. Added wrt to ORT Spec.
  PortableInterceptor::AdapterName *adapter_name ();

  /// Store the given TaggedComponent for eventual insertion into all
  /// object reference profiles.
  void save_ior_component (IOP::TaggedComponent const &component);

  /// Store the given TaggedComponent for eventual insertion into all
  /// object reference profiles with the given ProfileId.
  void save_ior_component_and_profile_id (
    IOP::TaggedComponent const &component,
    IOP::ProfileId profile_id);

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  PortableServer::AdapterActivator_ptr the_activator () override;

  void the_activator (PortableServer::AdapterActivator_ptr adapter_activator) override;

  PortableServer::ServantManager_ptr get_servant_manager () override;

  void set_servant_manager (PortableServer::ServantManager_ptr imgr) override;

  PortableServer::Servant get_servant () override;

  void set_servant (PortableServer::Servant servant) override;
#endif /* TAO_HAS_MINIMUM_POA == 0 !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO) */

  PortableServer::ObjectId *activate_object (PortableServer::Servant p_servant) override;

  void activate_object_with_id (PortableServer::ObjectId const &id,
                                PortableServer::Servant p_servant) override;

  void deactivate_object (PortableServer::ObjectId const &oid) override;

  CORBA::Object_ptr create_reference (char const *intf) override;

#if !defined (CORBA_E_MICRO)
  CORBA::Object_ptr create_reference_with_id (
      PortableServer::ObjectId const &oid,
      char const *intf) override;
#endif

  PortableServer::ObjectId *servant_to_id (PortableServer::Servant p_servant) override;

  PortableServer::ObjectId *servant_to_user_id (PortableServer::Servant p_servant);

  CORBA::Object_ptr servant_to_reference (PortableServer::Servant p_servant) override;

  PortableServer::Servant reference_to_servant (CORBA::Object_ptr reference) override;

  PortableServer::ObjectId *reference_to_id (CORBA::Object_ptr reference) override;

  PortableServer::Servant id_to_servant (PortableServer::ObjectId const &oid) override;

  CORBA::Object_ptr id_to_reference (PortableServer::ObjectId const &oid) override;

  CORBA::OctetSeq *id () override;

  /// Accessor for POA policies.
  TAO_POA_Policy_Set &policies ();

  /// Get the set policy of the given type.
  CORBA::Policy_ptr get_policy (CORBA::PolicyType policy);

  /// This method gives the policies that are exposed to the client.
  /// These policies are shipped within the IOR.
  virtual CORBA::PolicyList *client_exposed_policies (
      CORBA::Short object_priority);

  TAO_Root_POA (String const &name,
                PortableServer::POAManager_ptr poa_manager,
                TAO_POA_Policy_Set const &policies,
                TAO_Root_POA *parent,
                ACE_Lock &lock,
                TAO_SYNCH_MUTEX &thread_lock,
                TAO_ORB_Core &orb_core,
                TAO_Object_Adapter *object_adapter);

  virtual ~TAO_Root_POA ();

  static char name_separator ();

  static CORBA::ULong name_separator_length ();

  static constexpr size_t TAO_OBJECTKEY_PREFIX_SIZE = 4;

  static CORBA::Octet const objectkey_prefix[TAO_OBJECTKEY_PREFIX_SIZE];

  TAO_Object_Adapter::poa_name const &folded_name () const;

  TAO_Object_Adapter::poa_name const &system_name () const;

  static void check_for_valid_wait_for_completions (
      TAO_ORB_Core const &orb_core,
      CORBA::Boolean wait_for_completion);

  /// ORB Core for POA.
  TAO_ORB_Core &orb_core () const;

  /// obtain a reference to the cached_profiles
  TAO::Portable_Server::Cached_Policies& cached_policies ();

  /// obtain a handle to the network priority hooks
  TAO_Network_Priority_Hook* network_priority_hook ();

  TAO::Portable_Server::Cached_Policies::PriorityModel priority_model () const;

  CORBA::Boolean cleanup_in_progress ();

  /// Calls protected static method used when POACurrent is not appropriate.
  static int parse_ir_object_key (TAO::ObjectKey const &object_key,
                                  PortableServer::ObjectId &user_id);

  TAO_Object_Adapter &object_adapter ();

  ACE_Lock &lock ();

  /// Create the correct stub, properly initialized with the
  /// attributes and policies attached to the current POA.
  TAO_Stub* key_to_stub (TAO::ObjectKey const &key,
                         char const *type_id,
                         CORBA::Short priority);

  /// Accessor methods to POA state.
  /**
   * The POA can be in one of HOLDING, ACTIVE, DISCARDING, INACTIVE
   * and NON_EXISTENT states.
   */
  PortableInterceptor::AdapterState get_adapter_state ();

  virtual void *thread_pool () const;

  virtual CORBA::Policy *server_protocol ();

  CORBA::ULong outstanding_requests () const;

  ACE_CString const &name () const;

  CORBA::Boolean waiting_destruction () const;

  static void ort_adapter_factory_name (char const *name);

  static char const *ort_adapter_factory_name ();

  /// Sets the value of TAO_POA_Static_Resources::imr_client_adapter_name_.
  static void imr_client_adapter_name (char const *name);

  /// Gets the value of TAO_POA_Static_Resources::imr_client_adapter_name_.
  static char const *imr_client_adapter_name ();

  CORBA::Object_ptr invoke_key_to_object ();

  CORBA::Boolean system_id ();

  CORBA::ULong waiting_servant_deactivation () const;

  /// Return the POA Manager related to this POA
  TAO_POA_Manager &tao_poa_manager ();

  bool is_poa_generated (CORBA::Object_ptr reference,
                         PortableServer::ObjectId &system_id);

  /*
   * Validate if the servant may be activated
   * @retval true This servant may be activated
   * @retval false This servant may not be activated
   */
  bool is_servant_activation_allowed (
    PortableServer::Servant servant,
    bool &wait_occurred_restart_call);

  int rebind_using_user_id_and_system_id (
    PortableServer::Servant servant,
    PortableServer::ObjectId const &user_id,
    PortableServer::ObjectId const &system_id,
    TAO::Portable_Server::Servant_Upcall &servant_upcall);

  CORBA::Boolean servant_has_remaining_activations (
    PortableServer::Servant servant);

  bool allow_implicit_activation () const;

  bool allow_multiple_activations () const;

  int is_servant_active (
    PortableServer::Servant servant,
    bool &wait_occurred_restart_call);

  void deactivate_object_i (PortableServer::ObjectId const &oid);

  CORBA::Boolean is_persistent () const;

  CORBA::Short server_priority () const;

  bool has_system_id () const;

  PortableServer::Servant find_servant (PortableServer::ObjectId const &system_id);

  TAO_Servant_Location servant_present (
    PortableServer::ObjectId const &system_id,
    PortableServer::Servant &servant);

  PortableServer::Servant find_servant (
        PortableServer::ObjectId const &system_id,
        TAO::Portable_Server::Servant_Upcall &servant_upcall,
        TAO::Portable_Server::POA_Current_Impl &poa_current_impl);

  /**
   * Find the the servant with ObjectId @a system_id, and retrieve
   * its priority. Usually used in RT CORBA with SERVER_DECLARED
   * priority model.
   *
   * @return -1 if servant does not exist, else 0 indicating the
   * servant exists and priority successfully retrieved.
   */
  int find_servant_priority (
        PortableServer::ObjectId const &system_id,
        CORBA::Short &priority);

  int unbind_using_user_id (PortableServer::ObjectId const &user_id);

  void cleanup_servant (
    PortableServer::Servant servant,
    PortableServer::ObjectId const &user_id);

  void post_invoke_servant_cleanup(
    PortableServer::ObjectId const &system_id,
    TAO::Portable_Server::Servant_Upcall const &servant_upcall);

   bool validate_lifespan (
    CORBA::Boolean is_persistent,
    TAO::Portable_Server::Temporary_Creation_Time const& creation_time) const;

  PortableServer::ObjectId *activate_object_i (
      PortableServer::Servant p_servant,
      CORBA::Short priority,
      bool &wait_occurred_restart_call);

  CORBA::Object_ptr id_to_reference_i (PortableServer::ObjectId const &oid,
                                       bool indirect);

  PortableServer::ObjectId *servant_to_id_i (PortableServer::Servant servant);

  TAO_SYNCH_CONDITION &servant_deactivation_condition ();

  bool is_poa_generated_id (PortableServer::ObjectId const &id);

  /// Check the state of this POA
  void check_state ();

  int delete_child (String const &child);

  PortableServer::Servant user_id_to_servant_i (PortableServer::ObjectId const &oid);

  CORBA::ORB_ptr _get_orb () override;

  /// These hooks are needed by the CSD strategy to override
  /// and no-ops by default.

  /// Hook - The POA has been (or is being) activated.
  virtual void poa_activated_hook ();

  /// Hook - The POA has been deactivated.
  virtual void poa_deactivated_hook ();

  /// Hook - A servant has been activated.
  virtual void servant_activated_hook (PortableServer::Servant servant,
                               PortableServer::ObjectId const& oid);

  /// Hook - A servant has been deactivated.
  virtual void servant_deactivated_hook (PortableServer::Servant servant,
                                 PortableServer::ObjectId const& oid);

protected:
#if (TAO_HAS_MINIMUM_POA == 0)
  int enter ();

  int exit ();
#endif /* TAO_HAS_MINIMUM_POA == 0 */

#if ! defined (CORBA_E_MICRO)
  /// Template method for creating new POA's of this type.
  virtual TAO_Root_POA *new_POA (String const &name,
                            PortableServer::POAManager_ptr poa_manager,
                            TAO_POA_Policy_Set const &policies,
                            TAO_Root_POA *parent,
                            ACE_Lock &lock,
                            TAO_SYNCH_MUTEX &thread_lock,
                            TAO_ORB_Core &orb_core,
                            TAO_Object_Adapter *object_adapter);

  PortableServer::POA_ptr create_POA_i (
      char const *adapter_name,
      PortableServer::POAManager_ptr poa_manager,
      CORBA::PolicyList const &policies);

  PortableServer::POA_ptr create_POA_i (String const &adapter_name,
                                        PortableServer::POAManager_ptr poa_manager,
                                        TAO_POA_Policy_Set const &policies);

  TAO_Root_POA *find_POA_i (ACE_CString const &child_name,
                            CORBA::Boolean activate_it);
#endif

  void destroy_i (CORBA::Boolean etherealize_objects,
                  CORBA::Boolean wait_for_completion);

  void complete_destruction_i ();

  PortableServer::POAList *the_children_i ();

  /// This method returns the adapter_name as a sequence of strings of
  /// length one or more or just a fixed name depending on the Object
  /// Adapter. Added wrt to ORT Spec.
  PortableInterceptor::AdapterName *adapter_name_i ();

  /// Method to notify the IOR Interceptors when there is a state
  /// changed not related to POAManager.
  void adapter_state_changed (
      TAO::ORT_Array const &array_obj_ref_template,
      PortableInterceptor::AdapterState state);

  /// Add the given tagged component to all profiles.
  void add_ior_component (TAO_MProfile & mprofile,
                          IOP::TaggedComponent const & component);

  /// Add the given tagged component to all profiles matching the given
  /// ProfileId.
  void add_ior_component_to_profile (TAO_MProfile & mprofile,
                                     IOP::TaggedComponent const & component,
                                     IOP::ProfileId profile_id);

  /// Wrapper for the ORB's key_to_object that will alter the object pointer
  /// if the ImplRepo is used.
  CORBA::Object_ptr key_to_object (TAO::ObjectKey const &key,
                                   char const *type_id,
                                   TAO_ServantBase *servant,
                                   CORBA::Boolean collocated,
                                   CORBA::Short priority,
                                   bool indirect);

  /// Like key_to_stub() but assume that the ORB is not shutting down.
  virtual TAO_Stub* key_to_stub_i (TAO::ObjectKey const &key,
                                   char const *type_id,
                                   CORBA::Short priority);

  /// Encode endpoints after successful profile creation and require at least one profile.
  static void encode_profile_endpoints (TAO_MProfile &mprofile, TAO_Acceptor_Filter &filter, int creation_result);

  TAO_Stub *create_stub_object (TAO::ObjectKey const &object_key,
                                char const *type_id,
                                CORBA::PolicyList *policy_list,
                                TAO_Acceptor_Filter *filter,
                                TAO_Acceptor_Registry &acceptor_registry);

  PortableServer::Servant get_servant_i ();

protected:
  void activate_object_with_id_i (PortableServer::ObjectId const &id,
                                  PortableServer::Servant p_servant,
                                  CORBA::Short priority,
                                  bool &wait_occurred_restart_call);

  virtual void remove_from_parent_i ();

  void deactivate_all_objects_i (CORBA::Boolean etherealize_objects);

  void deactivate_all_objects_i (CORBA::Boolean etherealize_objects,
                                 CORBA::Boolean wait_for_completion);

  void wait_for_completions (CORBA::Boolean wait_for_completion);

  CORBA::Object_ptr create_reference_i (char const *intf,
                                        CORBA::Short priority);

  CORBA::Object_ptr create_reference_with_id_i (
      PortableServer::ObjectId const &oid,
      char const *intf,
      CORBA::Short priority);

  PortableServer::Servant reference_to_servant_i (CORBA::Object_ptr reference);

  CORBA::Object_ptr servant_to_reference_i (PortableServer::Servant p_servant);

  PortableServer::Servant id_to_servant_i (PortableServer::ObjectId const &oid);

  /// Call the IORInterceptor::establish_components() method on all
  /// registered IORInterceptors.
  /**
   * This method calls IORInterceptor::establish_components() method
   * on all registered IORInterceptors, and
   * IORInterceptor::components_established() once the former is
   * completed.
   */
  void establish_components ();

  /// Call the IORInterceptor::components_established() method on all
  /// registered IORInterceptors.
  void components_established (PortableInterceptor::IORInfo_ptr info);

  void set_folded_name (TAO_Root_POA *parent);

  void set_id (TAO_Root_POA *parent);

  TAO::ObjectKey *create_object_key (PortableServer::ObjectId const &id);

  static int parse_key (TAO::ObjectKey const &key,
                        TAO_Object_Adapter::poa_name &poa_system_name,
                        PortableServer::ObjectId &system_id,
                        CORBA::Boolean &is_root,
                        CORBA::Boolean &is_persistent,
                        CORBA::Boolean &is_system_id,
                        TAO::Portable_Server::Temporary_Creation_Time &poa_creation_time);

protected:
  /// Accessor methods to ObjectReferenceTemplate
  PortableInterceptor::ObjectReferenceTemplate *
    get_adapter_template ();

  /// Accessor methods to ObjectReferenceTemplate, non locked version
  PortableInterceptor::ObjectReferenceTemplate *get_adapter_template_i ();

  /// Accessor methods to PortableInterceptor::ObjectReferenceFactory
  PortableInterceptor::ObjectReferenceFactory *get_obj_ref_factory ();

  /// Set the object reference factory
  void set_obj_ref_factory (
    PortableInterceptor::ObjectReferenceFactory *current_factory);

  TAO_Servant_Location locate_servant_i (PortableServer::ObjectId const &id,
                                         PortableServer::Servant &servant);

  PortableServer::Servant locate_servant_i (
      char const *operation,
      PortableServer::ObjectId const &id,
      TAO::Portable_Server::Servant_Upcall &servant_upcall,
      TAO::Portable_Server::POA_Current_Impl &poa_current_impl,
      bool &wait_occurred_restart_call);

public:
  /// @todo Temporarily for servant retention
  CORBA::Object_ptr
  invoke_key_to_object_helper_i (char const *repository_id,
                                 PortableServer::ObjectId const & id);
protected:
  /// Get the ORT adapter, in case there is no adapter yet, this method will
  /// try to create one and hold the POA lock
  TAO::ORT_Adapter *ORT_adapter ();

  /// Get the ORT adapter, in case there is no adapter yet, this method will
  /// try to create one but assumes the POA lock is already hold
  TAO::ORT_Adapter *ORT_adapter_i ();

  CORBA::Boolean persistent ();

  static char persistent_key_char ();

  static char transient_key_char ();

  static CORBA::ULong persistent_key_type_length ();

  static char system_id_key_char ();

  static char user_id_key_char ();

  static CORBA::ULong system_id_key_type_length ();

  virtual CORBA::Boolean root () const;

  virtual char root_key_type ();

  static char root_key_char ();

  static char non_root_key_char ();

  static CORBA::ULong root_key_type_length ();

  CORBA::ULong increment_outstanding_requests ();

  CORBA::ULong decrement_outstanding_requests ();

  String name_;

  /// Reference to the POAManager that this poa assicuates with.
  TAO_POA_Manager &poa_manager_;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  /// Reference to the POAManagerFactory that generate the POAManager.
  TAO_POAManager_Factory& poa_manager_factory_;
#endif

  IOP::TaggedComponentSeq tagged_component_;

  using Profile_Components = std::vector<std::pair<IOP::ProfileId, IOP::TaggedComponent>>;
  Profile_Components profile_components_;

  TAO_POA_Policy_Set policies_;

  TAO_Object_Adapter::poa_name folded_name_;

  TAO_Object_Adapter::poa_name_var system_name_;

  CORBA::OctetSeq id_;

  /// Adapter created and released through ort_adapter_factory_.
  TAO::ORT_Adapter *ort_adapter_ {};

  /// Borrowed from the ORB configuration; the configuration owns the factory.
  TAO::ORT_Adapter_Factory *ort_adapter_factory_ {};

  /// Adapter can be accepting, rejecting etc.
  PortableInterceptor::AdapterState adapter_state_;

  TAO::Portable_Server::Cached_Policies cached_policies_;

  /// Borrowed from the ACE dynamic service repository.
  TAO_Network_Priority_Hook *network_priority_hook_ {};

  TAO::Portable_Server::Active_Policy_Strategies active_policy_strategies_;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  PortableServer::AdapterActivator_var adapter_activator_;
#endif /* TAO_HAS_MINIMUM_POA == 0 !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO) */

  /// The child map holds a reference on each bound POA, released as the
  /// child is destroyed.
  using CHILDREN = ACE_Hash_Map_Manager_Ex<
        ACE_CString, TAO_Root_POA *,
        ACE_Hash<ACE_CString>,
        ACE_Equal_To<ACE_CString>,
        ACE_Null_Mutex
      >;

  CHILDREN children_;

  ACE_Lock &lock_;

  TAO_ORB_Core &orb_core_;

  /// Borrowed from the object adapter that owns this POA.
  TAO_Object_Adapter *object_adapter_;

  CORBA::Boolean cleanup_in_progress_ {};

  CORBA::ULong outstanding_requests_ {};

  TAO_SYNCH_CONDITION outstanding_requests_condition_;

  CORBA::Boolean wait_for_completion_pending_ {};

  CORBA::Boolean waiting_destruction_ {};

  TAO_SYNCH_CONDITION servant_deactivation_condition_;

#if (TAO_HAS_MINIMUM_POA == 0) && !defined (CORBA_E_COMPACT) && !defined (CORBA_E_MICRO)
  /// Borrowed from the ACE dynamic service repository.
  TAO_Acceptor_Filter_Factory * filter_factory_ {};
#endif

public:
    // @todo Temporarily for servant retention
  CORBA::ULong caller_key_to_object_ {};

  PortableServer::Servant servant_for_key_to_object_ {};

  struct Key_To_Object_Params
  {
    /// Borrowed arguments for the synchronous invoke_key_to_object path.
    /// The caller-owned values must remain valid until that call returns.
    PortableServer::ObjectId_var *system_id_ {};
    char const *type_id_ {};
    TAO_ServantBase *servant_ {};
    CORBA::Boolean collocated_ {};
    CORBA::Short priority_ {TAO_INVALID_PRIORITY};
    bool indirect_ {};

    void set (PortableServer::ObjectId_var &system_id,
              char const *type_id,
              TAO_ServantBase *servant,
              CORBA::Boolean collocated,
              CORBA::Short priority,
              bool indirect);
  };

  Key_To_Object_Params key_to_object_params_;
};

/**
 * @class TAO_POA_Static_Resources
 *
 * @brief The static (global) resoures of all POA's.
 *
 * This class is used by the POA to store the resources global to
 * all POA's.  All instance variables that would have been
 * declared "static" in TAO_Regular_POA, should be declared in this class
 * to avoid the "static initialization order fiasco" as described in
 * http://www.parashift.com/c++-faq-lite/ctors.html#faq-10.11.
 * Briefly, this is the problem that occurs if any static initializers
 * in any other code call into set static members of TAO_Regular_POA.
 * Since the order in which these initializers execute is unspecified,
 * uninitialized members can be accessed.
 */
class TAO_PortableServer_Export TAO_POA_Static_Resources
{
public:
  /// Return the singleton instance.
  static TAO_POA_Static_Resources* instance ();

  /// Cleanup the static singleton
  static void fini () ACE_GCC_DESTRUCTOR_ATTRIBUTE;

public:
  /**
   * Name of the factory object used to adapt function calls on the
   * PortableInterceptor interfaces ORT. The default value is
   * "ObjectReferenceTemplate_Adapter_Factory". If the ORT library is linked,
   * the corresponding accessor function
   * objectreferencefactory_adapter_factory_name() will be called to set
   * the value to "Concrete_ObjectReferenceTemplate_Adapter_Factory".
   */
  std::string ort_adapter_factory_name_;

  /**
   * Name of the service object for functions that make calls on
   * the Implementation Repository. The default value is "ImR_Client_Adapter".
   * If TAO_IMR_CLient is linked, imr_client_adapter_name() will be
   * called to set the value to "Concrete_ImR_Client_Adapter".
   */
  std::string imr_client_adapter_name_;
private:
  TAO_POA_Static_Resources ();

private:
  /// Lazily created singleton, explicitly deleted by fini().
  static TAO_POA_Static_Resources* instance_;

  /// Non-owning reference that forces singleton initialization at load time.
  static TAO_POA_Static_Resources* initialization_reference_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#if defined (__ACE_INLINE__)
# include "tao/PortableServer/Root_POA.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_ROOT_POA_H */
