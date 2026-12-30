#if !defined (ACE_URL_PROPERTIES_C)
#define ACE_URL_PROPERTIES_C

#include "URL_Properties.h"

#if !defined (__ACE_INLINE__)
#include "URL_Properties.inl"
#endif /* __ACE_INLINE__ */

#include "URL_Array_Helper.h"
#include <memory>

size_t
ACE_WString_Helper::encode (void *buf, ACE_WString const &wstr)
{
  ACE_UINT16 *wptr = (ACE_UINT16 *) buf;
  size_t i;

  for (i= 0; i <= wstr.length (); i++)
    wptr[i] = htons (wstr[i]);

  return i * sizeof (ACE_UINT16);
}

size_t
ACE_WString_Helper::decode (void *buf)
{
  ACE_UINT16 *wptr = (ACE_UINT16 *) buf;
  size_t i;

  for (i = 0; wptr[i] != 0; i++)
    wptr[i] = ntohs (wptr[i]);

  return (i + 1) * sizeof (ACE_UINT16);
}

size_t
ACE_URL_Property::encode (void *buf) const
{
  size_t blen = ACE_WString_Helper::encode (buf, this->name_);
  blen += ACE_WString_Helper::encode ((void *) (static_cast<char *> (buf) + blen),
                                      this->value_);
  return blen;
}

size_t
ACE_URL_Property::decode (void *buf)
{
  char *cbuf = static_cast<char *> (buf);
  size_t len = ACE_WString_Helper::decode (buf);
  this->name ((ACE_UINT16 *) cbuf);

  cbuf += len;
  len += ACE_WString_Helper::decode (cbuf);
  this->value ((ACE_UINT16 *) cbuf);
  return len;
}

void
ACE_URL_Property::dump () const
{
  ACE_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));

  if (this->name_.length () > 0)
    ACE_DEBUG ((LM_DEBUG, "\n    name_:  \"%s\"\n",
                std::unique_ptr<char[]> (this->name_.char_rep ()).get ()));
  else
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n   name_:  \"\"\n")));
    }

  if (this->value_.length () > 0)
    ACE_DEBUG ((LM_DEBUG, "   value_:  \"%s\"\n",
                std::unique_ptr<char[]> (this->value_.char_rep ()).get ()));
  else
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("   value_:  \"\"\n")));
    }

  ACE_DEBUG ((LM_DEBUG, ACE_END_DUMP));
}

size_t
ACE_URL_Offer::size () const
{
  size_t sum = (this->url_.length () + 1) * sizeof (ACE_UINT16);
  sum += ::ace_array_size (this->prop_);
  return sum;
}

size_t
ACE_URL_Offer::encode (void *buf) const
{
  ACE_UINT32 *s_buf = (ACE_UINT32 *) buf;
  *s_buf = htonl (this->prop_.size ());

  size_t len = sizeof (ACE_UINT32);
  len += ACE_WString_Helper::encode ((void *) (static_cast<char *> (buf) + len),
                                     this->url_);

  len += ::ace_array_encode ((void *) (static_cast<char *> (buf) + len),
                             this->prop_);
  return len;
}

size_t
ACE_URL_Offer::decode (void *buf)
{
  size_t len = sizeof (ACE_UINT32);
  size_t const a_size = static_cast<size_t> (ntohl (*(ACE_UINT32 *) buf));
  len += ACE_WString_Helper::decode ((void *) (static_cast<char *> (buf) + len));
  this->url ((ACE_UINT16 *) (static_cast<char *> (buf) + len));

  ACE_URL_Property_Seq prop_seq (a_size);
  this->url_properties (prop_seq);

  len += ::ace_array_decode ((void *)(static_cast<char *> (buf) + len),
                             this->prop_);
  return len;
}

void
ACE_URL_Offer::dump () const
{
  ACE_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));

  if (this->url_.length () > 0)
    ACE_DEBUG ((LM_DEBUG, "\n url_:  \"%s\"\n",
                std::unique_ptr<char[]> (this->url_.char_rep ()).get ()));
  else
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("\n url_:  \"\"\n")));
    }

  for (size_t i = 0; i < this->prop_.size (); ++i)
    {
      this->prop_[i].dump ();
    }

  ACE_DEBUG ((LM_DEBUG, ACE_END_DUMP));
}

#endif /* ACE_URL_PROPERTIES_C */
