#ifndef LOG_WALKER_SESSION_H
#define LOG_WALKER_SESSION_H

#include "ace/Hash_Map_Manager.h"
#include "ace/RB_Tree.h"
#include "ace/Functor.h"
#include "ace/SString.h"
#include "ace/Synch.h"

class Log;
class HostProcess;
class Endpoint;

using Processes = ACE_RB_Tree<long, HostProcess *, ACE_Less_Than<long>, ACE_Null_Mutex>;
using Procs_By_Name = ACE_RB_Tree<ACE_CString, HostProcess *, ACE_Less_Than<ACE_CString>, ACE_Null_Mutex>;
using AltAddresses = ACE_Hash_Map_Manager<ACE_CString const, ACE_CString, ACE_Null_Mutex>;

class Session
{
public:
  Session ();

  ~Session ();

  void add_process (HostProcess *proc);
  HostProcess *find_process (long pid);
  HostProcess *find_host (Endpoint const &endpoint, bool server);
  void reconcile ();

  static bool set_tao_version (ACE_TCHAR const *str);
  static long tao_version ();
  static void alternate_address (char const *string);
  static bool is_equivalent (ACE_CString const &primary,
                             ACE_CString const &alternate);
  void default_service (char const *string);

  void make_dir (char const * ,bool );
  void outfile (char const * );

  bool has_dir () const;
  bool has_outfile () const;

  void dump ();
  ostream * stream_for (ostream *old,
                        HostProcess *hp = nullptr,
                        char const *sub = nullptr,
                        char const *detail = nullptr);

private:
  HostProcess *find_host_i (Endpoint const &endpoint, bool server);

  Processes processes_;
  Procs_By_Name procs_by_name_;
  ACE_CString base_dir_;
  ACE_CString outfile_;
  bool split_details_;
  static long tao_version_;
  static AltAddresses alt_addrs_;
};

#endif // LOG_WALKER_SESSION_H
