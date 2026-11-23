
#ifndef ACE_TEST_UPIPE_H
#define ACE_TEST_UPIPE_H

#include "ace/OS_NS_unistd.h"
#include "ace/Svc_Handler.h"
#include "ace/Service_Config.h"
#include "ace/UPIPE_Stream.h"

using SVC_HANDLER = ACE_Svc_Handler<ACE_UPIPE_STREAM, ACE_NULL_SYNCH>;

/**
 * Defines a service that receives data from its client and writes it to
 * standard output.
 */
class Server_Service : public SVC_HANDLER
{
public:
  Server_Service (ACE_Thread_Manager * = 0) {}
  Server_Service (Server_Service const &) = delete;
  Server_Service (Server_Service &&) = delete;
  Server_Service &operator= (Server_Service const &) = delete;
  Server_Service &operator= (Server_Service &&) = delete;

  int open (void *) override
    {
      ACE_TRACE ("Server_Service::open");
      return 0;
    }

  int svc () override
    {
      ACE_TRACE ("Server_Service::svc");

      char buf[BUFSIZ] {};
      ssize_t n;

      while ((n = this->peer ().recv (buf, sizeof buf)) > 0)
        ACE_OS::write (ACE_STDOUT, buf, n);

      return 0;
    }
};

/**
 * Defines a service that reads data from standard input and forwards it to
 * its server.
 */
class Client_Service : public SVC_HANDLER
{
public:
  Client_Service (ACE_Thread_Manager *thr_mgr = nullptr)
    : SVC_HANDLER (thr_mgr)
    {
      ACE_TRACE ("Client_Service::Client_Service");
    }
  Client_Service (Client_Service const &) = delete;
  Client_Service (Client_Service &&) = delete;
  Client_Service &operator= (Client_Service const &) = delete;
  Client_Service &operator= (Client_Service &&) = delete;

  int open (void *) override
    {
      ACE_TRACE ("Client_Service::open");
      return this->activate (THR_DETACHED | THR_NEW_LWP);
    }

  int svc () override
    {
      ACE_TRACE ("Client_Service::svc");
      char buf[BUFSIZ] {};
      ssize_t n;

      while ((n = ACE_OS::read (ACE_STDIN, buf, sizeof buf)) > 0)
        this->peer ().send (buf, n);

      this->peer ().close ();
      return 0;
    }
};

#endif /* ACE_TEST_UPIPE_H */
