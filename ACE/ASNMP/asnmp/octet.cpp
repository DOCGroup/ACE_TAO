/**
 *  @file octet.cpp
 *
 *  @brief Implements the SMI Octet datatype (RFC 1155)
 *  This class is fully contained and does not rely on or any other
 *  SNMP libraries. Ported to ACE by Michael MacFaden mrm@cisco.com
 *
 *  @author Peter E Mellquist
 */

/*===================================================================
  Copyright (c) 1996
  Hewlett-Packard Company

  ATTENTION: USE OF THIS SOFTWARE IS SUBJECT TO THE FOLLOWING TERMS.
  Permission to use, copy, modify, distribute and/or sell this software
  and/or its documentation is hereby granted without fee. User agrees
  to display the above copyright notice and this license notice in all
  copies of the software and any documentation of the software. User
  agrees to assume all liability for the use of the software; Hewlett-Packard
  makes no representations about the suitability of this software for any
  purpose. It is provided "AS-IS without warranty of any kind,either express
  or implied. User hereby grants a royalty-free license to any and all
  derivatives based upon this software code base.
=====================================================================*/

#include "asnmp/octet.h"    // include definition for octet class
#include "ace/OS_NS_ctype.h"
#include <cerrno>
#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <new>
#include <utility>

SmiUINT32 OctetStr::get_syntax()
{
  return sNMP_SYNTAX_OCTETS;
}

inline
void init_octet_smi(SmiVALUE& smi)
{
  smi.syntax = sNMP_SYNTAX_OCTETS;
  smi.value.string.ptr = nullptr;
  smi.value.string.len = 0;
}

inline
void reset_octet_smi(SmiVALUE& smi)
{
  delete [] smi.value.string.ptr;
  smi.value.string.ptr = nullptr;
  smi.value.string.len = 0;
}

inline
void copy_octet_smi (SmiVALUE &smi, SmiUINT32 size, void const *src, int &valid_flag)
{
  std::unique_ptr<SmiBYTE[]> new_data {new (std::nothrow) SmiBYTE[size]};
  if (!new_data)
    {
      reset_octet_smi (smi);
      valid_flag = 0;
      errno = ENOMEM;
      return;
    }

  std::memcpy (new_data.get (), src, size);
  delete [] smi.value.string.ptr;
  smi.value.string.ptr = new_data.release ();
  smi.value.string.len = size;
  valid_flag = 1;
}

OctetStr::OctetStr (char const *string, long size)
{
  init_octet_smi (smival);

  // check for null string
  if (!string)
  {
    return;
  }

  if (size == -1) // calc if no length given - assume c style string
    {
      size = static_cast<long> (std::strlen (string));
    }

  if (size < 0)
  {
    return;
  }

  copy_octet_smi (smival, static_cast<SmiUINT32> (size), string, validity);
}

// TODO: should return status since it can fail in so many places
void OctetStr::set_data (SmiBYTE const *string, long size)
{
  // invalid args, set octetStr to not valid
  if (!string || !size)
    {
      validity = 0;
      return;
    }

  // assume non-zero terminated string
  if (size == -1) // calc if no length given - assume c style string
    {
      size = static_cast<long> (std::strlen (reinterpret_cast<char const *> (string)));
    }

  if (size < 0)
    {
      validity = 0;
      return;
    }

  copy_octet_smi (smival, static_cast<SmiUINT32> (size), string, validity);
}

OctetStr::OctetStr (OctetStr const &octet)
  : SnmpSyntax (octet), validity (1)
{
  init_octet_smi (smival);
  // check for zero len case
  if (octet.smival.value.string.len == 0)
  {
    return;
  }

  // must be a valid object
  if (octet.validity == 0)
    {
      validity = 0;
      return;
    }

  // get the mem needed
  copy_octet_smi (smival, octet.smival.value.string.len,
                  octet.smival.value.string.ptr, validity);
}

