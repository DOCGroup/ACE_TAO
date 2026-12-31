/**
 *  @file Oid_Test.cpp
 *
 *  @brief Test all the member functions of the Oid class. An Object
 *  representing an ASN.1 Integer64 SMI OID SYNTAX.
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

#include <array>
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include "ace/OS_main.h"
#include "asnmp/oid.h"
#include "test_config.h"

/*
  Oid( const char * dotted_oid_string = "", size_t size = -1);
  Oid ( const Oid &oid);
  Oid(const unsigned long *raw_oid, size_t oid_len);
  ~Oid();

  SmiUINT32 get_syntax();
  Oid& operator=( const Oid &oid);
  bool operator==( const Oid &lhs,const Oid &rhs);
  bool operator!=( const Oid &lhs,const Oid &rhs);
  bool operator<( const Oid &lhs,const Oid &rhs);
  bool operator<=( const Oid &lhs,const Oid &rhs);
  bool operator>( const Oid &lhs,const Oid &rhs);
  bool operator>=( const Oid &lhs,const Oid &rhs);
  Oid& operator+=( const char *a);
  Oid& operator+=( const unsigned long i);
  Oid& operator+=( const Oid &o);
  unsigned long & operator[]( size_t position);
  SmiLPOID oidval();
  void set_data( const char *dotted_oid_string);
  void set_data( const unsigned long *raw_oid, const size_t oid_len);
  size_t length() const;
  void trim( const size_t how_many = 1);
  int suboid( const size_t start, const size_t end, Oid& new_oid);
  int left_comparison( const unsigned long n, const Oid &o) const;
  int right_comparison( const unsigned long n, const Oid &o) const;
  int valid() const;
  char *to_string();
  SnmpSyntax *clone() const;
  SnmpSyntax& operator=( SnmpSyntax &val);
 */

