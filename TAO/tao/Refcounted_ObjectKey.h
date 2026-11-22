/**
 *  @file Refcounted_ObjectKey.h
 *  @author Balachandran Natarajan <bala@dre.vanderbilt.edu>
 */

#ifndef TAO_REFCOUNTED_OBJECTKEY_H
#define TAO_REFCOUNTED_OBJECTKEY_H

#include /**/ "ace/pre.h"

#include /**/ "tao/TAO_Export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/Object_KeyC.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  /**
   * @class Refcounted_ObjectKey
   *
   * @brief A wrapper class that ties together a refcount to an
   * ObjectKey.
   *
   * The refcount in this class is manipulated within the context of
   * the lock in the TAO::ObjectKey_Table. Manipulating the refcount
   * from anywhere else is strictly forbidden.
   */
  class TAO_Export Refcounted_ObjectKey
  {
  public:
    Refcounted_ObjectKey () = delete;
    Refcounted_ObjectKey (Refcounted_ObjectKey const &) = delete;
    Refcounted_ObjectKey &operator= (Refcounted_ObjectKey const &) = delete;
    Refcounted_ObjectKey (Refcounted_ObjectKey &&) = delete;
    Refcounted_ObjectKey &operator= (Refcounted_ObjectKey &&) = delete;
    Refcounted_ObjectKey (ObjectKey const &ref);

    /// Accessor for the underlying ObjectKey.
    ObjectKey const &object_key () const;

  protected:
    friend class ObjectKey_Table;

    ~Refcounted_ObjectKey ();

    /// Methods for incrementing refcount.
    void incr_refcount ();

    /// Methods for decrementing refcount. Return the refcount, used by the
    /// ObjectKey table.
    CORBA::ULong decr_refcount ();

  private:
    Refcounted_ObjectKey () = delete;
    Refcounted_ObjectKey (Refcounted_ObjectKey const &) = delete;
    Refcounted_ObjectKey &operator= (Refcounted_ObjectKey const &) = delete;
    Refcounted_ObjectKey (Refcounted_ObjectKey &&) = delete;
    Refcounted_ObjectKey &operator= (Refcounted_ObjectKey &&) = delete;

    /// The object key
    ObjectKey object_key_;

    /// The refcount on the object key..
    CORBA::ULong refcount_ {1};
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "tao/Refcounted_ObjectKey.inl"
#endif /* defined INLINE */

#include /**/ "ace/post.h"

#endif /*TAO_REFCOUNTED_OBJECTKEY_H*/
