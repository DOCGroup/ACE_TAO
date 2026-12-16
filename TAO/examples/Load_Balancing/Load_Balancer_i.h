/**
 *  @file Load_Balancer_i.h
 *  @brief Defines classes that implement interfaces in Load_Balancer.idl
 *  @author Marina Spivak <marina@cs.wustl.edu>
 */

#ifndef LOAD_BALANCER_I_H_
#define LOAD_BALANCER_I_H_

#include "Load_BalancerS.h"
#include "ace/Hash_Map_Manager.h"
#include "ace/SString.h"
#include "ace/Synch.h"
#include "ace/Containers.h"
#include "ace/Null_Mutex.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

/**
 * @brief Implements the Load_Balancer::Object_Group_Factory IDL interface.
 *
 * The factory uses two hash maps to associate group IDs with the object
 * groups it creates. One holds random-selection groups and the other holds
 * round-robin groups.
 */
class  Object_Group_Factory_i :
  public virtual POA_Load_Balancer::Object_Group_Factory
{
public:
  /// Constructor.
  Object_Group_Factory_i ();

  /// Destructor.
  ~Object_Group_Factory_i () override;

  Object_Group_Factory_i (Object_Group_Factory_i const &) = delete;
  Object_Group_Factory_i (Object_Group_Factory_i &&) = delete;
  Object_Group_Factory_i &operator= (Object_Group_Factory_i const &) = delete;
  Object_Group_Factory_i &operator= (Object_Group_Factory_i &&) = delete;

  // = Load_Balancer::Object_Group_Factory idl methods.

  /**
   * Creates an @c Object_Group that resolves requests for arbitrary
   * members in round robin order.  If an @c Object_Group, of any
   * type, with Group_ID @c id has already been created by this
   * factory, and hasn't been destroyed, a @c duplicate_group
   * exception is thrown.
   */
  Load_Balancer::Object_Group_ptr make_round_robin (char const * id) override;

  /**
   * Creates an @c Object_Group that resolves requests for arbitrary
   * members in random order.  If an @c Object_Group, of any
   * type, with Group_ID @c id has already been created by this
   * factory, and hasn't been destroyed, a @c duplicate_group
   * exception is thrown.
   */
  Load_Balancer::Object_Group_ptr make_random (char const * id) override;

  /**
   * Locates and returns an @c Object_Group by its @c Group_ID.   If
   * no @c Object_Group has @c Group_ID of @c id, throw a
   * @c no_such_group exception.
   */
  Load_Balancer::Object_Group_ptr resolve (char const * id) override;

  /**
   * Lists all round robin @c Object_Group instances created
   * by this factory, and haven't been destroyed yet, i.e., return
   * a sequence of @c Group_ID values of all existing round robin
   * @c Object_Group instances created by this factory.
   */
  Load_Balancer::Group_List * round_robin_groups () override;

  /**
   * Lists all random @c Object_Group instances created
   * by this factory, and haven't been destroyed yet, i.e., return
   * a sequence of @c Group_ID values of all existing random
   * @c Object_Group instances created by this factory.
   */
  Load_Balancer::Group_List * random_groups () override;

  // = Implementation detail methods.

  /**
   * This method is invoked by an @c Object_Group with group id @c id when it
   * is being destroyed.  The method removes entry corresponding to
   * group @c id from @c random_groups_ if @c random is true or from
   * @c rr_groups_ if @c random is false.  This recycles @c id, allowing it
   * to be used for new @c Object_Group, and prevents the destroyed
   * group from being included in lists returned from @c random_groups
   * and @c round_robin_groups methods.
   */
  void remove_group (const ACE_CString &id, int random);

private:
  // = Helper methods.

  /**
   * This function factors out common code in @c make_round_robin and
   * @c make_random.  Creates a random @c Object_Group if @c random parameter is
   * set to true and round robin @c Object_Group if it is false.
   */
  Load_Balancer::Object_Group_ptr make_group (int random,
                                              char const * id);

  /**
   * This function factors out common code in @c random_groups and
   * @c round_robin_groups.  Returns a sequence of its random
   * groups if @c random parameter is set to true and a sequence of its
   * round robin groups if it is false.
   */
  Load_Balancer::Group_List * list_groups (int random);

  /// Typedef for ease of use: hash map associating group ids to
  /// <Object_Group> references.
  using HASH_MAP = ACE_Hash_Map_Manager<ACE_CString, Load_Balancer::Object_Group_var, ACE_Null_Mutex>;

  /// Map containing all random @c Object_Group instances created by this factory.
  HASH_MAP random_groups_;

  /// Map containing all round robin @c Object_Group instances created by this factory.
  HASH_MAP rr_groups_;
};

/**
 * Partially implements the Load_Balancer::Object_Group interface.
 *
 * resolve() is the only abstract method. Subclasses define it to implement
 * a load-balancing policy; other methods can be overridden as needed. This
 * class factors out code shared by Object_Group implementations with
 * different policies.
 */
class Object_Group_i : public virtual POA_Load_Balancer::Object_Group

{
public:
  /// Constructor.
  Object_Group_i (char const * id,
                  Object_Group_Factory_i * my_factory);

  /// Destructor.
  ~Object_Group_i () override;

  Object_Group_i (Object_Group_i const &) = delete;
  Object_Group_i (Object_Group_i &&) = delete;
  Object_Group_i &operator= (Object_Group_i const &) = delete;
  Object_Group_i &operator= (Object_Group_i &&) = delete;

