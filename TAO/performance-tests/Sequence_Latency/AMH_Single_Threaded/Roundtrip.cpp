#include "Roundtrip.h"

Roundtrip::Roundtrip (CORBA::ORB_ptr orb)
  : orb_ (CORBA::ORB::_duplicate (orb))
{
}

void
Roundtrip::test_octet_method (
                Test::AMH_RoundtripResponseHandler_ptr _tao_rh,
                Test::octet_load const &,
                Test::Timestamp send_time)
{
  //ACE_DEBUG ((LM_DEBUG, "Test_Octet_Method called\n"));
  _tao_rh->test_octet_method (send_time);
  //ACE_DEBUG ((LM_DEBUG, "RH completed\n"));
}

void
Roundtrip::test_long_method (
                Test::AMH_RoundtripResponseHandler_ptr _tao_rh,
                Test::long_load const &,
                Test::Timestamp send_time)
{
  //ACE_DEBUG ((LM_DEBUG, "Test_Long_Method called\n"));
  _tao_rh->test_long_method (send_time);
  //ACE_DEBUG ((LM_DEBUG, "RH completed\n"));
}

void
Roundtrip::test_short_method (
                Test::AMH_RoundtripResponseHandler_ptr _tao_rh,
                Test::short_load const &,
                Test::Timestamp send_time)
{
  //ACE_DEBUG ((LM_DEBUG, "Test_Short_Method called\n"));
  _tao_rh->test_short_method (send_time);
  //ACE_DEBUG ((LM_DEBUG, "RH completed\n"));
}

void
Roundtrip::test_char_method (
                Test::AMH_RoundtripResponseHandler_ptr _tao_rh,
                Test::char_load const &,
                Test::Timestamp send_time)
{
  //ACE_DEBUG ((LM_DEBUG, "Test_Char_Method called\n"));
  _tao_rh->test_char_method (send_time);
  //ACE_DEBUG ((LM_DEBUG, "RH completed\n"));
}


void
Roundtrip::test_longlong_method (
                Test::AMH_RoundtripResponseHandler_ptr _tao_rh,
                Test::longlong_load const &,
                Test::Timestamp send_time)
{
  //ACE_DEBUG ((LM_DEBUG, "Test_Longlong_Method called\n"));
  _tao_rh->test_longlong_method (send_time);
  //ACE_DEBUG ((LM_DEBUG, "RH completed\n"));
}

void
Roundtrip::test_double_method (
                Test::AMH_RoundtripResponseHandler_ptr _tao_rh,
                Test::double_load const &,
                Test::Timestamp send_time)
{
  //ACE_DEBUG ((LM_DEBUG, "Test_Double_Method called\n"));
  _tao_rh->test_double_method (send_time);
  //ACE_DEBUG ((LM_DEBUG, "RH completed\n"));
}

void
Roundtrip::shutdown (
       Test::AMH_RoundtripResponseHandler_ptr _tao_rh)
{
  _tao_rh->shutdown ();
  this->orb_->shutdown (false);
}
