// -*- C++ -*-

//=============================================================================
/**
 *  @file    POA_Current_Impl.h
 *
 *  @author Irfan Pyarali
 */
//=============================================================================

#ifndef TAO_POA_CURRENT_IMPL_H
#define TAO_POA_CURRENT_IMPL_H

#include /**/ "ace/pre.h"

#include "tao/PortableServer/portableserver_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/PortableServer/PS_ForwardC.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

#ifndef TAO_POA_OBJECT_ID_BUF_SIZE
#define TAO_POA_OBJECT_ID_BUF_SIZE 512
#endif /* TAO_POA_OBJECT_ID_BUF_SIZE */

namespace TAO
{
  namespace Portable_Server
  {
    class Non_Servant_Upcall;
    class Servant_Upcall;
  }

  class ObjectKey;
}

class TAO_TSS_Resources;

namespace TAO
{
  namespace Portable_Server
  {
    /**
     * @class POA_Current_Impl
     *
     * @brief Implementation of the PortableServer::Current object.
     *
     * Objects of this class hold state information regarding the
     * current POA invocation.  Savvy readers will notice that this
     * contains substantially more methods than the POA spec shows;
     * they exist because the ORB either (a) needs them or (b) finds
     * them useful for implementing a more efficient ORB.
     * The intent is that instances of this class are held in
     * Thread-Specific Storage so that upcalls can get context
     * information regarding their invocation.  The POA itself must
     * insure that all @c set_* operations are performed in the
     * execution thread so that the proper @c TAO_POA_Current pointer
     * is obtained from TSS.
     */
    class TAO_PortableServer_Export POA_Current_Impl
    {
    public:
      friend class ::TAO_Root_POA;

      /// Return pointer to the invoking POA.  Raises the
      /// CORBA::NoContext exception.
      PortableServer::POA_ptr get_POA ();

      /**
       * Return pointer to the object id through which this was invoked.
       * This may be necessary in cases where a @c Servant is serving under
       * the guise of multiple object ids.
       */
      PortableServer::ObjectId *get_object_id ();

      /**
       * Returns a reference to the servant that hosts the object in whose
       * context it is called.
       */
      PortableServer::Servant get_servant ();

      /**
       * This operation returns a locally manufactured reference to the object
       * in the context of which it is called.
       */
      CORBA::Object_ptr get_reference ();

      /// Set the POA implementation.
      void poa (::TAO_Root_POA *);

      /// Get the POA implemantation
      ::TAO_Root_POA *poa () const;

      /// ORB Core for this current.
      TAO_ORB_Core &orb_core () const;

      /// Set the object ID.
      void object_id (const PortableServer::ObjectId &id);

      /// Get the object ID.
      const PortableServer::ObjectId &object_id () const;

      /// Just replace the object id smartly
      void replace_object_id (const PortableServer::ObjectId &system_id);

      /// Set the object key.
      void object_key (const TAO::ObjectKey &key);

      /// Get the object key.
      const TAO::ObjectKey &object_key () const;

      /// Set the servant for the current upcall.
      void servant (PortableServer::Servant servant);

      /// Get the servant for the current upcall.
      PortableServer::Servant servant () const;

      /// Set the priority for the current upcall.
      void priority (CORBA::Short priority);

      /// Get the priority for the current upcall.
      CORBA::Short priority () const;

      /// Convenience constructor combining construction & initialization.
      POA_Current_Impl ();

      /// Return the previous current implementation.
      POA_Current_Impl *previous () const;

      /// Teardown the current for this request.
      void teardown ();

      /// Setup the current.
      void setup (::TAO_Root_POA *impl, const TAO::ObjectKey &key);

    private:
      /// Copying and moving this current context is prohibited.
      POA_Current_Impl (POA_Current_Impl const &) = delete;
      POA_Current_Impl &operator= (POA_Current_Impl const &) = delete;
      POA_Current_Impl (POA_Current_Impl &&) = delete;
      POA_Current_Impl &operator= (POA_Current_Impl &&) = delete;

    protected:
      /// Non-owning POA pointer, kept alive for the duration of this upcall.
      ::TAO_Root_POA *poa_ {};

      /// In order to avoid memory allocations, we will populate
      /// the object id with this buffer.
      CORBA::Octet object_id_buf_[TAO_POA_OBJECT_ID_BUF_SIZE];

      /**
       * The object ID of the current context.  This is the user id and
       * not the id the goes into the IOR.  Note also that unlike the
       * @c object_key, this field is stored by value.
       */
      PortableServer::ObjectId object_id_;

      /// Non-owning object-key reference supplied for the current upcall.
      TAO::ObjectKey const *object_key_ {};

      /// The servant for the current upcall.
      PortableServer::Servant servant_ {};

      /// The priority for the current upcall.
      CORBA::Short priority_ {TAO_INVALID_PRIORITY};

      /// Non-owning link to the previous stack-scoped current context.
      POA_Current_Impl *previous_current_impl_ {};

      /// Is setup complete?
      bool setup_done_ {};

      /// Non-owning pointer to the thread-specific resources singleton.
      TAO_TSS_Resources *tss_resources_ {};
    };
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/PortableServer/POA_Current_Impl.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"

#endif /* TAO_POA_CURRENT_IMPL_H */
