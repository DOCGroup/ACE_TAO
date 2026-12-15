/**
 *  @file Varbind_Test.cpp
 *
 *  @brief Test all the member functions of the Varbind class.
 * A varbind is a list of { oids and associated values }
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

#include "ace/OS_main.h"
#include "asnmp/oid.h"
#include "asnmp/pdu.h"
#include "asnmp/target.h"
#include "asnmp/vb.h"
#include "asnmp/wpdu.h"
#include "test_config.h"
#include <cstring>
#include <utility>

/*
  Vb();
  Vb( const Oid &oid);
  Vb( const Vb &vb);
  Vb( const Oid& vb, const SnmpSyntax &val, const SmiUINT32=SNMP_CLASS_SUCCESS);
  ~Vb();
   int valid() const;
   Vb& operator=( const Vb &vb);
   void set_oid( const Oid& oid);
   void get_oid( Oid &oid) const;
   void set_null();
   void set_value( const TimeTicks& ticks);
   void set_value( const Oid& oid);
   void set_value( const Counter32& ctr);
   void set_value( const Counter64& ctr);
   void set_value( const Gauge32& ctr);
   void set_value( const SnmpUInt32& ctr);
   void set_value( const SnmpInt32& ctr);
   void set_value( const OctetStr& oct_str);
   int get_value( TimeTicks& ticks);
   int get_value( Oid& oid);
   int get_value( Counter32& ctr);
   int get_value( Counter64& ctr);
   int get_value( Gauge32& ctr);
   int get_value( SnmpUInt32& ctr);
   int get_value( SnmpInt32& ctr);
   int get_value( OctetStr& oct_str);
   int get_value( SnmpSyntax &val);
   void set_value( const SnmpSyntax &val);
   int get_value( const SnmpSyntax &val);
   SmiUINT32 get_syntax();
   friend void set_exception_status( Vb *vb, const SmiUINT32 status);
   char *to_string();
   char *to_string_value();
   char *to_string_oid();
 */