OctetStr::OctetStr (OctetStr &&octet) noexcept
  : SnmpSyntax (octet),
    output_buffer (std::move (octet.output_buffer)),
    validity (std::exchange (octet.validity, 0))
{
  init_octet_smi (octet.smival);
}

OctetStr::~OctetStr ()
{
  reset_octet_smi (smival);
}

OctetStr &OctetStr::operator= (char const *string)
{
   size_t const nz = string != nullptr ? std::strlen (string) : 0;
   if (nz == 0)
   {
     reset_octet_smi (smival);
     validity = 1;
     return *this;
   }

   // get memory needed
   copy_octet_smi (smival, static_cast<SmiUINT32> (nz), string, validity);
   return *this;
}

OctetStr &OctetStr::operator= (OctetStr &&octet) noexcept
{
  if (this != std::addressof (octet))
    {
      reset_octet_smi (this->smival);
      this->smival = octet.smival;
      this->output_buffer = std::move (octet.output_buffer);
      this->validity = std::exchange (octet.validity, 0);
      init_octet_smi (octet.smival);
    }
  return *this;
}

OctetStr &OctetStr::operator= (OctetStr const &octet)
{
   // protect against assignment from self
   if (this == std::addressof (octet))
   {
     return *this;
   }

   // don't assign from invalid objs
   if (!octet.validity) {
     return *this;
   }

   if (!octet.smival.value.string.len) {
     reset_octet_smi (smival);
     validity = 1;
     return *this;
   }

   // get some memory
   copy_octet_smi (smival, octet.smival.value.string.len,
                   octet.smival.value.string.ptr, validity);
   return *this;                       // return self reference
}

bool operator== (OctetStr const &lhs, OctetStr const &rhs)
{
   if( lhs.left_comparison( rhs.smival.value.string.len, rhs)==0)
       {
         return true;
       }
   else
   {
     return false;
   }
}

bool operator!= (OctetStr const &lhs, OctetStr const &rhs)
{
   if( lhs.left_comparison( rhs.smival.value.string.len, rhs)!=0)
       {
         return true;
       }
   else
   {
     return false;
   }
}

bool operator< (OctetStr const &lhs, OctetStr const &rhs)
{
   if( lhs.left_comparison( rhs.smival.value.string.len, rhs)<0)
      {
        return true;
      }
   else
   {
     return false;
   }
}

bool operator<= (OctetStr const &lhs, OctetStr const &rhs)
{
   if(( lhs.left_comparison( rhs.smival.value.string.len, rhs)<0) ||
      ( lhs.left_comparison( rhs.smival.value.string.len, rhs)==0))
      {
        return true;
      }
   else
   {
     return false;
   }
}

bool operator> (OctetStr const &lhs, OctetStr const &rhs)
{
  if( lhs.left_comparison( rhs.smival.value.string.len, rhs)>0)
    {
      return true;
    }
  else
  {
    return false;
  }
}

bool operator>= (OctetStr const &lhs, OctetStr const &rhs)
{
  if(( lhs.left_comparison( rhs.smival.value.string.len, rhs)>0) ||
     ( lhs.left_comparison( rhs.smival.value.string.len, rhs)==0))
    {
      return true;
    }
  else
  {
    return false;
  }
}

bool operator== (OctetStr const &lhs, char const *rhs)
{
   OctetStr const to( rhs);
   if( lhs.left_comparison( to.smival.value.string.len,to)==0)
       {
         return true;
       }
   else
   {
     return false;
   }
}

bool operator!= (OctetStr const &lhs, char const *rhs)
{
   OctetStr const to( rhs);
   if ( lhs.left_comparison( to.smival.value.string.len,to)!=0)
       {
         return true;
       }
   else
   {
     return false;
   }
}

bool operator< (OctetStr const &lhs, char const *rhs)
{
   OctetStr const to( rhs);
   if ( lhs.left_comparison( to.smival.value.string.len,to)<0)
       {
         return true;
       }
   else
   {
     return false;
   }
}

