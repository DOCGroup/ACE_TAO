#ifndef JAWS_PIPELINE_H
#define JAWS_PIPELINE_H

#include "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Service_Config.h"
#include "ace/Stream.h"
#include "ace/Module.h"
#include "ace/Task.h"

using JAWS_Pipeline_Stream = ACE_Stream<ACE_NULL_SYNCH>;
using JAWS_Pipeline_Module = ACE_Module<ACE_NULL_SYNCH>;
using JAWS_Pipeline_Task = ACE_Task<ACE_NULL_SYNCH>;

/// Base class for methods common to pipeline components.
class JAWS_Pipeline : public JAWS_Pipeline_Task
{
public:
  JAWS_Pipeline () = default;
  JAWS_Pipeline (JAWS_Pipeline const &) = delete;
  JAWS_Pipeline (JAWS_Pipeline &&) = delete;
  JAWS_Pipeline &operator= (JAWS_Pipeline const &) = delete;
  JAWS_Pipeline &operator= (JAWS_Pipeline &&) = delete;
  // ACE_Task hooks

  int open (void * = nullptr) override;
  int close (u_long = 0) override;
};

#include "JAWS_Pipeline_Handler.h"

#endif /* !defined (JAWS_PIPELINE_H) */
