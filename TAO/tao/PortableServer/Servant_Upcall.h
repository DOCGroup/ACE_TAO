/**
 *  @file Servant_Upcall.h
 *  @author Irfan Pyarali
 */
#ifndef TAO_SERVANT_UPCALL_H
#define TAO_SERVANT_UPCALL_H

#include /**/ "ace/pre.h"

#include "tao/PortableServer/portableserver_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/PortableServer/POA_Current_Impl.h"

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

// Forward declaration
class TAO_Root_POA;
class TAO_ServerRequest;
class TAO_Object_Adapter;
class TAO_RT_Collocation_Resolver;
struct TAO_Active_Object_Map_Entry;

namespace CORBA
{
  class Object;
  using Object_ptr = Object *;
  using Object_var = TAO_Pseudo_Var_T<Object>;
  using Object_out = TAO_Pseudo_Out_T<Object>;
}

namespace TAO
{
  namespace Portable_Server
  {
    /**
     * @class Servant_Upcall
     *
     * @brief This class finds out the POA and the servant to perform an
     * upcall.  It can only be instantiated without the object
     * adapter's lock held. For each upcall a new instance of this
     * class is created.
     */
    class TAO_PortableServer_Export Servant_Upcall
    {
    public:
      Servant_Upcall &operator= (Servant_Upcall const &) = delete;
      Servant_Upcall &operator= (Servant_Upcall &&) = delete;
      Servant_Upcall (Servant_Upcall &&) = delete;
      Servant_Upcall (Servant_Upcall const &) = delete;
      friend class ::TAO_RT_Collocation_Resolver;

      /**
       * @class Pre_Invoke_State
       *
       * @brief This struct keeps track of state related to pre- and
       * post-invoke operations.
       */
      class Pre_Invoke_State
      {
      public:
        Pre_Invoke_State ();

        enum State
        {
          NO_ACTION_REQUIRED,
          PRIORITY_RESET_REQUIRED
        };

        /// Indicates whether the priority of the thread needs to be
        /// reset back to its original value.
        State state_ {NO_ACTION_REQUIRED};

        /// Original native priority of the thread.
        CORBA::Short original_native_priority_ {};

        /// Original CORBA priority of the thread.
        CORBA::Short original_CORBA_priority_ {};
      };

      explicit Servant_Upcall (TAO_ORB_Core *orb_core);
      ~Servant_Upcall ();

      /// Locate POA and servant.
      int prepare_for_upcall (TAO::ObjectKey const &key,
                              char const *operation,
                              CORBA::Object_out forward_to);

      /// Helper.
      int prepare_for_upcall_i (TAO::ObjectKey const &key,
                                char const *operation,
                                CORBA::Object_out forward_to,
                                bool &wait_occurred_restart_call);

      /// Run pre_invoke for a remote request.
      void pre_invoke_remote_request (TAO_ServerRequest &req);

      /// Run pre_invoke for a collocated request.
      void pre_invoke_collocated_request ();

      /// Run post_invoke for a request.
      void post_invoke ();

      /// Locate POA.
      ::TAO_Root_POA *lookup_POA (TAO::ObjectKey const &key);

      /// POA accessor.
      ::TAO_Root_POA &poa () const;

      /// Object Adapter accessor.
      TAO_Object_Adapter &object_adapter () const;

      /// System ID accessor.
      PortableServer::ObjectId const &id () const;

      /// User ID accessors.  This is the same value returned by
      /// PortableServer::Current::get_object_id().
      void user_id (PortableServer::ObjectId const *);
      PortableServer::ObjectId const &user_id () const;

      /// Servant accessor.
      PortableServer::Servant servant () const;

  #if (TAO_HAS_MINIMUM_POA == 0)

      /// Get the Servant Locator's cookie
      void* locator_cookie () const;

      /// Set the Servant Locator's cookie
      void locator_cookie (void* cookie);

      /// Get the operation name.
      char const *operation () const;

      /// Set the operation name.
      void operation (char const *);

  #endif /* TAO_HAS_MINIMUM_POA == 0 */

      /// Set the active_object_map_entry.
      void active_object_map_entry (TAO_Active_Object_Map_Entry *entry);

      /// Get the active_object_map_entry.
      TAO_Active_Object_Map_Entry *active_object_map_entry () const;

      /// Get the priority for the current upcall.
      CORBA::Short priority () const;

      enum State
      {
        INITIAL_STAGE,
        OBJECT_ADAPTER_LOCK_ACQUIRED,
        POA_CURRENT_SETUP,
        OBJECT_ADAPTER_LOCK_RELEASED,
        SERVANT_LOCK_ACQUIRED
      };

      /// Get the state.
      State state () const;

      /// Set the state.
      void state (State);

      /// Increment the refcount
      void increment_servant_refcount ();

    protected:
      void post_invoke_servant_cleanup ();
      void single_threaded_poa_setup ();
      void single_threaded_poa_cleanup ();
      void servant_cleanup ();
      void poa_cleanup ();

      /// Clean-up / reset state of this Servant_Upcall object.
      void upcall_cleanup ();

    protected:
      /// Non-owning adapter pointer obtained from the ORB core.
      TAO_Object_Adapter *object_adapter_ {};

      /// Non-owning POA pointer resolved for the duration of this upcall.
      ::TAO_Root_POA *poa_ {};

      /// Borrowed servant selected for this upcall; request processing manages
      /// its lifetime.
      PortableServer::Servant servant_ {};

      State state_ {INITIAL_STAGE};

      CORBA::Octet system_id_buf_[TAO_POA_OBJECT_ID_BUF_SIZE];
      PortableServer::ObjectId system_id_;

      /// Non-owning object-ID pointer supplied by the request-processing path.
      PortableServer::ObjectId const *user_id_ {};

      POA_Current_Impl current_context_;

  #if (TAO_HAS_MINIMUM_POA == 0)

      /// Borrowed Servant Locator cookie passed back to postinvoke.
      void *cookie_ {};

      /// Non-owning operation-name string supplied for this upcall.
      char const *operation_ {};

  #endif /* TAO_HAS_MINIMUM_POA == 0 */

      /// Non-owning pointer to the active-map entry corresponding to this
      /// servant; the active object map controls its lifetime.
      TAO_Active_Object_Map_Entry *active_object_map_entry_ {};

      /// Preinvoke data for the upcall.
      Pre_Invoke_State pre_invoke_state_;
    };
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#if defined (__ACE_INLINE__)
# include "tao/PortableServer/Servant_Upcall.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_SERVANT_UPCALL_H */
