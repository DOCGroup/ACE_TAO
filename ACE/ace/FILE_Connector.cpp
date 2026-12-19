#include "ace/FILE_Connector.h"
#include "ace/Handle_Ops.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_unistd.h"
#include "ace/OS_Errno.h"
#if defined (ACE_HAS_ALLOC_HOOKS)
# include "ace/Malloc_Base.h"
#endif /* ACE_HAS_ALLOC_HOOKS */

#if !defined (__ACE_INLINE__)
#include "ace/FILE_Connector.inl"
#endif /* __ACE_INLINE__ */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_ALLOC_HOOK_DEFINE(ACE_FILE_Connector)

void
ACE_FILE_Connector::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_FILE_Connector::dump");

  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  ACELIB_DEBUG ((LM_DEBUG,  ACE_TEXT ("\n")));
  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

ACE_FILE_Connector::ACE_FILE_Connector ()
{
  ACE_TRACE ("ACE_FILE_Connector::ACE_FILE_Connector");
}

int
ACE_FILE_Connector::connect (ACE_FILE_IO &new_io,
                             ACE_FILE_Addr const &remote_sap,
                             ACE_Time_Value *timeout,
                             ACE_Addr const &,
                             int,
                             int flags,
                             int perms)
{
  ACE_TRACE ("ACE_FILE_Connector::connect");
  ACE_ASSERT (new_io.get_handle () == ACE_INVALID_HANDLE);

  if (static_cast<ACE_Addr const &> (remote_sap) == ACE_Addr::sap_any)
    {
      // mkstemp creates and opens the file in one operation.
      ACE_TCHAR filename[] = ACE_TEXT ("ace-file-XXXXXX");
      ACE_HANDLE const handle = ACE_OS::mkstemp (filename);
      if (handle == ACE_INVALID_HANDLE)
        {
          return -1;
        }
      if (new_io.addr_.set (filename) != 0)
        {
          ACE_Errno_Guard const guard (errno);
          ACE_OS::close (handle);
          ACE_OS::unlink (filename);
          return -1;
        }
      new_io.set_handle (handle);
      return 0;
    }

  new_io.addr_ = remote_sap;
  ACE_HANDLE const handle = ACE::handle_timed_open (timeout, new_io.addr_.get_path_name (), flags, perms);
  new_io.set_handle (handle);
  return handle == ACE_INVALID_HANDLE ? -1 : 0;
}

ACE_END_VERSIONED_NAMESPACE_DECL
