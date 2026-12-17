#include "ace/Task_T.h"
#include "ace/Service_Config.h"

#include "TestC.h"

/// Implements a server thread pool using ACE_Task.
class Thread_Pool : public ACE_Task<ACE_SYNCH>
{
public:
  /// Activates `n_threads` worker threads in the pool.
  Thread_Pool (CORBA::ORB_ptr orb,
               ACE_Thread_Manager *thr_mgr,
               int n_threads);
  // Constructor activates <n_threads> in the thread pool.
  ~Thread_Pool () override;
  Thread_Pool (Thread_Pool const &) = delete;
  Thread_Pool &operator= (Thread_Pool const &) = delete;
  Thread_Pool (Thread_Pool &&) = delete;
  Thread_Pool &operator= (Thread_Pool &&) = delete;
  // Destructor...
  int shutdown ();

  int svc () override;

  virtual int put (Test::Echo_ptr echoptr);

  virtual int put (ACE_Message_Block *mb,
                   ACE_Time_Value *tv = nullptr);
  // This allows the producer to pass messages to the <Thread_Pool>.

private:
  /// Close hook.
  int close (u_long) override;
  // Close hook.
  CORBA::ORB_var orb_;
  ACE_Atomic_Op<TAO_SYNCH_MUTEX, int> nt_;     // number of threads
};