  // = Load_Balancer::Object_Group idl methods.

  /// Get group's id.
  char * id () override;

  /**
   * Adds a new @c member to the @c Object_Group.  Note that each
   * @c Member_ID in an @c Object_Group must be unique.  If the
   * group already contains a member with the same @c Member_ID, a
   * @c duplicate_member exceptions is thrown.
   */
  void bind (Load_Balancer::Member const & member) override;

  /**
   * Removes a member with the specified @c Member_ID from the
   * @c Object_Group.  If none of the group's members have a
   * Member_ID of @c id, @c no_such_member exception is thrown.
   */
  void unbind (char const * id) override;

  /**
   * Returns a member object from this @c Object_Group in accordance with
   * load balancing policy it implements, i.e., ``random'' or
   * ``round robin.''  If the group contains no members, @c no_such_member
   * exception is thrown.
   */
  CORBA::Object_ptr resolve () override = 0;

  /**
   * Returns an object with the specified @c Member_ID.  If this
   * @c Object_Group contains no members with the specified
   * @c Member_ID, @c no_such_member exception is thrown.
   */
  CORBA::Object_ptr resolve_with_id (char const * id) override;

  /// Return a sequence of @c Member_ID values for all members.
  Load_Balancer::Member_ID_List * members () override;

  /**
   * Cleanup the resources associated with this @c Object_Group.
   * Subsequent calls to this @c Object_Group should fail, and its
   * @c id should become available.  @c Object_Group_Factory
   * should no longer list this @c Object_Group.
   */
  void destroy () override;

protected:
  /// Typedefs for ease of use.
  using LIST = ACE_DLList<ACE_CString>;
  using ITERATOR = ACE_DLList_Iterator<ACE_CString>;
  using HASH_MAP = ACE_Hash_Map_Manager<ACE_CString, CORBA::Object_var, ACE_Null_Mutex>;

  /// List of ids of all the members of this group.
  LIST member_id_list_;

  /// Mapping of member_id to obj for all the members of this group.
  HASH_MAP members_;

  // Note, we store information redundantly in this implementation,
  // i.e., both <member_id_list_> and <members_> store member ids.
  // However, this redundancy eases/speeds up the implementation of
  // certain operations.  <member_id_list_> is useful for implementing
  // variations of <resolve> method to implement different policies.
  // <members_> is useful for doing id-based look-up.

  /// This group's id.
  ACE_CString id_;

  /**
   * Pointer to the @c Object_Group_Factory servant, which created this
   * @c Object_Group servant.  We need this pointer to be able to
   * notify the factory when this @c Object_Group is destroyed.  Upon
   * notification, the factory can update its records and release
   * resources as necessary.
   */
  Object_Group_Factory_i *my_factory_;
};

/**
 * @class Random_Object_Group
 *
 * @brief This class implements @c Object_Group idl interface with the
 * random policy for @c resolve.
 */
class Random_Object_Group : public Object_Group_i
{
public:
  /// Constructor.
  Random_Object_Group (char const *id,
                       Object_Group_Factory_i *my_factory);

  /// Destructor.
  ~Random_Object_Group () override;

  Random_Object_Group (Random_Object_Group const &) = delete;
  Random_Object_Group (Random_Object_Group &&) = delete;
  Random_Object_Group &operator= (Random_Object_Group const &) = delete;
  Random_Object_Group &operator= (Random_Object_Group &&) = delete;

  /// Returns a member object from this @c Object_Group in accordance with
  /// the "random" load balancing policy.
  CORBA::Object_ptr resolve () override;

  /**
   * Cleanup the resources associated with this @c Object_Group.
   * Subsequent calls to this @c Object_Group should fail, and its
   * @c id should become available.  @c Object_Group_Factory
   * should no longer list this @c Object_Group.
   */
  void destroy () override;
};

/**
 * @class RR_Object_Group:
 *
 * @brief This class implements @c Object_Group idl interface with the
 * round robin policy for @c resolve.
 */
class RR_Object_Group: public Object_Group_i
{
public:
  /// Constructor.
  RR_Object_Group (char const *id,
                   Object_Group_Factory_i *my_factory);

  /// Destructor.
  ~RR_Object_Group () override;

  RR_Object_Group (RR_Object_Group const &) = delete;
  RR_Object_Group (RR_Object_Group &&) = delete;
  RR_Object_Group &operator= (RR_Object_Group const &) = delete;
  RR_Object_Group &operator= (RR_Object_Group &&) = delete;

  /**
   * We need to override the implementation of @c unbind from
   * Object_Group_i to make sure @c resolve
   * works correctly.
   */
  void unbind (char const * id) override;

  /// Returns a member object from this @c Object_Group in accordance with
  /// the "round robin" load balancing policy.
  CORBA::Object_ptr resolve () override;

  /**
   * Cleanup the resources associated with this @c Object_Group.
   * Subsequent calls to this @c Object_Group should fail, and its
   * @c id should become available.  @c Object_Group_Factory
   * should no longer list this @c Object_Group.
   */
  void destroy () override;

private:
  /// Index into the Object_Group_i::member_id_list_: keeps track of
  /// the member_id to return on the next invocation of <resolve>.
  size_t next_;
};

#endif /* LOAD_BALANCER_I_H_  */
