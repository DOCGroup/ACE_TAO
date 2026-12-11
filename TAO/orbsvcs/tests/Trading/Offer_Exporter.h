#ifndef TAO_OFFER_EXPORTER_H
#define TAO_OFFER_EXPORTER_H

#include "TT_Info.h"
#include "Simple_Dynamic.h"
#include "ttest_export.h"

class TAO_TTest_Export TAO_Offer_Exporter
{
public:
  TAO_Offer_Exporter (CosTrading::Lookup_ptr lookup_if,
                      CORBA::Boolean verbose);

  ~TAO_Offer_Exporter ();

  void export_offers ();

  /// Export offers to all traders accessible from the bootstrapped trader.
  void export_offers_to_all ();

  /// Withdraw all exported offers.
  void withdraw_offers ();

  /// Describe all offers registered with the bootstrapped trader.
  void describe_offers ();

  /// Remove and change properties in each offer.
  void modify_offers ();

  /// Withdraw offers selected by a constraint string.
  void withdraw_offers_using_constraints ();

private:
  CosTrading::OfferIdSeq* grab_offerids ();

  void create_offers ();

  /// Export offers through the supplied Register interface.
  void export_to (CosTrading::Register_ptr reg);
  // Export the offers to the give Register interface.

  typedef ACE_Unbounded_Queue<TAO_Dynamic_Property*> DP_Queue;

  CORBA::Boolean verbose_;
  // True if the user wants verbose output.

  CosTrading::Register_var register_;
  CosTrading::Admin_var admin_;

  TT_Info::Printer printer_[NUM_OFFERS];
  TT_Info::Plotter plotter_[NUM_OFFERS];
  TT_Info::File_System fs_[NUM_OFFERS];

  /// Property sequences describing each service.
  CosTrading::PropertySeq props_plotters_[NUM_OFFERS];
  CosTrading::PropertySeq props_printers_[NUM_OFFERS];
  CosTrading::PropertySeq props_fs_[NUM_OFFERS];

  /// Dynamic properties reclaimed when this object is destroyed.
  DP_Queue clean_up_;
};

#endif /* TAO_OFFER_EXPORTER_H */
