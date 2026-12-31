/**
 *  @file Basic_Log_Test.h
 *  @brief An test of using the Basic_Logging_Service
 *  @author D A Hanvey (d.hanvey@qub.ac.uk)
 */

#ifndef TAO_BASIC_LOG_TEST_H
#define TAO_BASIC_LOG_TEST_H

#include "orbsvcs/DsLogAdminC.h"
#include "orbsvcs/CosNamingC.h"

/// Tests the BasicLog interface by exercising operations on
/// `DsLogAdmin::BasicLog`.
class BasicLog_Test
{
 public:
  BasicLog_Test &operator= (BasicLog_Test const &) = delete;
  static constexpr CORBA::ULongLong MAX_LOG_SIZE = 8192;

  BasicLog_Test();
  ~BasicLog_Test();
  BasicLog_Test (BasicLog_Test &&) = delete;
  BasicLog_Test &operator= (BasicLog_Test &&) = delete;

  int init (int argc, ACE_TCHAR *argv[]);

  /// Creates the log used by the other tests.
  int test_CreateLog (CORBA::ULongLong maxSize = MAX_LOG_SIZE);

  int display_records ();

  int delete_records (CORBA::ULongLong numberOfRecords);

  /// Tests LogAction halt and wrap behavior, including overflow handling,
  /// record count, and availability status.
  int test_LogAction ();

  /// Verifies that a locked log rejects writes with LogLocked.
  int test_adminState ();

  /// Verifies that a maximum size below the current log size raises InvalidParam,
  /// then increases the maximum size and attempts another write.
  int test_logSize();

  /// Checks the record count before and after compaction at the specified
  /// record lifetime, then restores the original lifetime.
  int test_logCompaction(CORBA::ULong record_life = 1);

  /// Writes records and retrieves them forwards and backwards, directly and
  /// through an iterator.
  int test_retrieval(CORBA::ULong numberOfRecordsToWrite = 1000);

  /// Writes records using an NVList and compares them with query results.
  int test_query(CORBA::ULong numberOfRecords  = 1000);

  /// Destroys the log and verifies that it can no longer be written to.
  int test_log_destroy();

  int test_week_mask();

  int test_capacity_alarm_threshold();

private:
  // not implemented

  BasicLog_Test(BasicLog_Test const&);

  int
    init_factory ();

  /// Parses the command-line arguments.
  int parse_args (int argc, ACE_TCHAR *argv[]);

  /// Writes records until the log is full.
  int write_records(CORBA::ULongLong numberOfRecordsToWrite);
  // writes enough records to fill the log. Default write enough to fill log. Hopefully, not infinite.

  void
    resolve_basic_factory ();
  // resolve log factory

  void
    resolve_naming_service ();
  // resolve nameing service

  void
    destroy_log();
  // destroys the is log is it exists

  int argc_;
  ACE_TCHAR **argv_;
  // command line

  char* logServiceIor_;

  DsLogAdmin::BasicLog_var basicLog_;
  // the log used for all of the test

  DsLogAdmin::BasicLogFactory_var factory_;
  // pointer to logging factory

  CORBA::ORB_var orb_;
  // pointer to the ORB

  CosNaming::NamingContext_var naming_context_;
  // naming context

  static char const* basic_log_factory_name_;

  static char const* naming_service_name_;
  // strings for log factory and naming service
};

#endif  /* TAO_BASIC_LOG_TEST_H */
