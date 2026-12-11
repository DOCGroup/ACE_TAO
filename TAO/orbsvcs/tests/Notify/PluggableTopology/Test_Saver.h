/* -*- C++ -*- */

#ifndef TEST_SAVER_H
#define TEST_SAVER_H
#include /**/ "ace/pre.h"

#include "plugtop_export.h"

#include "orbsvcs/Notify/Topology_Saver.h"

#include "tao/corba.h"
#include "ace/streams.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

class PLUGTOP_Export Test_Saver : public TAO_Notify::Topology_Saver
{
public:
  Test_Saver();

   virtual bool begin_object (CORBA::Long id,
      ACE_CString const &type,
      TAO_Notify::NVPList const& attrs,
      bool changed);

    virtual void end_object (CORBA::Long id,
      ACE_CString const &type);
};


#include /**/ "ace/post.h"
#endif /* TEST_SAVER_H */
