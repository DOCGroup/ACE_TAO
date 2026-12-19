/**
 *  @file DSRT_Sched_Queue_T.h
 *  @author Venkita Subramonian (venkita@cs.wustl.edu)
 */

#ifndef DSRT_SCHED_QUEUE_T_H
#define DSRT_SCHED_QUEUE_T_H
#include /**/ "ace/pre.h"

#include "DSRT_Dispatch_Item_T.h"
#include "ace/RB_Tree.h"
#include "ace/Hash_Map_Manager_T.h"
#include "ace/Null_Mutex.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "Kokyu_dsrt.h"

namespace Kokyu
{
  /**
   * @class Sched_Ready_Queue
   *
   * @brief Orders schedulable items by eligibility and indexes them by GUID.
   *
   * The red-black tree stores dispatch items as keys so that items with
   * identical QoS descriptors can be ordered by insertion time.
   * @c More_Eligible_Comparator determines eligibility. For equal QoS,
   * the earlier insertion takes precedence. A hash map associates each
   * GUID with its tree node for lookup and removal.
   *
   * The tree uses a null mutex. Callers must serialize current_size()
   * and most_eligible() with modifications to the queue.
   */
  template <class DSRT_Scheduler_Traits,
            class More_Eligible_Comparator,
            class ACE_LOCK>
  class Sched_Ready_Queue
  {
    /// Extract the necessary types from the traits class
    using Guid_t = typename DSRT_Scheduler_Traits::Guid_t;

    using DSRT_QoSDescriptor_t = typename DSRT_Scheduler_Traits::QoSDescriptor_t;

  public:
    Sched_Ready_Queue () = default;
    Sched_Ready_Queue (Sched_Ready_Queue const &) = delete;
    Sched_Ready_Queue (Sched_Ready_Queue &&) = delete;
    Sched_Ready_Queue &operator= (Sched_Ready_Queue const &) = delete;
    Sched_Ready_Queue &operator= (Sched_Ready_Queue &&) = delete;

    /**
     * Given a guid, find an item in the priority queue.
     *
     * @param[in] guid Identifier of the item to find.
     * @param[out] found_item Receives a shared reference on success.
     * @retval 0 The item was found.
     * @retval -1 The GUID was absent or the queue lock could not be acquired.
     */
    int find(Guid_t guid,
             DSRT_Dispatch_Item_var<DSRT_Scheduler_Traits>&
             found_item);

    /**
     * Insert an item in the priority queue. If item with same guid is
     * already in the queue, the existing one is deleted and the new
     * one inserted. A deletion and insertion has to happen instead of
     * update since the rebalancing of the RB_Tree should take place.
     *
     * @param item <code> DSRT_Dispatch_Item </code> object containing guid and qos.
     *
     * @return -1 if insertion failed and 0 otherwise.
     */
    int insert(DSRT_Dispatch_Item<DSRT_Scheduler_Traits>* item);

    /**
     * Remove an item from the priority queue.
     *
     * @param[in] guid Identifier of the item to remove.
     *
     * @return -1 if removal failed and 0 otherwise.
     */
    int remove(Guid_t guid);

    /**
     * Returns current size of the priority queue.
     */
    int current_size ();

    /**
     * Get the most eligible item from the priority queue.
     *
     * @param[out] item Receives a shared reference to the first item on success.
     * @retval 0 The queue contains an item.
     * @retval -1 The queue is empty.
     */
    int most_eligible (DSRT_Dispatch_Item_var<DSRT_Scheduler_Traits>&
                       item);

    /**
     * change blocked_prio_ item to inactive_prio_
     */
    int change_prio (int old_prio, int new_prio, int policy);

    void dump();

  private:
    /**
     * @class Guid_Hash
     *
     * @brief Internal class to generate hash for guid.
     *
     * This acts just as a wrapper functor to the Hash functor passed
     * as part of the traits class <code> DSRT_Scheduler_Traits
     * </code>.
     *
     */
    class Guid_Hash
    {
    public:
      /// Returns hash value.
      u_long operator () (typename DSRT_Scheduler_Traits::Guid_t const &id)
      {
        typename DSRT_Scheduler_Traits::Guid_Hash guid_hash;
        return guid_hash(id);
      }
    };

    // RB_Tree related typedefs
    using Dispatch_Items_Priority_Queue =
      ACE_RB_Tree<DSRT_Dispatch_Item_var<DSRT_Scheduler_Traits>,
                  DSRT_Dispatch_Item_var<DSRT_Scheduler_Traits>,
                  More_Eligible_Comparator,
                  ACE_SYNCH_NULL_MUTEX>;

    using RB_Tree_Dispatch_Item_Node =
      ACE_RB_Tree_Node<DSRT_Dispatch_Item_var<DSRT_Scheduler_Traits>,
                       DSRT_Dispatch_Item_var<DSRT_Scheduler_Traits>>;

    using PRIO_QUEUE_ITERATOR = typename Dispatch_Items_Priority_Queue::ITERATOR;

    using PRIO_QUEUE_ENTRY = typename Dispatch_Items_Priority_Queue::ENTRY;

    // Hash map related typedefs
    using Dispatch_Items_Hash_Map =
      ACE_Hash_Map_Manager_Ex<Guid_t,
                              RB_Tree_Dispatch_Item_Node *,
                              Guid_Hash,
                              ACE_Equal_To<Guid_t>,
                              ACE_SYNCH_NULL_MUTEX>;

    using Dispatch_Items_Hash_Map_Iterator =
      ACE_Hash_Map_Iterator_Ex<Guid_t,
                               RB_Tree_Dispatch_Item_Node *,
                               Guid_Hash,
                               ACE_Equal_To<Guid_t>,
                               ACE_SYNCH_NULL_MUTEX>;

    using Dispatch_Items_Hash_Map_Entry = ACE_Hash_Map_Entry<Guid_t, RB_Tree_Dispatch_Item_Node *>;

    /**
     * Lock used to protect the state of the scheduler queue. A
     * separate lock is not used for the internal RB_Tree and hashmap.
     */
    ACE_LOCK lock_;

    /**
     * Hash table to maintain a second index into the list of
     * schedulable items. This is for efficient removal of items from
     * the RB_Tree based on guid. The guid is used as the key for the
     * hash map, whereas the qos value is used as the key for the
     * RB_Tree.
     */
    Dispatch_Items_Hash_Map dispatch_items_hash_map_;

    /**
     * RB_Tree implementation of priority queue of schedulable items.
     */
    Dispatch_Items_Priority_Queue dispatch_items_prio_queue_;
  };
}

#include "DSRT_Sched_Queue_T.cpp"

#include /**/ "ace/post.h"
#endif /* DSRT_SCHED_QUEUE_T_H */
