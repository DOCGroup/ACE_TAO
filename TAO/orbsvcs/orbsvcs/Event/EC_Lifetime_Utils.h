// -*- C++ -*-

/**
 *  @file EC_Lifetime_Utils.h
 *
 *  @author Jody Hagins (jody@atdesk.com)
 *  @author Marina Spivak (marina@atdesk.com)
 *
 *  This file is a temporary place for general CORBA application
 *  utility classes.  These classes will be moved out from the EC
 *  library and into TAO or will be replaced by other TAO classes with
 *  similar functionality.
 */

#ifndef TAO_EC_LIFETIME_UTILS_H
#define TAO_EC_LIFETIME_UTILS_H
#include /**/ "ace/pre.h"

#include /**/ "orbsvcs/Event/event_serv_export.h"
#include "orbsvcs/RtecEventChannelAdminC.h"
#include "tao/PortableServer/PortableServer.h"
#include "tao/ORB.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_EC_Object_Deactivator
 *
 * @brief Utility for deactivating servants from POA.
 *
 * Maintains state necessary to deactivate a servant from POA.
 * Can be told to deactivate a servant explicitly or can do so
 * automagically, in its destructor.
 */
class TAO_RTEvent_Serv_Export TAO_EC_Object_Deactivator
{
public:
  /// Default constructor.  Deactivation info can be supplied later
  /// through set_values ().
  TAO_EC_Object_Deactivator ();

  /// Constructor.  Set @a id which will be deactivated from @ poa in
  /// the deactivator's destructor, unless deactivate () or
  /// disallow_deactivation () are invoked before the destruction.
  TAO_EC_Object_Deactivator (PortableServer::POA_ptr poa,
                             PortableServer::ObjectId const & id);

  /// Destructor.  Deactivates id_ from poa_ if those values have
  /// been set, and neither deactivate() nor disallow_deactivation()
  /// have been invoked.
  ~TAO_EC_Object_Deactivator ();

  TAO_EC_Object_Deactivator (TAO_EC_Object_Deactivator const &) = delete;
  TAO_EC_Object_Deactivator (TAO_EC_Object_Deactivator &&) = delete;
  TAO_EC_Object_Deactivator &operator= (TAO_EC_Object_Deactivator const &) = delete;
  TAO_EC_Object_Deactivator &operator= (TAO_EC_Object_Deactivator &&) = delete;

  /// Set @c id which will be deactivated from @c poa in
  /// the deactivator's destructor, unless deactivate () or
  /// disallow_deactivation () are invoked before the destruction.
  void set_values (PortableServer::POA_ptr poa,
                   PortableServer::ObjectId const & id);

  /// Take on the state of @a deactivator. @a deactivator loses its state.
  void set_values (TAO_EC_Object_Deactivator & deactivator);

  /// Explicitly enable deactivation to happen in destructor or when
  /// deactivate() is called.
  void allow_deactivation ();

  /// Explicitly disable deactivation from happening in destructor or
  /// when deactivate() is called.
  void disallow_deactivation ();

  /// Perform deactivation now if @c poa_ and @c id_ values have been set, and
  /// deactivation hasn't happened yet nor has it been explicitly
  /// disallowed.  CORBA exceptions occurring during deactivation are
  /// not propagated.   Deactivation will NOT happen in the destructor.
  void deactivate ();

  /// Accessor for the POA used in deactivation.
  PortableServer::POA_var poa () const;

private:
  /// POA from which the object will be deactivated.
  PortableServer::POA_var poa_;

  /// ObjectId of the object to be deactivated.
  PortableServer::ObjectId id_;

  /// Flag indicating whether deactivation will be attempted.
  /// The flag is set to false if @c poa_ and @c id_ haven't been set
  /// yet, or if deactivation already happened, or if
  /// disallow_deactivation () method is invoked.
  int deactivate_;
};

//***************************************************************************

