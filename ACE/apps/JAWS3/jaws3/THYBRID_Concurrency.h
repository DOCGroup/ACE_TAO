#ifndef JAWS_THYBRID_CONCURRENCY_H
#define JAWS_THYBRID_CONCURRENCY_H

#include "ace/Atomic_Op.h"

#include "jaws3/Concurrency.h"

class JAWS_Export JAWS_THYBRID_Concurrency : public JAWS_Concurrency_Impl
{
public:
  JAWS_THYBRID_Concurrency ();

  int putq (JAWS_Protocol_Handler *ph) override;

  int getq (JAWS_Protocol_Handler *&ph) override;

  static JAWS_THYBRID_Concurrency * instance ()
  {
    return ACE_Singleton<JAWS_THYBRID_Concurrency, ACE_SYNCH_MUTEX>
           ::instance ();
  }

private:
  ACE_Atomic_Op<ACE_SYNCH_MUTEX, int> getting_;
  int min_number_of_threads_;
  int max_number_of_threads_;
  bool shutdown_task_;
  bool error_;
};

#endif /* JAWS_THYBRID_CONCURRENCY_H */
