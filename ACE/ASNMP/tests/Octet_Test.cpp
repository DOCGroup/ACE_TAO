/**
 *  @file Octet_Test.cpp
 *
 *  @brief Test all the member functions of the OCTET class. An Object
 *  representing an ASN.1 Integer64 SMI OCTET STRING SYNTAX.
 *
 *  @author Michael R. MacFaden <mrm@cisco.com>
 */

/*-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
Copyright 1997 Cisco Systems, Inc.

Permission to use, copy, modify, and distribute this software for any
purpose and without fee is hereby granted, provided that this
copyright and permission notice appear on all copies of the software and
supporting documentation, the name of Cisco Systems, Inc. not be used
in advertising or publicity pertaining to distribution of the
program without specific prior permission, and notice be given
in supporting documentation that modification, copying and distribution is by
permission of Cisco Systems, Inc.

Cisco Systems, Inc. makes no representations about the suitability of this
software for any purpose.  THIS SOFTWARE IS PROVIDED ``AS IS''
AND WITHOUT ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, WITHOUT
LIMITATION, THE IMPLIED WARRANTIES OF MERCHANTABILITY, NONINFRINGMENT AND
FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT SHALL CISCO SYSTEMS, INC. BE
LIABLE FOR ANY DAMAGES ARISING OUT OF THIS LICENSE OR YOUR USE OF THE
SOFTWARE INCLUDING WITHOUT LIMITATION, DIRECT, INDIRECT OR CONSEQUENTIAL
DAMAGES.
-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-*/

#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include "ace/OS_main.h"
#include "asnmp/octet.h"
#include "test_config.h"

/*
  OctetStr( const char *string, long size = -1);
  OctetStr ( const OctetStr &octet);
  ~OctetStr();

  SmiUINT32 get_syntax();
  void set_data( const SmiBYTE* string, long int size = -1);
  OctetStr& operator=( const char *string);
  OctetStr& operator=( const OctetStr &octet);

  bool operator==( const OctetStr &lhs, const OctetStr &rhs);
  bool operator!=( const OctetStr &lhs, const OctetStr &rhs);
  bool operator<( const OctetStr &lhs, const OctetStr &rhs);
  bool operator<=( const OctetStr &lhs,const OctetStr &rhs);
  bool operator>( const OctetStr &lhs, const OctetStr &rhs);
  bool operator>=( const OctetStr &lhs, const OctetStr &rhs);
  bool operator==( const OctetStr &lhs,const char *rhs);
  bool operator!=( const OctetStr &lhs,const char  *rhs);
  bool operator<( const OctetStr &lhs,const char  *rhs);
  bool operator<=( const OctetStr &lhs,char  *rhs);
  bool operator>( const OctetStr &lhs,const char  *rhs);
  bool operator>=( const OctetStr &lhs,const char  *rhs);
  OctetStr& operator+=( const SmiBYTE  *a);
  OctetStr& operator+=( const char c);
  OctetStr& operator+=( const OctetStr& octetstr);
  SmiBYTE& operator[]( int position);
  int nCompare( const long n, const OctetStr &o) const;
  size_t length() const ;
  int valid() const;
  SmiBYTE *data() const;
  char *to_string();
  char *to_string_hex();
  SnmpSyntax  *clone() const;
  SnmpSyntax& operator=( SnmpSyntax &val);
 */

static void TestOctet()
{
  char const * const str = "A test of octet strings...!@@#$%^&*()_+|~{}:,./<>?";
  OctetStr o1;
  ACE_TEST_ASSERT(o1.valid() == 1);
  ACE_TEST_ASSERT(o1.length() == 0);
  ACE_TEST_ASSERT(o1.data() != nullptr);
  ACE_TEST_ASSERT (std::strcmp (o1.to_string_hex (), "") == 0);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o1(\"\") [%s]\n",
    o1.to_string()));
  OctetStr dump ("0123456789ABCDEF\0", 17);
#if defined (ACE_WIN32)
  char const newline[] = "\r\n";
#else
  char const newline[] = "\n";