/**
 * @class TAO_EC_Deactivated_Object
 *
 * @brief Object deactivation utility (mix-in) class.
 *
 * Maintains state necessary to deactivate object inheriting from this
 * class from POA.  The state can be set using set_deactivator()
 * method.  Then, the object can deactivate itself by doing
 * this->deactivator_.deactivate ()
 *
 * @note Deactivation does NOT happen automatically, and must be
 * explicitly initiated as described above.
 */
class TAO_RTEvent_Serv_Export TAO_EC_Deactivated_Object
{
public:
  /// Set deactivation state to that specified by the @a deactivator
  /// argument.
  void set_deactivator (TAO_EC_Object_Deactivator & deactivator);

protected:
  TAO_EC_Deactivated_Object ();
  ~TAO_EC_Deactivated_Object ();

  TAO_EC_Deactivated_Object (TAO_EC_Deactivated_Object const &) = delete;
  TAO_EC_Deactivated_Object (TAO_EC_Deactivated_Object &&) = delete;
  TAO_EC_Deactivated_Object &operator= (TAO_EC_Deactivated_Object const &) = delete;
  TAO_EC_Deactivated_Object &operator= (TAO_EC_Deactivated_Object &&) = delete;

  /// Utility for deactivating ourselves from POA.
  TAO_EC_Object_Deactivator deactivator_;
};

//***************************************************************************

/**
 * @class TAO_EC_ORB_Holder
 *
 * @brief Utility for automatically destroying the ORB.
 *
 * Holds a reference to an ORB, and calls destroy() on it in the
 * destructor.
 */
class TAO_RTEvent_Serv_Export TAO_EC_ORB_Holder
{
public:
  /// Constructor. No-op.
  TAO_EC_ORB_Holder ();

  /// Destructor.  If holding an ORB, destroy it.
  ~TAO_EC_ORB_Holder ();

  TAO_EC_ORB_Holder (TAO_EC_ORB_Holder const &) = delete;
  TAO_EC_ORB_Holder (TAO_EC_ORB_Holder &&) = delete;
  TAO_EC_ORB_Holder &operator= (TAO_EC_ORB_Holder const &) = delete;
  TAO_EC_ORB_Holder &operator= (TAO_EC_ORB_Holder &&) = delete;

  /// Set the ORB to be destroyed in destructor to @c orb_var.  If
  /// TAO_EC_ORB_Holder already held an orb prior to invocation of
  /// this method, that orb is NOT destroyed.
  void init (CORBA::ORB_var orb_var);

private:
  /// ORB to be destroyed.
  CORBA::ORB_var orb_;
};

//***************************************************************************

/**
 * @class TAO_EC_Event_Channel_Holder
 *
 * @brief Utility for automatically destroying the Event Channel.
 *
 * Holds a reference to an Event Channel, and calls destroy() on it in the
 * destructor.
 */
class TAO_RTEvent_Serv_Export TAO_EC_Event_Channel_Holder
{
public:
  /// Constructor. No-op.
  TAO_EC_Event_Channel_Holder ();

  /// Destructor.  If holding an Event Channel, destroy it.
  ~TAO_EC_Event_Channel_Holder ();

  TAO_EC_Event_Channel_Holder (TAO_EC_Event_Channel_Holder const &) = delete;
  TAO_EC_Event_Channel_Holder (TAO_EC_Event_Channel_Holder &&) = delete;
  TAO_EC_Event_Channel_Holder &operator= (TAO_EC_Event_Channel_Holder const &) = delete;
  TAO_EC_Event_Channel_Holder &operator= (TAO_EC_Event_Channel_Holder &&) = delete;

  /// Set the Event Channel to be destroyed in destructor to @a ec_var.  If
  /// TAO_EC_Event_Channel_Holder already held an Event Channel prior
  /// to invocation of this method, that Event Channel is NOT destroyed.
  void init (RtecEventChannelAdmin::EventChannel_var ec_var);

private:
  /// EC to be destroyed.
  RtecEventChannelAdmin::EventChannel_var ec_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "orbsvcs/Event/EC_Lifetime_Utils.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif /* TAO_EC_LIFETIME_UTILS_H */
