/**
 *  @file Object_Manager_Base.h
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 *  @author Jesper S. M|ller<stophph@diku.dk>
 *  @author and a cast of thousands...
 */

#ifndef ACE_OBJECT_MANAGER_BASE_H
#define ACE_OBJECT_MANAGER_BASE_H
#include /**/ "ace/pre.h"

#include /**/ "ace/config-lite.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include /**/ "ace/ACE_export.h"
#include "ace/Cleanup.h"
#include "ace/os_include/sys/os_types.h"
#include "ace/os_include/os_signal.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

class ACE_Object_Manager;
class ACE_OS_Object_Manager_Manager;
class ACE_TSS_Cleanup;
class ACE_TSS_Emulation;
class ACE_Log_Msg;
class ACE_Thread_Hook;

/**
 * @class ACE_Object_Manager_Base
 *
 * @brief Base class for ACE_Object_Manager(s).
 *
 * Encapsulates the most useful ACE_Object_Manager data structures.
 */
class ACE_Export ACE_Object_Manager_Base
{
protected:
  ACE_Object_Manager_Base ();
  virtual ~ACE_Object_Manager_Base ();

public:
  ACE_Object_Manager_Base (ACE_Object_Manager_Base const &) = delete;
  ACE_Object_Manager_Base &operator= (ACE_Object_Manager_Base const &) = delete;
  ACE_Object_Manager_Base (ACE_Object_Manager_Base &&) = delete;
  ACE_Object_Manager_Base &operator= (ACE_Object_Manager_Base &&) = delete;
  /**
   * Explicitly initialize.  Returns 0 on success, -1 on failure due
   * to dynamic allocation failure (in which case errno is set to
   * ENOMEM), or 1 if it had already been called.
   */
  virtual int init () = 0;

  /**
   * Explicitly destroy.  Returns 0 on success, -1 on failure because
   * the number of fini () calls hasn't reached the number of init ()
   * calls, or 1 if it had already been called.
   */
  virtual int fini () = 0;

  enum Object_Manager_State
    {
      OBJ_MAN_UNINITIALIZED = 0,
      OBJ_MAN_INITIALIZING,
      OBJ_MAN_INITIALIZED,
      OBJ_MAN_SHUTTING_DOWN,
      OBJ_MAN_SHUT_DOWN
    };

protected:
  /**
   * Returns true before ACE_Object_Manager_Base has been constructed.
   * This flag can be used to determine if the program is constructing
   * static objects.  If no static object spawns any threads, the
   * program will be single-threaded when this flag returns true.  (Note
   * that the program still might construct some static objects when
   * this flag returns false, if ACE_HAS_NONSTATIC_OBJECT_MANAGER is not
   * defined.)
   */
  bool starting_up_i ();

  /**
   * Returns true after ACE_Object_Manager_Base has been destroyed.  This
   * flag can be used to determine if the program is in the midst of
   * destroying static objects.  (Note that the program might destroy
   * some static objects before this flag can return false, if
   * ACE_HAS_NONSTATIC_OBJECT_MANAGER is not defined.)
   */
  bool shutting_down_i ();

  /// State of the Object_Manager;
  Object_Manager_State object_manager_state_ {OBJ_MAN_UNINITIALIZED};

  /**
   * Flag indicating whether the ACE_Object_Manager was dynamically
   * allocated by ACE. (If is was dynamically allocated by the
   * application, then the application is responsible for destroying
   * it.)
   */
  bool dynamically_allocated_ {};

  /// Link to next Object_Manager, for chaining.
  ACE_Object_Manager_Base *next_ {};
private:
  ACE_Object_Manager_Base (const ACE_Object_Manager_Base &) = delete;
  ACE_Object_Manager_Base &operator= (const ACE_Object_Manager_Base &) = delete;
  ACE_Object_Manager_Base (ACE_Object_Manager_Base &&) = delete;
  ACE_Object_Manager_Base &operator= (ACE_Object_Manager_Base &&) = delete;
};

extern "C"
void ACE_OS_Object_Manager_Internal_Exit_Hook ();

// @@ This forward declaration should go away.
class ACE_Log_Msg;

class ACE_Export ACE_OS_Object_Manager : public ACE_Object_Manager_Base
{
public:
  ACE_ALLOC_HOOK_DECLARE;

  /// Explicitly initialize.
  int init () override;