#endif
  std::string const first_row = "  30 31 32 33 34 35 36 37 38 39 41 42 43 44 45 46    0123456789ABCDEF";
  std::string const second_row = "  00 " + std::string (48, ' ') + ".";
  ACE_TEST_ASSERT (first_row + newline + second_row + newline == dump.to_string_hex ());

  o1.set_data (reinterpret_cast<SmiBYTE const *> (str));
  ACE_TEST_ASSERT (o1.length () == std::strlen (str));
  ACE_TEST_ASSERT (std::memcmp (str, o1.data (), o1.length ()) == 0);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o1(\"str\") [%s]\n",
    o1.to_string()));

  OctetStr slice ("ab\0cd", 5);
  slice.set_data (slice.data () + 1, 3);
  ACE_TEST_ASSERT (slice.valid () && slice.length () == 3);
  ACE_TEST_ASSERT (std::memcmp (slice.data (), "b\0c", 3) == 0);
  slice = reinterpret_cast<char const *> (slice.data ());
  ACE_TEST_ASSERT (slice == "b");
  slice = "";
  ACE_TEST_ASSERT (slice.valid () && slice.length () == 0);

  OctetStr o2(str);
  ACE_TEST_ASSERT(o2.valid() == 1);
  ACE_TEST_ASSERT(o2.data() != nullptr);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o2(\"str\") [%s]\n",
    o2.to_string()));

  OctetStr move_source (str);
  SmiBYTE * const original_data = move_source.data ();
  move_source.to_string ();
  OctetStr move_constructed (std::move (move_source));
  OctetStr move_assigned ("previous");
  move_assigned = std::move (move_constructed);
  OctetStr * const self_octet = std::addressof (move_assigned);
  move_assigned = std::move (*self_octet);
  ACE_TEST_ASSERT (move_source.valid () == 0);
  ACE_TEST_ASSERT (move_constructed.valid () == 0);
  ACE_TEST_ASSERT (move_assigned.data () == original_data);
  ACE_TEST_ASSERT (move_assigned == str);
  move_source = "reused";
  ACE_TEST_ASSERT (move_source == "reused");

  OctetStr o3(str, 4);  // test setting less than full string length
  ACE_TEST_ASSERT(o3.valid() == 1);
  ACE_TEST_ASSERT(o3.length() == 4);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o3(\"A te\") [%s]\n",
    o3.to_string()));

  OctetStr o4(o3);  // test setting less than full string length
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o4(\"A te\") [%s]\n",
    o4.to_string()));
  ACE_TEST_ASSERT(o4.valid() == 1);
  ACE_TEST_ASSERT(o4.length() == 4);

  OctetStr o5;
  o5 = str;
  ACE_TEST_ASSERT(o5.valid() == 1);
  ACE_TEST_ASSERT(o5.length() == std::strlen(str));
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o5(\"str\") [%s]\n",
    o5.to_string()));

  OctetStr o6;
  o6 = o5;
  ACE_TEST_ASSERT(o6.valid() == 1);
  ACE_TEST_ASSERT(o5.length() == o6.length());
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o6(\"str\") [%s]\n",
    o6.to_string()));

  o6 += o3;
  o6 = "";
  o6 += str;
  o6 += '#';
  ACE_TEST_ASSERT (o6.length () == std::strlen (str) + 1);
  ACE_TEST_ASSERT (std::memcmp (o6.data (), str, std::strlen (str)) == 0);
  ACE_TEST_ASSERT (o6.data ()[o6.length () - 1] == '#');

  OctetStr binary ("a");
  binary += '\0';
  binary += binary;
  ACE_TEST_ASSERT (binary.length () == 4);
  ACE_TEST_ASSERT (std::memcmp (binary.data (), "a\0a\0", 4) == 0);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Octet:o6(\"str\") [%s]\n",
    o6.to_string()));

  OctetStr const prefix ("a");
  OctetStr const extension ("a\0b", 3);
  OctetStr const high_byte ("\xff", 1);
  ACE_TEST_ASSERT (prefix != extension && extension != prefix);
  ACE_TEST_ASSERT (prefix < extension && extension > prefix);
  ACE_TEST_ASSERT (!(extension <= prefix) && !(prefix >= extension));
  ACE_TEST_ASSERT (extension != "a" && extension > "a");
  ACE_TEST_ASSERT (extension < "aa" && high_byte > "z");
  ACE_TEST_ASSERT (OctetStr () == nullptr);

   ACE_TEST_ASSERT(!(o3 < o3));
   ACE_TEST_ASSERT(!(o3 > o3));
   ACE_TEST_ASSERT(o3 >= o3);
   ACE_TEST_ASSERT(o3 <= o3);
   ACE_TEST_ASSERT(o3 == o3);
   ACE_TEST_ASSERT(!(o3 != o3));
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Octet_Test"));

  TestOctet();
  ACE_END_TEST;
  return 0;
}