bool operator<= (OctetStr const &lhs, char *rhs)
{
   OctetStr const to( rhs);
   if (( lhs.left_comparison( to.smival.value.string.len,to)<0) ||
       ( lhs.left_comparison( to.smival.value.string.len,to)==0))
      {
        return true;
      }
   else
   {
     return false;
   }
}

bool operator> (OctetStr const &lhs, char const *rhs)
{
   OctetStr const to( rhs);
   if ( lhs.left_comparison( to.smival.value.string.len,to)>0)
       {
         return true;
       }
   else
   {
     return false;
   }
}

bool operator>= (OctetStr const &lhs, char const *rhs)
{
   OctetStr const to( rhs);
   if (( lhs.left_comparison( to.smival.value.string.len,to)>0) ||
       ( lhs.left_comparison( to.smival.value.string.len,to)==0))
      {
        return true;
      }
   else
   {
     return false;
   }
}

OctetStr &OctetStr::operator+= (char const *a)
{
  return this->append (a, a ? std::strlen (a) : 0);
}

OctetStr &OctetStr::operator+= (OctetStr const &octetstr)
{
  return this->append (octetstr.data (), octetstr.validity ? octetstr.length () : 0);
}

OctetStr &OctetStr::operator+= (char c)
{
  return this->append (std::addressof (c), 1);
}

OctetStr &OctetStr::append (void const *bytes, size_t count)
{
  if (count == 0)
    {
      return *this;
    }

  size_t const old_length = this->length ();
  if (count > (std::numeric_limits<SmiUINT32>::max) () - old_length
      || count > (std::numeric_limits<size_t>::max) () - old_length)
    {
      errno = ENOMEM;
      return *this;
    }

  size_t const new_length = old_length + count;
  std::unique_ptr<SmiBYTE[]> data (new (std::nothrow) SmiBYTE[new_length]);
  if (!data)
    {
      errno = ENOMEM;
      return *this;
    }

  if (old_length != 0)
    {
      std::memcpy (data.get (), smival.value.string.ptr, old_length);
    }
  std::memcpy (data.get () + old_length, bytes, count);
  delete [] smival.value.string.ptr;
  smival.value.string.ptr = data.release ();
  smival.value.string.len = static_cast<SmiUINT32> (new_length);
  return *this;
}

int OctetStr::left_comparison (long n, OctetStr const &o) const
{
   long z {};
   long w {};

   // both are empty, they are equal
   if (( smival.value.string.len == 0) &&
           ( o.smival.value.string.len == 0))
   {
     return 0;  // equal
   }

   // self is empty and param has something
   if (( smival.value.string.len == 0) &&
           ( o.smival.value.string.len >0) &&
           (n>0))
   {
     return -1;
   }

   // self has something and param has nothing
   if (( smival.value.string.len > 0) &&
           ( o.smival.value.string.len ==0) &&
           (n>0))
   {
     return 1;
   }

   // special case
   if (( smival.value.string.len == 0) &&
           ( o.smival.value.string.len > 0) &&
           ( n == 0))
   {
     return 0;
   }

   // pick the Min of n, this and the param len
   // this is the maximum # to iterate a search
   w = smival.value.string.len < o.smival.value.string.len
           ? smival.value.string.len : o.smival.value.string.len;
   if (n<w)
   {
     w=n;
   }

   z = 0;
   while( z < w) {
          if ( smival.value.string.ptr[z] < o.smival.value.string.ptr[z])
          {
            return -1;                          // less than
          }
      if ( smival.value.string.ptr[z] > o.smival.value.string.ptr[z])
      {
        return 1;                           // greater than
      }
      ++z;
   }

   if (( z == 0) &&
           ( smival.value.string.len == 0) &&
           ( o.smival.value.string.len > 0))
   {
     return -1;
   }

   if (( z == 0) &&
           ( o.smival.value.string.len == 0) &&
           ( smival.value.string.len > 0))
   {
     return 1;
   }

   return 0;
}

