#ifndef JAWS_ASYNCH_IO_HELPERS_H
#define JAWS_ASYNCH_IO_HELPERS_H

#include "ace/Asynch_IO.h"
#include "ace/Singleton.h"

#include "jaws3/Jaws_IO.h"
#include "jaws3/Event_Result.h"
#include "jaws3/Event_Completer.h"

class JAWS_Asynch_IO;

/// Adapts a JAWS_Event_Completer to ACE_Handler.
///
/// Included conditionally by jaws3/Asynch_IO.cpp when the platform supports
/// POSIX or Win32 asynchronous I/O.
class JAWS_EC_AH_Adapter : public ACE_Handler
{
public:
  static JAWS_EC_AH_Adapter * make (JAWS_Event_Completer *);

  void handle_read_stream (ACE_Asynch_Read_Stream::Result const &result) override;

  void handle_write_stream (ACE_Asynch_Write_Stream::Result const &result) override;

  void handle_transmit_file (ACE_Asynch_Transmit_File::Result const &result) override;

private:
  JAWS_EC_AH_Adapter (JAWS_Event_Completer *completer)
    : completer_ (completer)
  {
  }

protected:
  JAWS_Event_Result make_io_result ( ACE_Asynch_Result const &result
                                   , JAWS_Event_Result::JE_REASON reason_ok
                                   , JAWS_Event_Result::JE_REASON reason_fail
                                   );

private:
  JAWS_Event_Completer *completer_;
};

#endif /* JAWS_ASYNCH_IO_HELPERS_H */
