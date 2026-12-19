#include "ace/RMCast/Protocol.h"
#include "ace/Log_Msg.h"
#include "ace/OS_main.h"

namespace
{
  int clones {};
  int destructions {};

  class Derived_From : public ACE_RMCast::From
  {
  public:
    explicit Derived_From (ACE_RMCast::Address const &address)
      : ACE_RMCast::From (address)
    {
    }

    ~Derived_From () override
    {
      ++destructions;
    }

  private:
    Derived_From (Derived_From const &) = default;

    ACE_RMCast::Profile_ptr clone_ () override
    {
      ++clones;
      return ACE_RMCast::Profile_ptr (new Derived_From (*this));
    }
  };
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACE_RMCast::Data data (nullptr, 0, 4);
  ACE_RMCast::Data_ptr const empty_copy = data.clone ();
  if (data.buf () == nullptr || empty_copy.null () || empty_copy->buf () == nullptr ||
      empty_copy->buf () == data.buf () || empty_copy->size () != 0 || empty_copy->capacity () != 4)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Empty data profile lost its reserved storage\n")), 1);
    }

  data.buf ()[0] = 'a';
  data.size (1);
  ACE_RMCast::Data_ptr const data_copy = data.clone ();
  if (data_copy.null () || data_copy->size () != 1 || data_copy->capacity () != 4 ||
      data_copy->buf () == nullptr || data_copy->buf () == data.buf () || data_copy->buf ()[0] != 'a')
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Data profile clone lost its payload or capacity\n")), 1);
    }

  ACE_UINT32 const loopback {0x7f000001};
  ACE_RMCast::Address const address (1234, loopback);
  ACE_RMCast::NAK nak (address);
  nak.add (42);
  ACE_RMCast::NAK_ptr const nak_copy = nak.clone ();
  nak.add (43);
  if (nak_copy.null () || nak_copy->address () != address || nak_copy->count () != 1 ||
      nak_copy->serial_numbers ()[0] != 42)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("NAK clone lost its address or serial numbers\n")), 1);
    }

  ACE_RMCast::ostream encoded;
  ACE_RMCast::sstream measured;
  nak.serialize_body (encoded);
  nak.serialize_body (measured);
  ACE_RMCast::istream decoded (encoded);
  ACE_RMCast::Address const decoded_address = ACE_RMCast::decode_address (decoded);
  ACE_RMCast::u64 first {};
  ACE_RMCast::u64 second {};
  if (encoded.total_length () != measured.total_length () || decoded_address != address ||
      !(decoded >> first) || !(decoded >> second) || first != 42 || second != 43 || decoded.length () != 0)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Incorrect NAK encoding or encoded size\n")), 1);
    }

  Derived_From source (address);
  {
    ACE_RMCast::From_ptr copy = source.clone ();
    if (clones != 1 || copy.null () || copy->address () != address)
      {
        ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Typed profile clone failed\n")), 1);
      }

    ACE_RMCast::Profile_ptr const base (copy);
    copy.reset ();
    if (destructions != 0 || base.null () || base->id () != ACE_RMCast::From::id)
      {
        ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Profile clone ownership failed\n")), 1);
      }
  }
  if (destructions != 1)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Profile clone was not destroyed once\n")), 1);
    }
  {
    ACE_RMCast::Profile &profile = source;
    ACE_RMCast::Profile_ptr const copy = profile.clone ();
    if (clones != 2 || copy.null () || copy->id () != ACE_RMCast::From::id)
      {
        ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Base profile clone failed\n")), 1);
      }
  }
  if (destructions != 2)
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Base profile clone ownership failed\n")), 1);
    }
  return 0;
}
