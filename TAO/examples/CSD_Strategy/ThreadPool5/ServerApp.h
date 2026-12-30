#ifndef SERVERAPP_H
#define SERVERAPP_H

#include "ace/SString.h"
#include "ace/CORBA_macros.h"
#include "tao/Environment.h"

class ServerApp
{
  public:
    ServerApp();
    ~ServerApp () = default;
    ServerApp (ServerApp const &) = delete;
    ServerApp (ServerApp &&) = delete;
    ServerApp &operator= (ServerApp const &) = delete;
    ServerApp &operator= (ServerApp &&) = delete;

    int run(int argc, ACE_TCHAR* argv[]);

  private:
    int parse_args (int argc, ACE_TCHAR *argv[]);
    void usage_statement() const;

    ACE_TString exe_name_;
    ACE_TString ior_filename_;
    unsigned    num_servants_;
    unsigned    num_csd_threads_;
    unsigned    num_clients_;
    unsigned    num_orb_threads_;
    int         collocated_test_;
    int         servant_to_deactivate_;
};

#endif
