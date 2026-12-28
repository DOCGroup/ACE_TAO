#ifndef NAMINGTASK_H
#define NAMINGTASK_H

#include "tao/corba.h"
#include "ace/Task.h"

class NamingTask : public ACE_Task<ACE_MT_SYNCH>
{
public:
  NamingTask (int argc, ACE_TCHAR** argv);
  NamingTask (NamingTask const &) = delete;
  NamingTask (NamingTask &&) = delete;
  NamingTask &operator= (NamingTask const &) = delete;
  NamingTask &operator= (NamingTask &&) = delete;
  int svc () override;
  void waitInit ();
  void end ();

private:
  int argc_;
  ACE_TCHAR **argv_;
  CORBA::ORB_var orb_;
  bool initialized_;
};

#endif
