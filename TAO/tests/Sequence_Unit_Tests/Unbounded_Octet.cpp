/**
 * @file
 *
 * @brief Smoke test (basically just compile) the unbounded sequences
 *        for octets.
 *
 * @author Johnny Willemsen  <jwillemsen@remedy.nl>
 */
#include "tao/Basic_Types.h"
#include "tao/OctetSeqC.h"
#include "tao/CDR.h"
#include "tao/Profile.h"
#include "tao/ObjectKey_Table.h"
#include "tao/Unbounded_Octet_Sequence_T.h"
#include "ace/Log_Msg.h"

#include <utility>

using s_sequence = TAO::unbounded_value_sequence <CORBA::Octet>;

static bool rejects_invalid_opaque (TAO_OutputCDR const &encoded)
{
  TAO_InputCDR input (encoded);
  TAO_opaque value;
  value.length (1);
  value[0] = 42;
  return !(input >> value) && value.length () == 1 && value[0] == 42;
}

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  try
    {
      TAO_OutputCDR short_header;
      if (!short_header.write_octet (0) || !rejects_invalid_opaque (short_header))
        {
          ACE_ERROR_RETURN ((LM_ERROR, "Truncated opaque length field mishandled\n"), 1);
        }

      TAO_OutputCDR short_payload;
      if (!short_payload.write_ulong (2) || !short_payload.write_octet (1) || !rejects_invalid_opaque (short_payload))
        {
          ACE_ERROR_RETURN ((LM_ERROR, "Truncated opaque payload mishandled\n"), 1);
        }

#if (TAO_NO_COPY_OCTET_SEQUENCES == 1)
      TAO_opaque decoded;
      {
        ACE_Message_Block storage (16);
        CORBA::ULong const length = 2;
        if (storage.copy (reinterpret_cast<char const *> (&length), sizeof (length)) != 0
            || storage.copy ("AB!", 3) != 0)
          {
            return 1;
          }
        TAO_InputCDR input (storage.data_block (), ACE_Message_Block::DONT_DELETE,
                            size_t {}, storage.length (), ACE_CDR_BYTE_ORDER);
        CORBA::Octet trailer {};
        if (!(input >> decoded) || !input.read_octet (trailer) || trailer != '!')
          {
            ACE_ERROR_RETURN ((LM_ERROR, "Borrowed CDR decode failed\n"), 1);
          }
      }
      if (decoded.length () != 2 || decoded[0] != 'A' || decoded[1] != 'B')
        {
          ACE_ERROR_RETURN ((LM_ERROR, "Borrowed CDR payload mismatch\n"), 1);
        }
#endif
      TAO::Less_Than_ObjectKey less;
      TAO::ObjectKey empty_key;
      TAO::ObjectKey first_key;
      TAO::ObjectKey second_key;
      first_key.length (1);
      second_key.length (1);
      first_key[0] = 1;
      second_key[0] = 2;
      if (less (empty_key, empty_key)
          || !less (empty_key, first_key)
          || less (first_key, empty_key)
          || !less (first_key, second_key)
          || less (second_key, first_key)
          || less (first_key, first_key))
        {
          ACE_ERROR_RETURN ((LM_ERROR, "Object key ordering failed\n"), 1);
        }

      s_sequence a;
      s_sequence b(23);

      s_sequence c(32, 0, s_sequence::allocbuf(32), true);
      a = b;

      a.length(c.maximum());
      if (a.release())
      {
        b.length(a.length());
      }

      a[0] = 'a';
      b[0] = a[0];

      s_sequence const & d = a;
      try
        {
          c[0] = d[0];
#if defined (TAO_CHECKED_SEQUENCE_INDEXING) && (TAO_CHECKED_SEQUENCE_INDEXING == 1)
          return 1;
#endif
        }
      catch (const ::CORBA::BAD_PARAM &)
        {
          // c has length = 0, so there is an exception when we try
          // to access element above length.
        }

      b.replace(64, 0, s_sequence::allocbuf(64), true);

      CORBA::Octet const * x = d.get_buffer();
      if (x != nullptr)
      {
        s_sequence::freebuf(a.get_buffer(true));
      }
      x = b.get_buffer();

      if (d.length())
      {
        s_sequence::freebuf(s_sequence::allocbuf(64));
      }

      s_sequence const e(c);

      CORBA::OctetSeq idl_source (4);
      idl_source.length (2);
      idl_source[0] = 3;
      idl_source[1] = 7;
      CORBA::OctetSeq idl_copy (idl_source);
      if (idl_copy[0] != 3 || idl_copy[1] != 7)
      {
        return 1;
      }

      CORBA::OctetSeq idl_copy_assigned;
      idl_copy_assigned = idl_source;
      if (idl_copy_assigned[0] != 3 || idl_copy_assigned[1] != 7)
      {
        return 1;
      }

      CORBA::Octet * const idl_buffer = idl_source.get_buffer ();
      CORBA::OctetSeq idl_moved (std::move (idl_source));
      if (idl_moved.get_buffer () != idl_buffer
          || idl_moved[0] != 3
          || idl_moved[1] != 7)
      {
        return 1;
      }
      if (idl_source.maximum () != 0
          || idl_source.length () != 0
          || idl_source.release ())
      {
        return 1;
      }

      CORBA::OctetSeq idl_move_assigned (3);
      idl_move_assigned.length (1);
      idl_move_assigned[0] = 9;
      CORBA::Octet * const idl_move_buffer = idl_moved.get_buffer ();
      idl_move_assigned = std::move (idl_moved);
      if (idl_move_assigned.get_buffer () != idl_move_buffer
          || idl_move_assigned[0] != 3
          || idl_move_assigned[1] != 7)
      {
        return 1;
      }
      if (idl_moved.maximum () != 0
          || idl_moved.length () != 0
          || idl_moved.release ())
      {
        return 1;
      }

      CORBA::Octet external_buffer[] {5, 9};
      {
        CORBA::OctetSeq borrowed_source (2, 2, external_buffer, false);
        CORBA::OctetSeq borrowed_moved (std::move (borrowed_source));
        if (borrowed_moved.get_buffer () == external_buffer
            || !borrowed_moved.release ()
            || borrowed_moved[0] != 5
            || borrowed_moved[1] != 9
            || borrowed_source.get_buffer () != external_buffer
            || borrowed_source.length () != 2
            || borrowed_source.release ())
        {
          return 1;
        }
        external_buffer[0] = 1;
        if (borrowed_moved[0] != 5)
          {
            return 1;
          }

        external_buffer[0] = 5;
        CORBA::OctetSeq borrowed_move_assigned (1);
        borrowed_move_assigned.length (1);
        borrowed_move_assigned[0] = 3;
        borrowed_move_assigned = std::move (borrowed_source);
        if (borrowed_move_assigned.get_buffer () == external_buffer
            || !borrowed_move_assigned.release ()
            || borrowed_move_assigned[0] != 5
            || borrowed_move_assigned[1] != 9
            || borrowed_source.get_buffer () != external_buffer
            || borrowed_source.length () != 2
            || borrowed_source.release ())
          {
            return 1;
          }
        external_buffer[0] = 2;
        if (borrowed_move_assigned[0] != 5 || borrowed_source[0] != 2)
          {
            return 1;
          }
      }
      if (external_buffer[0] != 2 || external_buffer[1] != 9)
      {
        return 1;
      }
    }
  catch (const ::CORBA::Exception &)
    {
      ACE_ERROR ((LM_ERROR, "Caught unexpected exception\n"));
      return 1;
    }

  return 0;
}
