#include "ace/OS_Memory.h"
#include "ace/OS_NS_string.h"
#include "ACEXML/common/XML_Codecs.h"
#include <memory>

ACEXML_Char*
ACEXML_Base64::encode (ACEXML_Char const * input, size_t* output_len)
{
  if (!input)
    return 0;
  size_t const len = ACE_OS::strlen (input);

  ACE_Byte* buf = 0;
  ACE_NEW_RETURN (buf,
                  ACE_Byte[len],
                  0);
  std::unique_ptr<ACE_Byte[]> cleanup_buf (buf);

  for (size_t i = 0; i < len; ++i)
    {
      buf[i] = static_cast<ACE_Byte> (input[i]);
    }
  buf[len] = 0;

  size_t encode_len = 0;
  ACE_Byte* encodedBuf = ACE_Base64::encode (buf, len, &encode_len);

  if (!encodedBuf)
    return 0;

  ACEXML_Char *result {};
  ACE_NEW_RETURN (result,
                  ACEXML_Char[encode_len+1],
                  nullptr);

  for (size_t j = 0; j < encode_len; ++j)
    {
      result[j] = static_cast<ACEXML_Char> (encodedBuf[j]);
    }
  result[encode_len] = 0;

  *output_len = encode_len;
  delete[] encodedBuf;
  return result;
}

ACEXML_Char*
ACEXML_Base64::decode (ACEXML_Char const * input, size_t* output_len)
{
  if (!input)
    return 0;

  size_t const len = ACE_OS::strlen (input);

  ACE_Byte* buf = 0;

  ACE_NEW_RETURN (buf,
                  ACE_Byte[len],
                  0);

  std::unique_ptr<ACE_Byte[]> cleanup (buf);

  for (size_t i = 0; i < len; ++i)
    {
      buf[i] = static_cast<ACE_Byte> (input[i]);
    }

  buf[len] = 0;

  size_t decode_len = 0;

  ACE_Byte* decodedBuf = ACE_Base64::decode (buf, &decode_len);

  if (!decodedBuf)
    return 0;

  ACEXML_Char *result {};

  ACE_NEW_RETURN (result,
                  ACEXML_Char[decode_len+1],
                  nullptr);

  for (size_t j = 0; j < decode_len; ++j)
    {
      result[j] = static_cast<ACEXML_Char> (decodedBuf[j]);
    }

  result[decode_len] = 0;

  *output_len = decode_len;
  delete[] decodedBuf;

  return result;
}