  /// Explicitly destroy.
  int fini () override;

  /**
   * Returns true before the ACE_OS_Object_Manager has been
   * constructed.  See @c ACE_Object_Manager::starting_up for more
   * information.
   */
  static bool starting_up ();

  /// Returns 1 after the ACE_OS_Object_Manager has been destroyed.
  /// See @c ACE_Object_Manager::shutting_down for more information.
  static bool shutting_down ();

  /// Unique identifiers for preallocated objects.
  enum Preallocated_Object
    {
# if defined (ACE_MT_SAFE) && (ACE_MT_SAFE != 0)
      ACE_OS_MONITOR_LOCK,
      ACE_TSS_CLEANUP_LOCK,
      ACE_LOG_MSG_INSTANCE_LOCK,
#   if defined (ACE_HAS_TSS_EMULATION)
      ACE_TSS_KEY_LOCK,
#     if defined (ACE_HAS_THREAD_SPECIFIC_STORAGE)
      ACE_TSS_BASE_LOCK,
#     endif /* ACE_HAS_THREAD_SPECIFIC_STORAGE */
#   endif /* ACE_HAS_TSS_EMULATION */
# else
      // Without ACE_MT_SAFE, There are no preallocated objects.  Make
      // sure that the preallocated_array size is at least one by
      // declaring this dummy . . .
      ACE_OS_EMPTY_PREALLOCATED_OBJECT,
# endif /* ACE_MT_SAFE */

      /// This enum value must be last!
      ACE_OS_PREALLOCATED_OBJECTS
    };

  /// Accesses a default signal set used, for example, in
  /// ACE_Sig_Guard methods.
  static sigset_t *default_mask ();

  /// Returns the current thread hook for the process.
  static ACE_Thread_Hook *thread_hook ();

  /// Returns the existing thread hook and assign a @c new_thread_hook.
  static ACE_Thread_Hook *thread_hook (ACE_Thread_Hook *new_thread_hook);

#if defined (ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS)
  /// Get/Set TSS exception action.
  static ACE_SEH_EXCEPT_HANDLER seh_except_selector ();
  static ACE_SEH_EXCEPT_HANDLER seh_except_selector (ACE_SEH_EXCEPT_HANDLER);

  static ACE_SEH_EXCEPT_HANDLER seh_except_handler ();
  static ACE_SEH_EXCEPT_HANDLER seh_except_handler (ACE_SEH_EXCEPT_HANDLER);
#endif /* ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS */

public:
  /// These remain public so ACE_Object_Manager can be constructed and
  /// destroyed in @c main when @c ACE_HAS_NONSTATIC_OBJECT_MANAGER is enabled.
  ACE_OS_Object_Manager ();
  ~ACE_OS_Object_Manager () override;

  /// Accessor to singleton instance.
  static ACE_OS_Object_Manager *instance ();

  /// For @c ACE_OS::atexit support.
  int at_exit (ACE_EXIT_HOOK func, char const * name = nullptr);

//private:
  /// Singleton instance pointer.
  static ACE_OS_Object_Manager *instance_;

  /// Table of preallocated objects.
  static void *preallocated_object[ACE_OS_PREALLOCATED_OBJECTS];

  /// Default signal set used, for example, in ACE_Sig_Guard.
  sigset_t *default_mask_ {};

  /// Thread hook that's used by this process.
  ACE_Thread_Hook *thread_hook_ {};

  /// For at_exit support.
  ACE_OS_Exit_Info exit_info_;

#if defined (ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS)
  /// These handlers determine how a thread handles win32 structured
  /// exception.
  ACE_SEH_EXCEPT_HANDLER seh_except_selector_;
  ACE_SEH_EXCEPT_HANDLER seh_except_handler_;
#endif /* ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS */

  /// For use by init () and fini (), to consolidate error reporting.
  static void print_error_message (unsigned int line_number, ACE_TCHAR const *message);

  /// This class is for internal use by ACE_OS, etc., only.
  friend class ACE_Object_Manager;
  friend class ACE_OS_Object_Manager_Manager;
  friend class ACE_TSS_Cleanup;
  friend class ACE_TSS_Emulation;
  friend class ACE_Log_Msg;
  friend void ACE_OS_Object_Manager_Internal_Exit_Hook ();
};

ACE_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* ACE_OBJECT_MANAGER_BASE_H */
