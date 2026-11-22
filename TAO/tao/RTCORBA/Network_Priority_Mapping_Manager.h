/**
 *  @file Network_Priority_Mapping_Manager.h
 *  @author Yamuna Krishnamurthy (yamuna@oomworks.com)
 */

#ifndef TAO_NETWORK_PRIORITY_MAPPING_MANAGER_H
#define TAO_NETWORK_PRIORITY_MAPPING_MANAGER_H
#include /**/ "ace/pre.h"

#include "tao/orbconf.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined (TAO_HAS_CORBA_MESSAGING) && TAO_HAS_CORBA_MESSAGING != 0

#include "tao/RTCORBA/rtcorba_export.h"
#include "tao/RTCORBA/Network_Priority_Mapping.h"
#include "tao/LocalObject.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_Network_Priority_Mapping_Manager;
class TAO_Network_Priority_Mapping_Manager_var;
using TAO_Network_Priority_Mapping_Manager_ptr = TAO_Network_Priority_Mapping_Manager *;

namespace RTCORBA
{
}
/**
 * @class TAO_Network_Priority_Mapping_Manager
 *
 * @brief Network_Priority_Mapping_Manager pseudo-objref.
 *
 * Allows setting of user-defined Network_Priority_Mapping at run-time.
 */
class TAO_RTCORBA_Export TAO_Network_Priority_Mapping_Manager :
  public virtual ::CORBA::LocalObject
{
public:
  TAO_Network_Priority_Mapping_Manager () = delete;
  TAO_Network_Priority_Mapping_Manager (TAO_Network_Priority_Mapping_Manager const &) = delete;
  TAO_Network_Priority_Mapping_Manager &operator= (TAO_Network_Priority_Mapping_Manager const &) = delete;
  TAO_Network_Priority_Mapping_Manager (TAO_Network_Priority_Mapping_Manager &&) = delete;
  TAO_Network_Priority_Mapping_Manager &operator= (TAO_Network_Priority_Mapping_Manager &&) = delete;
  explicit TAO_Network_Priority_Mapping_Manager (RTCORBA::NetworkPriorityMapping * mapping);

  ///
  void mapping (RTCORBA::NetworkPriorityMapping * mapping);

  ///
  RTCORBA::NetworkPriorityMapping *mapping ();

public:
  using _ptr_type = TAO_Network_Priority_Mapping_Manager_ptr;
  using _var_type = TAO_Network_Priority_Mapping_Manager_var;

  /// @name Static operations
  /// @{
  static TAO_Network_Priority_Mapping_Manager_ptr _duplicate (
      TAO_Network_Priority_Mapping_Manager_ptr obj);
  static TAO_Network_Priority_Mapping_Manager_ptr _narrow (
      CORBA::Object_ptr obj);

  static TAO_Network_Priority_Mapping_Manager_ptr _nil ()
    {
      return nullptr;
    }
  /// @}

  char const * _interface_repository_id () const override;

protected:
  /// Protected destructor to enforce proper memory management of this
  /// reference counted object.
  ~TAO_Network_Priority_Mapping_Manager () override;

private:
  TAO_Network_Priority_Mapping_Manager () = delete;
  TAO_Network_Priority_Mapping_Manager (TAO_Network_Priority_Mapping_Manager const &) = delete;
  TAO_Network_Priority_Mapping_Manager &operator= (
    TAO_Network_Priority_Mapping_Manager const &) = delete;
  TAO_Network_Priority_Mapping_Manager (TAO_Network_Priority_Mapping_Manager &&) = delete;
  TAO_Network_Priority_Mapping_Manager &operator= (
    TAO_Network_Priority_Mapping_Manager &&) = delete;

private:
  std::unique_ptr<TAO_Network_Priority_Mapping> mapping_;
};

class TAO_RTCORBA_Export TAO_Network_Priority_Mapping_Manager_var
  : private TAO_Base_var
{
public:
  TAO_Network_Priority_Mapping_Manager_var (TAO_Base_var const &rhs) = delete;
  TAO_Network_Priority_Mapping_Manager_var &operator= (TAO_Base_var const &rhs) = delete;
  TAO_Network_Priority_Mapping_Manager_var ();
  TAO_Network_Priority_Mapping_Manager_var (TAO_Network_Priority_Mapping_Manager_ptr);
  TAO_Network_Priority_Mapping_Manager_var (TAO_Network_Priority_Mapping_Manager_var const &); // copy constructor
  ~TAO_Network_Priority_Mapping_Manager_var ();

  TAO_Network_Priority_Mapping_Manager_var &operator= (TAO_Network_Priority_Mapping_Manager_ptr);
  TAO_Network_Priority_Mapping_Manager_var &operator= (TAO_Network_Priority_Mapping_Manager_var const &);
  TAO_Network_Priority_Mapping_Manager_ptr operator-> () const;

  /// in, inout, out, _retn
  operator TAO_Network_Priority_Mapping_Manager_ptr const &() const;
  operator TAO_Network_Priority_Mapping_Manager_ptr &();
  TAO_Network_Priority_Mapping_Manager_ptr in () const;
  TAO_Network_Priority_Mapping_Manager_ptr &inout ();
  TAO_Network_Priority_Mapping_Manager_ptr &out ();
  TAO_Network_Priority_Mapping_Manager_ptr _retn ();
  TAO_Network_Priority_Mapping_Manager_ptr ptr () const;

  /// Hooks used by template sequence and object manager classes for
  /// forward-declared interfaces.
  static TAO_Network_Priority_Mapping_Manager_ptr duplicate (TAO_Network_Priority_Mapping_Manager_ptr);
  static void release (TAO_Network_Priority_Mapping_Manager_ptr);
  static TAO_Network_Priority_Mapping_Manager_ptr nil ();
  static TAO_Network_Priority_Mapping_Manager_ptr narrow (CORBA::Object * );
  static CORBA::Object * upcast (void *);

private:
  TAO_Network_Priority_Mapping_Manager_ptr ptr_;
};

class TAO_RTCORBA_Export TAO_Network_Priority_Mapping_Manager_out
{
public:
  TAO_Network_Priority_Mapping_Manager_out (TAO_Network_Priority_Mapping_Manager_ptr &);
  TAO_Network_Priority_Mapping_Manager_out (TAO_Network_Priority_Mapping_Manager_var &);
  TAO_Network_Priority_Mapping_Manager_out (TAO_Network_Priority_Mapping_Manager_out const &);
  TAO_Network_Priority_Mapping_Manager_out &operator= (TAO_Network_Priority_Mapping_Manager_out const &);
  TAO_Network_Priority_Mapping_Manager_out &operator= (TAO_Network_Priority_Mapping_Manager_var const &);
  TAO_Network_Priority_Mapping_Manager_out &operator= (TAO_Network_Priority_Mapping_Manager_ptr);
  operator TAO_Network_Priority_Mapping_Manager_ptr &();
  TAO_Network_Priority_Mapping_Manager_ptr &ptr ();
  TAO_Network_Priority_Mapping_Manager_ptr operator-> ();

private:
  TAO_Network_Priority_Mapping_Manager_ptr &ptr_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "tao/RTCORBA/Network_Priority_Mapping_Manager.inl"
#endif /* __ACE_INLINE__ */

#endif /* TAO_HAS_CORBA_MESSAGING && TAO_HAS_CORBA_MESSAGING != 0 */

#include /**/ "ace/post.h"
#endif /* TAO_NETWORK_PRIORITY_MAPPING_MANAGER_H */
