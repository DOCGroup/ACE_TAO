/**
 *  @file Log_Record.h
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */

// These need to go outside of the #ifdef to avoid problems with
// circular dependencies...

#include "ace/Log_Priority.h"

#ifndef ACE_LOG_RECORD_H
#define ACE_LOG_RECORD_H
#include /**/ "ace/pre.h"

#include /**/ "ace/ACE_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Default_Constants.h"
#include "ace/Basic_Types.h"
#include "ace/iosfwd.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

class ACE_Time_Value;
class ACE_Log_Category_TSS;

/// Defines the structure of an ACE logging record.
class ACE_Export ACE_Log_Record
{
public:
  ACE_Log_Record (ACE_Log_Record const&) = delete;
  ACE_Log_Record& operator= (ACE_Log_Record const&) = delete;
  ACE_Log_Record (ACE_Log_Record&&) = delete;
  ACE_Log_Record& operator= (ACE_Log_Record&& rhs) = delete;
  /// Maximum size of a logging message.
  static constexpr int MAXLOGMSGLEN = ACE_MAXLOGMSGLEN+1;

  /// Most restrictive alignment.
  static constexpr int ALIGN_WORDB = 8;

  /// Size used by verbose mode.
  /// 20 (date) + 15 (host_name) + 10 (pid) + 10 (type)
  ///           + 4 (@) ... + ? (progname)
  static constexpr int VERBOSE_LEN = 128;

  /// Maximum size of a logging message with the verbose headers
  static constexpr int MAXVERBOSELOGMSGLEN = VERBOSE_LEN + MAXLOGMSGLEN;

  /// @name Initialization
  /// @{
  /**
   * Create a Log_Record and set its priority, time stamp, and
   * process id.
   */
  ACE_Log_Record ();
  ACE_Log_Record (ACE_Log_Priority lp,
                  time_t time_stamp,
                  long pid);
  ACE_Log_Record (ACE_Log_Priority lp,
                  ACE_Time_Value const &time_stamp,
                  long pid);
  /// @}
  ~ACE_Log_Record ();

  /// Write the contents of the logging record to the appropriate
  /// FILE if the corresponding type is enabled.
  int print (ACE_TCHAR const host_name[],
             u_long verbose_flag,
#if !defined (ACE_LACKS_STDERR)
             FILE *fp = stderr);
#else
             FILE *fp);
#endif /* ACE_LACKS_STDERR */

#if !defined (ACE_LACKS_IOSTREAM_TOTALLY)
  /// Write the contents of the logging record to the appropriate
  /// @a stream if the corresponding type is enabled.
  int print (ACE_TCHAR const host_name[],
             u_long verbose_flag,
             ACE_OSTREAM_TYPE &stream);
#endif /* ! ACE_LACKS_IOSTREAM_TOTALLY */

  int format_msg (ACE_TCHAR const host_name[],
                  u_long verbose_flag,
                  ACE_TCHAR *verbose_msg,
                  size_t verbose_msg_size);

  /**
   * Returns a character array with the string form of the
   * ACE_Log_Priority parameter.  This is used for the verbose
   * printing format.
   */
  static ACE_TCHAR const *priority_name (ACE_Log_Priority p);

  /// IMPORTANT: @a name must be a statically allocated ACE_TCHAR const *
  static void priority_name (ACE_Log_Priority p, ACE_TCHAR const *name);

  /// Get the type of the Log_Record.
  ACE_UINT32 type () const;

  /// Set the type of the Log_Record.
  void type (ACE_UINT32);

  /// Get the category of the Log_Record.
  ACE_Log_Category_TSS* category () const;
  /// Set the category of the Log_Record.
  void category (ACE_Log_Category_TSS*);

  /**
   * Get the priority of the Log_Record @c type_.  This is computed
   * as the base 2 logarithm of @c type_ (which must be a power of 2,
   * as defined by the enums in ACE_Log_Priority).
   */
  u_long priority () const;

  /// Set the priority of the Log_Record @c type_ (which must be a
  /// power of 2, as defined by the enums in ACE_Log_Priority).
  void priority (u_long num);

  /// Get the total length of the Log_Record, which includes the
  /// size of the various data member fields.
  long length () const;

  /// Set the total length of the Log_Record, which needs to account for
  /// the size of the various data member fields.
  void length (long);

  /// Get the time stamp of the Log_Record.
  ACE_Time_Value time_stamp () const;

  /// Set the time stamp of the Log_Record.
  void time_stamp (ACE_Time_Value const &ts);

  /// Get the process id of the Log_Record.
  long pid () const;

  /// Set the process id of the Log_Record.
  void pid (long);

  /// Get the message data of the Log_Record.
  ACE_TCHAR const *msg_data () const;

  /// Set the message data of the record. If @a data is longer than the
  /// current msg_data_ buffer, a new msg_data_ buffer is allocated to
  /// fit. If such a reallocation fails, this method returns -1, else 0.
  int msg_data (ACE_TCHAR const *data);

  /// Get the size of the message data of the Log_Record, including
  /// a byte for the NUL.
  size_t msg_data_len () const;

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  /// Round up to the alignment restrictions.
  void round_up ();

  /**
   * Total length of the logging record in bytes.  This field *must*
   * come first in order for various IPC framing mechanisms to work
   * correctly.  In addition, the field must be an ACE_INT32 in order
   * to be passed portable across platforms.
   */
  ACE_INT32 length_ {};

  /// Type of logging record.
  ACE_UINT32 type_ {};

  /// Time that the logging record was generated.
  time_t secs_ {};
  ACE_UINT32 usecs_ {};

  /// Id of process that generated the logging record.
  ACE_UINT32 pid_ {};

  /// Heap-allocated logging record data.
  ACE_TCHAR *msg_data_ {};

  /// Allocated size of msg_data_ in ACE_TCHARs
  size_t msg_data_size_ {};

  ACE_Log_Category_TSS* category_ {};

  ACE_Log_Record (ACE_Log_Record const &) = delete;
  ACE_Log_Record &operator= (ACE_Log_Record const &) = delete;
  ACE_Log_Record (ACE_Log_Record &&) = delete;
  ACE_Log_Record &operator= (ACE_Log_Record &&) = delete;
};

// Forward decls.
class ACE_InputCDR;
class ACE_OutputCDR;

/// iostream operators for ACE_Log_Record.
ACE_Export int operator>> (ACE_InputCDR &cdr, ACE_Log_Record &log_record);
ACE_Export int operator<< (ACE_OutputCDR &cdr, ACE_Log_Record const &log_record);

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/Log_Record.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif /* ACE_LOG_RECORD_H */
