#ifndef JAWS_TPR_CONCURRENCY_H
#define JAWS_TPR_CONCURRENCY_H

#include "ace/Atomic_Op.h"

#include "jaws3/Concurrency.h"

class JAWS_Export JAWS_TPR_Concurrency : public JAWS_Concurrency_Impl
{
public:
  JAWS_TPR_Concurrency ();

  int putq (JAWS_Protocol_Handler *ph) override;

  int getq (JAWS_Protocol_Handler *&ph) override;

  static JAWS_TPR_Concurrency * instance ()
  {
    return ACE_Singleton<JAWS_TPR_Concurrency, ACE_SYNCH_MUTEX>::instance ();
  }

private:
  ACE_Atomic_Op<ACE_SYNCH_MUTEX, int> getting_;
  int min_number_of_threads_;
  bool shutdown_task_;
  bool error_;
};

#endif /* JAWS_TPR_CONCURRENCY_H */
