#ifndef LOGGERI_H_
#define LOGGERI_H_

#include "LoggerS.h"
#include "ace/String_Base.h"
#include <fstream>

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

class  Logger_i : public virtual POA_Logger
{
public:
  Logger_i ();
  virtual ~Logger_i ();
private:
  ofstream log_file;      // Output file stream to which messages are logged.
  /// Needed for creating a time stamp.
  time_t log_time;
  /// The time stamp string.
  ACE_TString log_time_string;

virtual CORBA::Boolean log_message (const char * message);
};
#endif /* LOGGERI_H_  */

