#include "PeerProcess.h"
#include <cstdio>
#include "PeerObject.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_string.h"
#include "ace/ACE.h"
#include "Invocation.h"
#include "HostProcess.h"
#include "Thread.h"
#include "Session.h"

Endpoint::Endpoint ()
  : addr_ (),
    host_ (),
    port_ (),
    is_localhost_ (false),
    role_ (ER_UNKNOWN)
{
}

Endpoint::Endpoint (char const *addr, EndpointRole role)
  : addr_ (),
    host_ (),
    port_ (),
    is_localhost_ (false),
    role_ (ER_UNKNOWN)
{
  this->assign (addr, role);
}

Endpoint::Endpoint (Endpoint const &other)
{
  operator = (other);
}

void
Endpoint::assign (char const *addr, EndpointRole role)
{
  this->addr_ = addr;
  this->role_ = role;
  size_t const p = addr_.rfind (':');
  this->port_ = addr_.substring(p+1);
  this->host_ = addr_.substring(0,p);

  this->is_localhost_ = this->host_ == "localhost" ||
    this->host_ == "127.0.0.1" || this->host_ == "[::1]";
}

Endpoint&
Endpoint::operator = (Endpoint const &other)
{
  this->addr_ = other.addr_;
  this->role_ = other.role_;
  this->host_ = other.host_;
  this->port_ = other.port_;
  this->is_localhost_ = other.is_localhost_;
  return *this;
}

bool
Endpoint::operator == (Endpoint const &other) const
{
  if (this->port_ != other.port_)
  {
    return false;
  }
  if (this->is_localhost_ != other.is_localhost_)
  {
    return false;
  }
  if (this->is_localhost_)
  {
    return true;
  }
  if (this->host_ == other.host_)
  {
    return true;
  }
  return Session::is_equivalent (this->host_, other.host_);
}

bool
Endpoint::operator < (Endpoint const &other) const
{
  if (this->port_ < other.port_)
  {
    return true;
  }
  if (this->host_ < other.host_)
  {
    return true;
  }
  return false;
}

bool
Endpoint::is_client () const
{
  return this->role_ != ER_SERVER;
}

Transport::Transport (char const *addr, bool is_client, size_t offset, ACE_CString const &time)
  : handle_ (0),
    client_endpoint_ (addr, is_client ? ER_CLIENT : ER_SERVER),
    open_offset_ (offset),
    open_time_ (time),
    close_offset_ (0),
    close_time_ ()
{
}

void
Transport::close (size_t offset, ACE_CString const &time)
{
  this->close_offset_ = offset;
  this->close_time_ = time;
}

char *
PeerProcess::nextIdent (bool is_server)
{
  static int count {};
  char *ident = new char[15];
  ACE_OS::sprintf (ident,"%s_%d", (is_server ? "server" : "client"), count++);
  return ident;
}

PeerProcess::PeerProcess (size_t offset, ACE_CString const &time, bool is_server)
  : ident_ (0),
    origin_ (nullptr),
    owner_ (nullptr),
    remote_ (nullptr),
    server_ep_ (),
    transports_ (),
    last_transport_ (nullptr),
    is_server_role_(is_server),
    ssl_(false),
    origin_offset_ (offset),
    objects_ (),
    invocations_ (),
    object_by_index_ (),
    first_time_ (time)
{
  this->ident_ = PeerProcess::nextIdent(is_server);
}

PeerProcess::~PeerProcess ()
{
  delete [] ident_;
  while (this->invocations_.size())
    {
      Invocation *head = this->invocations_.delete_head();
      delete head;
    }
  for (PeerObjectTable::ITERATOR i = objects_.begin(); i != objects_.end(); ++i)
    {
      PeerObjectTable::ENTRY *entry;
      if (i.next(entry) == 0)
      {
        break;
      }
      delete entry->item();
    }
}

void
PeerProcess::set_server_addr (ACE_CString const &addr)
{
  this->server_ep_.assign (addr.c_str(), this->is_server_role_ ? ER_SERVER : ER_CLIENT);
}

bool
PeerProcess::match_server_addr (Endpoint const &addr) const
{
  return this->server_ep_ == addr;
}

Endpoint const &
PeerProcess::server_addr () const
{
  return this->server_ep_;
}

Endpoint const &
PeerProcess::last_client_addr () const
{
  return this->last_transport_->client_endpoint_;
}

bool
PeerProcess::is_server () const
{
  return this->is_server_role_;
}

size_t
PeerProcess::offset () const
{
  return this->origin_offset_;
}

void
PeerProcess::ssl (bool is_ssl)
{
  this->ssl_ = is_ssl;
}

void
PeerProcess::add_transport (Transport *t)
{
  this->last_transport_ = t;
  this->transports_.insert_tail (t);
}

Transport *
PeerProcess::last_transport ()
{
  return this->last_transport_;
}

Transport *
PeerProcess::find_transport (long handle)
{
  Transport *t {};
  for (ACE_DLList_Reverse_Iterator<Transport> i(this->transports_);
       !i.done();
       i.advance())
    {
      i.next(t);
      if (t->handle_ == handle)
        {
          return t;
        }
    }
  return nullptr;
}

void
PeerProcess::match_hosts (Session *session)
{
  // This method wants to find the host process that listens
  // on the server addr. But if the local side is the server
  // then this wants to find the remote based on the Transport
  // instance
  if (this->is_server_role_)
    {
      this->remote_ = session->find_host(this->server_ep_, true);
    }
  else
    {
      Transport *t {};
      this->transports_.get(t,0);
      if (t != nullptr)
      {
        this->remote_ = session->find_host(t->client_endpoint_, false);
      }
    }
}