static void OidTest()
{
  Oid d1;
  ACE_TEST_ASSERT(d1.valid() == 0);
  ACE_TEST_ASSERT(d1.length() == 0);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:d1(\"\") [%s]\n",
    d1.to_string()));

  Oid d2("1.2.3");
  ACE_TEST_ASSERT(d2.valid() == 1);
  ACE_TEST_ASSERT(d2.length() == 3);
  ACE_TEST_ASSERT(d2[0] == 1UL);
  ACE_TEST_ASSERT(d2[1] == 2UL);
  ACE_TEST_ASSERT(d2[2] == 3UL);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:d2(\"1.2.3\") [%s]\n",
    d2.to_string()));
  d2 = d2.to_string ();
  ACE_TEST_ASSERT (d2.length () == 3);
  ACE_TEST_ASSERT (d2[0] == 1UL && d2[1] == 2UL && d2[2] == 3UL);

  Oid move_source ("1.2.3");
  SmiUINT32 * const original_oid = move_source.oidval ()->ptr;
  Oid move_constructed (std::move (move_source));
  Oid move_assigned ("1.9");
  move_assigned = std::move (move_constructed);
  Oid * const self_oid = std::addressof (move_assigned);
  move_assigned = std::move (*self_oid);
  ACE_TEST_ASSERT (move_source.valid () == 0);
  ACE_TEST_ASSERT (move_constructed.valid () == 0);
  ACE_TEST_ASSERT (move_assigned.oidval ()->ptr == original_oid);
  ACE_TEST_ASSERT (move_assigned == d2);
  Oid empty_oid;
  move_assigned = std::move (empty_oid);
  ACE_TEST_ASSERT (move_assigned.valid () == 0);
  ACE_TEST_ASSERT (empty_oid.valid () == 0);

  Oid d_prefix ("1.2.3tail", 5);
  ACE_TEST_ASSERT (d_prefix.valid () == 1);
  ACE_TEST_ASSERT (std::strcmp (d_prefix.to_string (), "1.2.3") == 0);

  Oid d3(d2);
  ACE_TEST_ASSERT(d3.valid() == 1);
  ACE_TEST_ASSERT(d3.length() == 3);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:d3(\"d2\") [%s]\n",
    d3.to_string()));

  std::array<unsigned long, 3> const t {2, 3, 4};
  Oid d4 (t.data (), t.size ());
  ACE_TEST_ASSERT(d4.valid() == 1);
  ACE_TEST_ASSERT(d4.length() == 3);
  ACE_TEST_ASSERT(d4[0] == 2UL);
  ACE_TEST_ASSERT(d4[1] == 3UL);
  ACE_TEST_ASSERT(d4[2] == 4UL);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:d4(\"long(2.3.4)\") [%s]\n",
    d4.to_string()));

  // suboid
  Oid d5;
  ACE_TEST_ASSERT(d4.suboid(d5, 1,1) == 0);  // 2,3,4, 1,1 == 3
  ACE_TEST_ASSERT(d5.length() == 1);
  ACE_TEST_ASSERT(d5.valid() == 1);
  ACE_TEST_ASSERT(d5[0] == 3);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:d6::suboid(d5,1,1) [%s]\n",
    d5.to_string()));
  Oid d6;
  ACE_TEST_ASSERT (d4.suboid (d6, 1, 3) == 0);
  ACE_TEST_ASSERT (d6.length () == 2);
  ACE_TEST_ASSERT (d6[0] == 3UL);
  ACE_TEST_ASSERT (d6[1] == 4UL);

  Oid in_place ("1.2.3.4");
  ACE_TEST_ASSERT (in_place.suboid (in_place, 1, 3) == 0);
  ACE_TEST_ASSERT (in_place == Oid ("2.3"));
  ACE_TEST_ASSERT (in_place.suboid (in_place, 1) == 0);
  ACE_TEST_ASSERT (in_place == Oid ("3"));
  ACE_TEST_ASSERT (in_place.suboid (in_place, 0, 0) == 0);
  ACE_TEST_ASSERT (in_place == Oid ("3"));
  ACE_TEST_ASSERT (in_place.suboid (in_place, in_place.length ()) == -1);
  ACE_TEST_ASSERT (d4.suboid (in_place, 2, 1) == -1);
  ACE_TEST_ASSERT (in_place == Oid ("3"));

  // trim
  Oid d7(d4);
  ACE_TEST_ASSERT(d7.valid() == 1);
  d7.trim();
  ACE_TEST_ASSERT(d7.length() == d4.length() -1);

  // compare methods
  ACE_TEST_ASSERT(d7.left_comparison( d7.length(), d7) == 0);
  ACE_TEST_ASSERT(d4.right_comparison( d4.length(), d4) == 0);
  Oid const d9 ("1.3.4");
  Oid const d10 ("1.3.5");
  ACE_TEST_ASSERT (d4.right_comparison (2, d9) == 0);
  ACE_TEST_ASSERT (d4.right_comparison (2, d10) == -1);
  ACE_TEST_ASSERT (d10.right_comparison (2, d4) == 1);

  d1 = d4;
  ACE_TEST_ASSERT(d1.valid() == 1);
  ACE_TEST_ASSERT(d1 == d4);
  d2 = "5.6.7";
  ACE_TEST_ASSERT(d2.valid() == 1);
  ACE_TEST_ASSERT(d2[2] == 7UL);
  d1 = "8.9.10";
  ACE_TEST_ASSERT(d1.valid() == 1);

  // concat
  constexpr unsigned long ll = ULONG_MAX;
  d1 = "";
  d1 += 0UL;
  d1 += ll;
  d1 += ll;
  d1 += "0";
  ACE_TEST_ASSERT(d1.valid() == 1);
  ACE_TEST_ASSERT(d1.length() == 4);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:d1(0,max,max,0) [%s]\n",
    d1.to_string()));
  ACE_TEST_ASSERT(d1[0] == 0UL);
  ACE_TEST_ASSERT(d1[1] == ll);
  ACE_TEST_ASSERT(d1[2] == ll);
  ACE_TEST_ASSERT(d1[3] == 0UL);

  Oid wide;
  wide += ULONG_MAX;
  wide += ULONG_MAX;
  std::string const expected = std::to_string (ULONG_MAX) + "." + std::to_string (ULONG_MAX);
  ACE_TEST_ASSERT (expected == wide.to_string ());
  wide += ".1";
  ACE_TEST_ASSERT (expected + ".1" == wide.to_string ());
  wide += "";
  ACE_TEST_ASSERT (expected + ".1.0" == wide.to_string ());

  Oid slice ("1.3.6.1");
  slice.set_data (slice.oidval ()->ptr + 1, 3);
  ACE_TEST_ASSERT (slice == Oid ("3.6.1"));
  slice.set_data (slice.to_string () + 2);
  ACE_TEST_ASSERT (slice == Oid ("6.1"));
  slice.set_data (nullptr);
  ACE_TEST_ASSERT (!slice.valid ());

  Oid d8 ("1.2");
  d8 += d8;
  ACE_TEST_ASSERT (d8.valid () == 1);
  ACE_TEST_ASSERT (std::strcmp (d8.to_string (), "1.2.1.2") == 0);

  d2 += d1;
  ACE_TEST_ASSERT(d2.valid() == 1);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) Oid:(5.6.7.8.9.10) [%s]\n",
    d2.to_string()));

  Oid const empty;
  Oid const prefix ("1.3");
  Oid const extension ("1.3.6");
  Oid const greater ("1.4");
  ACE_TEST_ASSERT (empty < prefix && prefix > empty);
  ACE_TEST_ASSERT (prefix < extension && extension > prefix);
  ACE_TEST_ASSERT (prefix != extension && !(extension <= prefix));
  ACE_TEST_ASSERT (extension < greater && !(extension >= greater));
  ACE_TEST_ASSERT (extension.left_comparison (2, prefix) == 0);
  ACE_TEST_ASSERT (extension.left_comparison (3, prefix) == 1);

  // relational operators oid,oid
  ACE_TEST_ASSERT(d2 == d2);
  ACE_TEST_ASSERT(!(d2 != d2));
  ACE_TEST_ASSERT(!(d2 < d2));
  ACE_TEST_ASSERT(!(d2 > d2));
  ACE_TEST_ASSERT(d2 >= d2);
  ACE_TEST_ASSERT(d2 <= d2);
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Oid_Test"));
  OidTest();
  ACE_END_TEST;
  return 0;
}
