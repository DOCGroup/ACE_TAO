#ifndef _EVENT_ANALYZER_H
#define _EVENT_ANALYZER_H

#include "ace/Stream.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Module.h"
#include "ace/Task.h"

/**
 * @class Event_Analyzer
 * @brief Forwards received ACE_Message_Blocks to the neighboring stream module.
 *
 * In a full event service, application-specific processing would be done in
 * this class's put() or svc() method.
 */
class Event_Analyzer : public ACE_Task<ACE_SYNCH>
{
public:
  virtual int open (void *a = 0);
  virtual int close (u_long flags = 0);

  virtual int put (ACE_Message_Block *msg,
                   ACE_Time_Value * = 0);
  // Entry point into this task.

  // Dynamic linking hooks (not used).
  virtual int init (int argc, ACE_TCHAR *argv[]);
  virtual int fini ();
  virtual int info (ACE_TCHAR **info_string,
                    size_t length) const;
private:
  /// Process watermark control messages.
  virtual int control (ACE_Message_Block *);
  // Implements the watermark control processing.
};

#endif /* _EVENT_ANALYZER_H */