char const *
PeerProcess::id () const
{
  if (this->remote_ != nullptr)
    {
      ACE_CString const &pname = this->remote_->proc_name();
      if (pname.length() > 0)
      {
        return pname.c_str();
      }
    }

  return this->ident_;
}

void
PeerProcess::split_filename (char *buffer, size_t len) const
{
  ACE_OS::snprintf (buffer, len, "%s.txt", this->ident_);
}

PeerObject *
PeerProcess::object_for (char const *oid, size_t len)
{
  PeerObject *po {};
  u_long key = ACE::hash_pjw (oid,len);
  int result = objects_.find(key, po);
  if (result == -1)
    {
      long index = static_cast<long>(objects_.current_size());
      char alias[20];
      std::sprintf (alias, "obj_%ld", index);
      po = new PeerObject(index, alias, this);
      objects_.bind(key, po);
      object_by_index_.bind (index, po);
    }
  return po;
}

Invocation *
PeerProcess::new_invocation (size_t req_id, Thread *thr)
{
  if (this->find_invocation (req_id, thr->active_handle()) != nullptr)
  {
    return nullptr;
  }
  Invocation *inv = new Invocation (this, thr, req_id);
  this->invocations_.insert_tail(inv);
  thr->add_invocation (inv);
  return inv;
}

Invocation *
PeerProcess::find_invocation (size_t req_id, long handle)
{
  Invocation *inv {};
  for (ACE_DLList_Reverse_Iterator<Invocation> i(this->invocations_);
       !i.done();
       i.advance())
    {
      i.next(inv);
      if (inv->request_id() == req_id &&
          inv->handle() == handle)
        {
          return inv;
        }
    }

  return nullptr;
}

Invocation *
PeerProcess::find_invocation_size (size_t len)
{
  Invocation *inv {};
  for (ACE_DLList_Reverse_Iterator<Invocation> i(this->invocations_);
       !i.done();
       i.advance())
    {
      i.next(inv);
      if (!inv->message_complete() && inv->expected_size() == len)
        {
          return inv;
        }
    }
  return nullptr;
}

void
PeerProcess::set_owner (HostProcess *hp)
{
  this->owner_ = hp;
}

HostProcess *
PeerProcess::owner ()
{
  return this->owner_;
}

void
PeerProcess::dump_summary (ostream &strm)
{
  size_t const num_transports = this->transports_.size();

  if (this->remote_)
    {
      strm << "  " << remote_->proc_name();
    }
  else
    {
      strm << "  peer process " << this->ident_;
    }
  strm << " is a ";
  if (this->ssl_)
    {
      strm << "secure ";
    }
  if (this->is_server_role_)
    {
      strm << "server at ";
    }
  else
    {
      strm << "client to ";
    }
  strm << this->server_ep_.host_ << ":" << this->server_ep_.port_ << endl;
  strm << "   ";
  if (this->first_time_.length())
  {
    strm << " first seen at " << this->first_time_;
  }

  strm << " with " << num_transports << " connections, ";
  strm << " referenced " << this->objects_.current_size()
       << " objects in " << this->invocations_.size() << " invocations";
  strm << endl;
  for (ACE_DLList_Iterator<Transport> i(this->transports_);
       !i.done();
       i.advance())
    {
      Transport *tran {};
      i.next(tran);
      strm << "    connection[" << tran->handle_ << "] ";
      strm << (tran->client_endpoint_.is_client() ? "to " : "from ");
      strm << tran->client_endpoint_.host_ << ":" << tran->client_endpoint_.port_;
      strm << " created line " << tran->open_offset_;
      if (tran->close_offset_)
      {
        strm << " closed line " << tran->close_offset_;
      }
      strm << endl;
    }
  strm << endl;
}

void
PeerProcess::dump_object_detail (ostream &strm)
{
  strm << this->objects_.current_size()
       << " Objects referenced";
  if (this->is_server_role_)
    {
      strm << " in ";
    }
  else
    {
      strm << " by ";
    }
  if (this->remote_)
    {
      strm << remote_->proc_name();
    }
  else
    {
      strm << "peer process " << this->ident_;
    }
  strm << ":" << endl;
  size_t count_inv {};
  for (ObjectByIndex::ITERATOR i = this->object_by_index_.begin();
       !i.done();
       i.advance())
    {
      ObjectByIndex::ENTRY *entry {};
      i.next (entry);
      PeerObject *obj = entry->item();
      obj->dump_detail (strm);
      count_inv += obj->num_invocations();
    }
  strm << "Total of  " << count_inv << " invocations "  << endl;
}

void
PeerProcess::dump_invocation_detail (ostream &strm)
{
  strm << "\n " << this->invocations_.size() << " Invocations ";
  strm << (this->is_server_role_ ? "to " : "from ");
  if (this->remote_)
    {
      strm << remote_->proc_name();
    }
  else
    {
      strm << "peer process " << this->ident_;
    }
  strm << ":" << endl;
  Invocation *inv {};
  bool show_handle = this->transports_.size() > 1;
  for (ACE_DLList_Iterator<Invocation> i(this->invocations_);
       !i.done();
       i.advance())
    {
      i.next(inv);
      inv->dump_detail(strm, 0, Invocation::Dump_Thread, show_handle);
    }
}
