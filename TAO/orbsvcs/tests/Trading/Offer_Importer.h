#ifndef TAO_OFFER_IMPORTER
#define TAO_OFFER_IMPORTER

#include "TT_Info.h"
#include "ace/Task_T.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "orbsvcs/Trader/Trader_Utils.h"
#include "ttest_export.h"

/// Tests the Trading Service's Lookup interface.
class TAO_TTest_Export TAO_Offer_Importer
{
public:
  TAO_Offer_Importer (CosTrading::Lookup_ptr lookup_if,
                      CORBA::Boolean verbose = true);

  /// Send a set of queries to the bootstrapped trader.
  void perform_queries ();

  /// Send a query to a trader two graph edges from the bootstrapped trader.
  void perform_directed_queries ();
  // Direct a query to a trader two graph edges distant from the
  // bootstrapped-to trader.

private:
  /// Run queries using the supplied policies, which may name a starting trader.
  void perform_queries_with_policies (TAO_Policy_Creator const & policy_manager);

  /// Display query results.
  void display_results (CosTrading::OfferSeq const & offer_seq, CosTrading::OfferIterator_ptr offer_iterator) const;

  /// Whether to display the contents of each returned offer.
  CORBA::Boolean verbose_;

  /// Lookup interface used for the queries.
  CosTrading::Lookup_ptr lookup_;
};

#endif /* TAO_OFFER_IMPORTER */
