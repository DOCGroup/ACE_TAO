// -*- C++ -*-

//=============================================================================
/**
 *  @file    Offer_Iterators_T.h
 *
 *  @author Marina Spivak <marina@cs.wustl.edu>
 *  @author Seth Widoff <sbw1@cs.wustl.edu>
 */
//=============================================================================


#ifndef TAO_REGISTER_OFFER_ITERATOR_H
#define TAO_REGISTER_OFFER_ITERATOR_H
#include /**/ "ace/pre.h"

#include "orbsvcs/Trader/Offer_Iterators.h"
#include "orbsvcs/Trader/Offer_Database.h"

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable:4250)
#endif /* _MSC_VER */


TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_Register_Offer_Iterator
 *
 * @brief An implementation of CosTrading::OfferIterator IDL interface
 * appropriate when trader has Register functionality.
 *
 * Stores ids of offers to be iterated over.  Before returning
 * an offer, checks if the offer is still there (since it may
 * have been removed by the Register).
 */
template <class MAP_LOCK_TYPE>
class TAO_Register_Offer_Iterator : public TAO_Offer_Iterator
{
public:
  /// Takes service type and trader reference in order to
  /// later locate offers using their ids.
  TAO_Register_Offer_Iterator (TAO_Offer_Database<MAP_LOCK_TYPE>& db,
                               TAO_Property_Filter const& pfilter);

  /// Destructor.
  ~TAO_Register_Offer_Iterator () override;

  /// Deposit at most n offers into the return sequence and return true,
  /// or return false if the iterator is done and no offers are returned.
  CORBA::Boolean next_n (CORBA::ULong n,
                         CosTrading::OfferSeq_out offers) override;

  /**
   * Throws CosTrading::UnknownMaxLeft since with the presence of
   * "Register" functionality, the iterator cannot guarantee that
   * the trader will have all the offers it has now when the time
   * to return them comes.
   */
  CORBA::ULong max_left () override;

  /// Add an offer the iterator should iterate over.
  void add_offer (CosTrading::OfferId id,
                  CosTrading::Offer const*) override;

private:
  TAO_Register_Offer_Iterator (TAO_Register_Offer_Iterator const&) = delete;
  TAO_Register_Offer_Iterator& operator= (TAO_Register_Offer_Iterator const&) = delete;
  TAO_Register_Offer_Iterator (TAO_Register_Offer_Iterator&&) = delete;
  TAO_Register_Offer_Iterator& operator= (TAO_Register_Offer_Iterator&&) = delete;

  /// A reference to the trader is needed for access to the map of offers.
  TAO_Offer_Database<MAP_LOCK_TYPE> &db_;

  /// Offer ids of offers to iterate over.
  TAO_String_Queue offer_ids_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#include "orbsvcs/Trader/Offer_Iterators_T.cpp"

#if defined(_MSC_VER)
#pragma warning(pop)
#endif /* _MSC_VER */

#include /**/ "ace/post.h"
#endif /* TAO_REGISTER_OFFER_ITERATOR_H */
