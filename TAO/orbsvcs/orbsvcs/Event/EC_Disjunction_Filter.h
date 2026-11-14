/**
 *  @file EC_Disjunction_Filter.h
 *  @author Carlos O'Ryan (coryan@cs.wustl.edu)
 *
 * Based on previous work by Tim Harrison (harrison@cs.wustl.edu) and
 * other members of the DOC group. More details can be found in:
 *
 * http://doc.ece.uci.edu/~coryan/EC/index.html
 */

#ifndef TAO_EC_DISJUNCTION_FILTER_H
#define TAO_EC_DISJUNCTION_FILTER_H
#include /**/ "ace/pre.h"

#include "orbsvcs/Event/EC_Filter.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_EC_Disjunction_Filter
 *
 * @brief The disjunction filter.
 *
 * This filter has a set of children (fixed at creation time), if
 * any of the children accepts an event then it also does.
 *
 * <H2>Memory Management</H2>
 * It assumes ownership of the children.
 */
class TAO_RTEvent_Serv_Export TAO_EC_Disjunction_Filter : public TAO_EC_Filter
{
public:
  /// Constructor. It assumes ownership of both the array and the
  /// children.
  TAO_EC_Disjunction_Filter (TAO_EC_Filter* children[],
                             size_t n);

  ~TAO_EC_Disjunction_Filter () override;

  // = The TAO_EC_Filter methods, please check the documentation in
  // TAO_EC_Filter.
  ChildrenIterator begin () const override;
  ChildrenIterator end () const override;
  int size () const override;
  int filter (RtecEventComm::EventSet const &event,
              TAO_EC_QOS_Info& qos_info) override;
  int filter_nocopy (RtecEventComm::EventSet& event,
                     TAO_EC_QOS_Info& qos_info) override;
  void push (RtecEventComm::EventSet const &event,
             TAO_EC_QOS_Info& qos_info) override;
  void push_nocopy (RtecEventComm::EventSet& event,
                    TAO_EC_QOS_Info& qos_info) override;
  void clear () override;
  CORBA::ULong max_event_size () const override;
  int can_match (RtecEventComm::EventHeader const &header) const override;
  int add_dependencies (RtecEventComm::EventHeader const &header,
                        TAO_EC_QOS_Info const &qos_info) override;

private:
  TAO_EC_Disjunction_Filter (TAO_EC_Disjunction_Filter const &) = delete;
  TAO_EC_Disjunction_Filter (TAO_EC_Disjunction_Filter &&) = delete;
  TAO_EC_Disjunction_Filter& operator= (TAO_EC_Disjunction_Filter const &) = delete;
  TAO_EC_Disjunction_Filter& operator= (TAO_EC_Disjunction_Filter &&) = delete;
  /// Constructor. It assumes ownership of both the array and the
  /// children.
  TAO_EC_Disjunction_Filter (TAO_EC_Filter* children[],
                             size_t n);
  virtual ~TAO_EC_Disjunction_Filter () override;


  // = The TAO_EC_Filter methods, please check the documentation in
  // TAO_EC_Filter.
  virtual ChildrenIterator begin () const override;
  virtual ChildrenIterator end () const override;
  virtual int size () const override;
  virtual int filter (RtecEventComm::EventSet const& event,
                      TAO_EC_QOS_Info& qos_info) override;
  virtual int filter_nocopy (RtecEventComm::EventSet& event,
                             TAO_EC_QOS_Info& qos_info) override;
  virtual void push (RtecEventComm::EventSet const& event,
                     TAO_EC_QOS_Info& qos_info) override;
  virtual void push_nocopy (RtecEventComm::EventSet& event,
                            TAO_EC_QOS_Info& qos_info) override;
  virtual void clear () override;
  virtual CORBA::ULong max_event_size () const override;
  virtual int can_match (RtecEventComm::EventHeader const& header) const override;
  virtual int add_dependencies (RtecEventComm::EventHeader const& header,
                                TAO_EC_QOS_Info const &qos_info) override;

private:
  /// The children
  TAO_EC_Filter** children_;

  /// The number of children.
  size_t n_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* TAO_EC_DISJUNCTION_FILTER_H */
