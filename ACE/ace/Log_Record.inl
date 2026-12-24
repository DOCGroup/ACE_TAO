#include "ace/Global_Macros.h"
#include "ace/os_include/arpa/os_inet.h"
#include "ace/Time_Value.h"
#include "ace/OS_NS_string.h"

#if defined (ACE_HAS_ALLOC_HOOKS)
# include "ace/Malloc_Base.h"
#endif /* ACE_HAS_ALLOC_HOOKS */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_INLINE
ACE_Log_Record::~ACE_Log_Record ()
{
  if (this->msg_data_)
    {
#if defined (ACE_HAS_ALLOC_HOOKS)
      ACE_Allocator::instance()->free(this->msg_data_);
#else
      delete [] this->msg_data_;
#endif /* ACE_HAS_ALLOC_HOOKS */
    }
}

ACE_INLINE ACE_UINT32
ACE_Log_Record::type () const
{
  ACE_TRACE ("ACE_Log_Record::type");
  return this->type_;
}

ACE_INLINE void
ACE_Log_Record::category (ACE_Log_Category_TSS* t)
{
  ACE_TRACE ("ACE_Log_Record::category");
  this->category_ = t;
}

ACE_INLINE ACE_Log_Category_TSS*
ACE_Log_Record::category () const
{
  ACE_TRACE ("ACE_Log_Record::category");
  return this->category_;
}

ACE_INLINE void
ACE_Log_Record::type (ACE_UINT32 t)
{
  ACE_TRACE ("ACE_Log_Record::type");
  this->type_ = t;
}

ACE_INLINE long
ACE_Log_Record::length () const
{
  ACE_TRACE ("ACE_Log_Record::length");
  return static_cast<long> (this->length_);
}

ACE_INLINE void
ACE_Log_Record::length (long l)
{
  ACE_TRACE ("ACE_Log_Record::length");
  this->length_ = static_cast<ACE_UINT32> (l);
}

ACE_INLINE ACE_Time_Value
ACE_Log_Record::time_stamp () const
{
  ACE_TRACE ("ACE_Log_Record::time_stamp");
  return ACE_Time_Value (this->secs_, static_cast<long> (this->usecs_));
}

ACE_INLINE void
ACE_Log_Record::time_stamp (ACE_Time_Value const &ts)
{
  ACE_TRACE ("ACE_Log_Record::time_stamp");
  this->secs_ = ts.sec ();
  this->usecs_ = static_cast<ACE_UINT32> (ts.usec ());
}

ACE_INLINE long
ACE_Log_Record::pid () const
{
  ACE_TRACE ("ACE_Log_Record::pid");
  return static_cast<long> (this->pid_);
}

ACE_INLINE void
ACE_Log_Record::pid (long p)
{
  ACE_TRACE ("ACE_Log_Record::pid");
  this->pid_ = static_cast<ACE_UINT32> (p);
}

ACE_INLINE ACE_TCHAR const *
ACE_Log_Record::msg_data () const
{
  ACE_TRACE ("ACE_Log_Record::msg_data");
  return this->msg_data_;
}

ACE_INLINE size_t
ACE_Log_Record::msg_data_len () const
{
  ACE_TRACE ("ACE_Log_Record::msg_data_len");
  return ACE_OS::strlen (this->msg_data_) + 1;
}

ACE_END_VERSIONED_NAMESPACE_DECL