static void VbTest()
{
#if !defined (ACE_WIN32)

  Vb v1;
  ACE_TEST_ASSERT(v1.valid() == 0);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) VarBinad:v1(\"/\") [%s]\n",
    v1.to_string()));

  // purpose of this routine??
  set_exception_status( &v1, 10);

  Vb v2(v1);
  ACE_TEST_ASSERT(v2.valid() == 0);
  Oid const o1 ("1.2.3");
  Oid o2;
  v2.set_oid(o1);
  ACE_DEBUG ((LM_DEBUG, "(%P|%t) VarBinad:v2(\"1.2.3/\") [%s]\n",
    v2.to_string()));

  v2.get_oid(o2);
  ACE_TEST_ASSERT(o2 == o1);
  ACE_TEST_ASSERT(v2.valid() == 0);
  v2.set_null();
  ACE_TEST_ASSERT(v2.valid() == 0);
  v2.get_oid(o2);

  Vb v3;
  TimeTicks t(0), t1;
  ACE_TEST_ASSERT (std::strcmp (t.to_string (), "0:00:00.00") == 0);
  v3.set_oid(o1);
  v3.set_value(t);
  ACE_TEST_ASSERT(v3.valid() == 1);
  v3.get_value(t1);
  ACE_TEST_ASSERT(t == t1);

  Vb v4;
  v4.set_oid(o1);
  v4.set_value(o1);
  ACE_TEST_ASSERT(v4.valid() == 1);
  v4.get_value(o2);
  ACE_TEST_ASSERT(o1 == o2);

  Vb v5;
  Counter32 const c1 (12);
  Counter32 c2;
  v5.set_oid(o1);
  v5.set_value(c1);
  ACE_TEST_ASSERT(v5.valid() == 1);
  v5.get_value(c2);
  ACE_TEST_ASSERT(c1 == c2);

  Vb v6;
  Counter64 const c3 (12345678901234ULL);
  Counter64 c4;
  v6.set_oid(o1);
  v6.set_value(c3);
  ACE_TEST_ASSERT(v6.valid() == 1);
  v6.get_value(c4);
  ACE_TEST_ASSERT(c3 == c4);

  Vb v7;
  Gauge32 const g1 (0123456);
  Gauge32 g2;
  v7.set_oid(o1);
  v7.set_value(g1);
  ACE_TEST_ASSERT(v7.valid() == 1);
  v7.get_value(g2);
  ACE_TEST_ASSERT(g1 == g2);

  Vb v8;
  SnmpInt32 const i1 (0123456);
  SnmpInt32 i2;
  v8.set_oid(o1);
  v8.set_value(i1);
  ACE_TEST_ASSERT(v8.valid() == 1);
  v8.get_value(i2);
  ACE_TEST_ASSERT(i1 == i2);

  Vb v9;
  SnmpUInt32 const u1 (0123456);
  SnmpUInt32 u2;
  v9.set_oid(o1);
  v9.set_value(u1);
  ACE_TEST_ASSERT(v9.valid() == 1);
  v9.get_value(u2);
  ACE_TEST_ASSERT(u1 == u2);

  Vb v10;
  OctetStr const s1 (" abcdefghighlmnopqrstuvwxyz!@#$%^&*()");
  OctetStr s2;
  v10.set_oid(o1);
  v10.set_value(s1);
  ACE_TEST_ASSERT(v10.valid() == 1);
  v10.get_value(s2);
  ACE_TEST_ASSERT(s1 == s2);
  ACE_TEST_ASSERT(s1.length() == s2.length());

  // test assignment over all datatypes
  v10 = v5;
  ACE_TEST_ASSERT(v10 == v5);

  Vb v11(o1, s1, SNMP_CLASS_SUCCESS);
  ACE_TEST_ASSERT(v11.valid() == 1);
  v11.get_oid(o2);
  ACE_TEST_ASSERT(o1 == o2);
  v11.get_value(s2);
  ACE_TEST_ASSERT(s1 == s2);

  Vb move_source (o1, s1);
  Vb move_constructed (std::move (move_source));
  Vb move_assigned;
  move_assigned = std::move (move_constructed);
  OctetStr moved_value;
  int const move_result = move_assigned.get_value (moved_value);
  ACE_TEST_ASSERT (move_source.valid () == 0);
  ACE_TEST_ASSERT (move_constructed.valid () == 0);
  ACE_TEST_ASSERT (move_assigned.valid () == 1);
  ACE_TEST_ASSERT (move_result == 0);
  ACE_TEST_ASSERT (moved_value == s1);

  Pdu pdu;
  pdu += v5;
  pdu += v10;
  ACE_TEST_ASSERT(pdu.get_vb_count() == 2);

  Pdu copied_pdu (pdu);
  Vb copied_vb;
  ACE_TEST_ASSERT(copied_pdu.get_vb_count() == 2);
  ACE_TEST_ASSERT(copied_pdu.get_vb (copied_vb, 1) == 1);
  ACE_TEST_ASSERT(copied_vb == v10);

  Pdu move_packet_source (pdu);
  move_packet_source.set_notify_id (o1);
  Pdu move_packet (std::move (move_packet_source));
  Pdu move_packet_assigned;
  move_packet_assigned = std::move (move_packet);
  Vb moved_packet_vb;
  int const packet_result = move_packet_assigned.get_vb (moved_packet_vb, 1);
  Oid moved_packet_id;
  move_packet_assigned.get_notify_id (moved_packet_id);
  ACE_TEST_ASSERT (move_packet_source.get_vb_count () == 0);
  ACE_TEST_ASSERT (move_packet.get_vb_count () == 0);
  ACE_TEST_ASSERT (move_packet_assigned.get_vb_count () == 2);
  ACE_TEST_ASSERT (packet_result == 1);
  ACE_TEST_ASSERT (moved_packet_vb == v10);
  ACE_TEST_ASSERT (moved_packet_id == o1);
  move_packet_source += v5;
  ACE_TEST_ASSERT (move_packet_source.get_vb_count () == 1);
  Pdu empty_packet;
  move_packet_assigned = std::move (empty_packet);
  ACE_TEST_ASSERT (move_packet_assigned.get_vb_count () == 0);
  ACE_TEST_ASSERT (empty_packet.get_vb_count () == 0);

  ACE_TEST_ASSERT(copied_pdu.delete_vb (0) == 1);
  ACE_TEST_ASSERT(copied_pdu.get_vb_count() == 1);
  ACE_TEST_ASSERT(copied_pdu.get_vb (copied_vb, 0) == 1);
  ACE_TEST_ASSERT(copied_vb == v10);

  Vb varbinds[] {v5, v10};
  Pdu const constructed_pdu {varbinds, 2};
  ACE_TEST_ASSERT(constructed_pdu.get_vb_count() == 2);
  ACE_TEST_ASSERT(constructed_pdu.get_vb (copied_vb, 1) == 1);
  ACE_TEST_ASSERT(copied_vb == v10);

  Pdu list_pdu;
  ACE_TEST_ASSERT(list_pdu.set_vblist (varbinds, 2) == 1);
  ACE_TEST_ASSERT(list_pdu.get_vb_count() == 2);
  ACE_TEST_ASSERT(list_pdu.trim (1) == 1);
  ACE_TEST_ASSERT(list_pdu.get_vb_count() == 1);

  Pdu request;
  request.set_type (sNMP_PDU_GET);
  Vb request_vb;
  request_vb.set_oid (o1);
  request_vb.set_null ();
  request += request_vb;
  UdpTarget const target {UdpAddress (IpAddress ("127.0.0.1"))};
  wpdu const encoded (request, target);
  ACE_TEST_ASSERT(encoded.valid() == 1);

  wpdu const copied_wire (encoded.get_buffer());
  ACE_TEST_ASSERT(copied_wire.valid() == 1);
  ACE_TEST_ASSERT(copied_wire.get_buffer().iov_len == encoded.get_buffer().iov_len);
  ACE_TEST_ASSERT(std::memcmp (copied_wire.get_buffer().iov_base,
                          encoded.get_buffer().iov_base,
                          encoded.get_buffer().iov_len) == 0);
#endif /*if ACE_WIN32*/
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Varbind_Test"));
  VbTest();
  ACE_END_TEST;
  return 0;
}

