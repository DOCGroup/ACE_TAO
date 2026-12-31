#ifndef LOG_WALKER_PEER_PROCESS_H
#define LOG_WALKER_PEER_PROCESS_H

#include "ace/SString.h"
#include "ace/Synch.h"
#include "ace/RB_Tree.h"
#include "ace/Functor.h"
#include "ace/Containers.h"
#include "ace/streams.h"

#include <string>

class PeerObject;
class HostProcess;
class Invocation;
class Session;
class Thread;

enum EndpointRole {
  ER_UNKNOWN,
  ER_CLIENT,
  ER_SERVER
};

class Endpoint
{
public:
  Endpoint ();
  Endpoint (const Endpoint &other);
  explicit Endpoint (const char *addr, EndpointRole role = ER_UNKNOWN);
  void assign (const char *addr, EndpointRole role = ER_UNKNOWN);
  Endpoint & operator = (const Endpoint &other);
  bool operator == (const Endpoint &other) const;
  bool operator < (const Endpoint &other) const;
  bool is_client () const;

  ACE_CString addr_;
  ACE_CString host_;
  ACE_CString port_;
  bool is_localhost_;
  EndpointRole role_;
};

class Transport
{
public:
  Transport (char const *addr, bool is_client, size_t offset, ACE_CString const &time);
  void close (size_t offset, ACE_CString const &time);

  long handle_;
  Endpoint client_endpoint_;
  size_t open_offset_;
  ACE_CString open_time_;
  size_t close_offset_;
  ACE_CString close_time_;
};

using PeerObjectTable = ACE_RB_Tree<u_long, PeerObject *, ACE_Less_Than<u_long>, ACE_Null_Mutex>;
using ObjectByIndex = ACE_RB_Tree<long, PeerObject *, ACE_Less_Than<long>, ACE_Null_Mutex>;
using InvocationList = ACE_DLList<Invocation>;
using TransportList = ACE_DLList<Transport>;

class PeerProcess
{
public:
  static std::string nextIdent (bool is_server);
  PeerProcess (size_t offset, const ACE_CString &time, bool is_server);

  virtual ~PeerProcess ();

  char const * id () const;
  void split_filename (char *buffer, size_t len) const;

  void set_owner (HostProcess *host);
  HostProcess *owner ();

  void match_hosts (Session *session);
  void set_server_addr (ACE_CString const &addr);
  Endpoint const &server_addr () const;
  Endpoint const &last_client_addr () const;

  bool is_server () const;
  size_t offset () const;
  void ssl (bool is_ssl);
  void add_transport (Transport *t);
  Transport *last_transport ();
  Transport *find_transport (long handle);

  bool match_local (char const *addr) const;
  bool match_server_addr (Endpoint const &addr) const;

  Invocation *new_invocation (size_t req_id, Thread *thr);
  Invocation *find_invocation (size_t req_id, long handle);
  Invocation *find_invocation_size (size_t len);

  PeerObject *object_for(char const *oid, size_t len);

  virtual void dump_summary (ostream &strm);
  virtual void dump_object_detail (ostream &strm);
  virtual void dump_invocation_detail (ostream &strm);

private:
  std::string ident_;
  char *origin_;
  HostProcess *owner_;
  HostProcess *remote_;
  Endpoint server_ep_;
  TransportList transports_;
  Transport *last_transport_;
  bool is_server_role_;
  bool ssl_;
  size_t origin_offset_;
  PeerObjectTable objects_;
  InvocationList invocations_;
  ObjectByIndex object_by_index_;
  ACE_CString first_time_;
};

#endif // LOG_WALKER_PEER_PROCESS_H