size_t OctetStr::length () const
{
   return (size_t) smival.value.string.len;
}

SmiBYTE& OctetStr::operator[]( int position)
{
    return  smival.value.string.ptr[position];
}

SmiBYTE *OctetStr::data () const
{
   return smival.value.string.ptr;
}

int OctetStr::valid() const
{
   return validity;
}

SnmpSyntax *OctetStr::clone () const
{
  return new OctetStr (*this);
}

char const *OctetStr::to_string ()
{
  for ( unsigned long i=0; i < smival.value.string.len; ++i) {
    if (( smival.value.string.ptr[i] != '\r')&&
                ( smival.value.string.ptr[i] != '\n')&&
                (ACE_OS::ace_isprint((int) (smival.value.string.ptr[i]))==0))
        {
          return(to_string_hex());
        }
  }

  std::unique_ptr<char[]> new_buffer {new (std::nothrow) char[smival.value.string.len + 1]};
  if (!new_buffer)
    {
      errno = ENOMEM;
      return "";
    }
  if (smival.value.string.len)
  {
    std::memcpy (new_buffer.get (), smival.value.string.ptr, smival.value.string.len);
  }
  new_buffer[smival.value.string.len] = '\0';
  output_buffer = std::move (new_buffer);
  return output_buffer.get ();
}

SnmpSyntax &OctetStr::operator= (SnmpSyntax &val)
{
   // protect against assignment from self
   if (this == std::addressof (val))
   {
     return *this;
   }

  // blow away the old value
  validity=0;
  if (smival.value.string.ptr) {
      reset_octet_smi(smival);
  }
  smival.value.string.len = 0;
  if (val.valid()){
    switch (val.get_syntax()) {
      case sNMP_SYNTAX_OCTETS:
      case sNMP_SYNTAX_IPADDR:
        set_data (static_cast<OctetStr &> (val).smival.value.string.ptr,
                  static_cast<OctetStr &> (val).smival.value.string.len);
        break;
    }
  }
  return *this;
}

char const *OctetStr::to_string_hex ()
{
  constexpr size_t columns = 16;
  constexpr char digits[] = "0123456789ABCDEF";
#if defined (ACE_WIN32)
  constexpr char newline[] = "\r\n";
#else
  constexpr char newline[] = "\n";
#endif
  constexpr size_t row_size = 2 + columns * 3 + 3 + columns + sizeof (newline) - 1;
  size_t const length = this->length ();
  size_t const rows = length / columns + (length % columns != 0);
  if (rows > ((std::numeric_limits<size_t>::max) () - 1) / row_size)
    {
      errno = ENOMEM;
      return "";
    }

  std::unique_ptr<char[]> new_buffer (new (std::nothrow) char[rows * row_size + 1]);
  if (!new_buffer)
    {
      errno = ENOMEM;
      return "";
    }

  char *out = new_buffer.get ();
  for (size_t offset = 0; offset < length;)
    {
      size_t const count = (std::min) (columns, length - offset);
      out = std::fill_n (out, 2, ' ');
      char * const ascii = out + columns * 3 + 3;
      for (size_t i = 0; i < count; ++i)
        {
          SmiBYTE const byte = smival.value.string.ptr[offset + i];
          *out++ = digits[byte >> 4];
          *out++ = digits[byte & 0x0f];
          *out++ = ' ';
          ascii[i] = ACE_OS::ace_isprint (byte) ? static_cast<char> (byte) : '.';
        }
      std::fill (out, ascii, ' ');
      out = std::copy_n (newline, sizeof (newline) - 1, ascii + count);
      offset += count;
    }
  *out = '\0';

  output_buffer = std::move (new_buffer);
  return output_buffer.get ();
}
