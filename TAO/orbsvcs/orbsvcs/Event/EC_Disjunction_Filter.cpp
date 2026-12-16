#include "orbsvcs/Event/EC_Disjunction_Filter.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

TAO_EC_Disjunction_Filter::
    TAO_EC_Disjunction_Filter (TAO_EC_Filter* children[],
                               size_t n)
  :  children_ (children),
     n_ (n)
{
  ChildrenIterator end = this->end ();
  for (ChildrenIterator i = this->begin ();
       i != end;
       ++i)
    {
      this->adopt_child (*i);
    }
}

TAO_EC_Disjunction_Filter::~TAO_EC_Disjunction_Filter ()
{
  TAO_EC_Filter** end = this->children_ + this->n_;
  for (TAO_EC_Filter** i = this->children_;
       i != end;
       ++i)
    {
      delete *i;
      *i = nullptr;
    }
  delete[] this->children_;
  this->children_ = nullptr;
  this->n_ = 0;
}

TAO_EC_Filter::ChildrenIterator
TAO_EC_Disjunction_Filter::begin () const
{
  return this->children_;
}

TAO_EC_Filter::ChildrenIterator
TAO_EC_Disjunction_Filter::end () const
{
  return this->children_ + this->n_;
}

int
TAO_EC_Disjunction_Filter::size () const
{
  return static_cast<int> (this->n_);
}

int
TAO_EC_Disjunction_Filter::filter (RtecEventComm::EventSet const& event,
                                   TAO_EC_QOS_Info& qos_info)
{
  ChildrenIterator end = this->end ();
  for (ChildrenIterator i = this->begin ();
       i != end;
       ++i)
    {
      int n = (*i)->filter (event, qos_info);
      if (n != 0)
      {
        return n;
      }
    }
  return 0;
}

int
TAO_EC_Disjunction_Filter::filter_nocopy (RtecEventComm::EventSet& event,
                                   TAO_EC_QOS_Info& qos_info)
{
  ChildrenIterator end = this->end ();
  for (ChildrenIterator i = this->begin ();
       i != end;
       ++i)
    {
      int n = (*i)->filter (event, qos_info);
      if (n != 0)
      {
        return n;
      }
    }
  return 0;
}

void
TAO_EC_Disjunction_Filter::push (RtecEventComm::EventSet const& event,
                                 TAO_EC_QOS_Info& qos_info)
{
  if (this->parent () != nullptr)
  {
    this->parent ()->push (event, qos_info);
  }
}

void
TAO_EC_Disjunction_Filter::push_nocopy (RtecEventComm::EventSet& event,
                                 TAO_EC_QOS_Info& qos_info)
{
  if (this->parent () != nullptr)
  {
    this->parent ()->push_nocopy (event, qos_info);
  }
}

void
TAO_EC_Disjunction_Filter::clear ()
{
  ChildrenIterator end = this->end ();
  for (ChildrenIterator i = this->begin ();
       i != end;
       ++i)
    {
      (*i)->clear ();
    }
}

CORBA::ULong
TAO_EC_Disjunction_Filter::max_event_size () const
{
  CORBA::ULong n = 0;
  ChildrenIterator end = this->end ();
  for (ChildrenIterator i = this->begin ();
       i != end;
       ++i)
    {
      CORBA::ULong m = (*i)->max_event_size ();
      if (n < m)
      {
        n = m;
      }
    }
  return n;
}

int
TAO_EC_Disjunction_Filter::can_match (
      RtecEventComm::EventHeader const& header) const
{
  ChildrenIterator end = this->end ();
  for (ChildrenIterator i = this->begin ();
       i != end;
       ++i)
    {
      if ((*i)->can_match (header) != 0)
      {
        return 1;
      }
    }
  return 0;
}

int
TAO_EC_Disjunction_Filter::add_dependencies (
      RtecEventComm::EventHeader const&,
      TAO_EC_QOS_Info const &)
{
  return 0;
}

TAO_END_VERSIONED_NAMESPACE_DECL
