// -*- C++ -*-
#include "tao/Exclusive_TMS.h"
#include "ace/Log_Msg.h"

namespace
{
  /// Count how often the transport is returned to the cache.
  int idle_count {};

  void
  send_done (TAO_Exclusive_TMS_Idle_State &state)
  {
    if (state.send_done ())
      {
        ++idle_count;
      }
  }

  void
  reply_done (TAO_Exclusive_TMS_Idle_State &state)
  {
    if (state.reply_done ())
      {
        ++idle_count;
      }
  }

  int
  check (char const *scenario, int expected)
  {
    int const count = idle_count;
    idle_count = 0;

    if (count != expected)
      {
        ACE_ERROR ((LM_ERROR,
                    "(%P|%t) ERROR: %C returned the transport %d times, "
                    "expected %d\n",
                    scenario, count, expected));
        return 1;
      }

    ACE_DEBUG ((LM_DEBUG,
                "(%P|%t) %C returned the transport %d times\n",
                scenario, count));
    return 0;
  }
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  int result {};

  {
    // Synchronous twoway or an asynchronous reply after the send
    // finished, the reply returns the transport.
    TAO_Exclusive_TMS_Idle_State state;
    state.bind ();
    send_done (state);
    result += check ("send before reply, after send", 0);
    reply_done (state);
    result += check ("send before reply, after reply", 1);
  }

  {
    // An asynchronous reply handled before the sender finished, the
    // sender returns the transport.
    TAO_Exclusive_TMS_Idle_State state;
    state.bind ();
    reply_done (state);
    result += check ("reply before send, after reply", 0);
    send_done (state);
    result += check ("reply before send, after send", 1);
  }

  {
    // Request without a reply dispatcher, f.i. a oneway.
    TAO_Exclusive_TMS_Idle_State state;
    send_done (state);
    result += check ("send without dispatcher", 1);
  }

  {
    // The dispatcher is unbound after the send, f.i. when the reply
    // timer couldn't be scheduled, the caller returns the transport.
    TAO_Exclusive_TMS_Idle_State state;
    state.bind ();
    send_done (state);
    state.unbind ();
    reply_done (state);
    result += check ("unbind after send", 1);
  }

  {
    // A failed request unbinds its dispatcher, the next oneway on the
    // same transport is returned right away.
    TAO_Exclusive_TMS_Idle_State state;
    state.bind ();
    state.unbind ();
    send_done (state);
    result += check ("oneway after unbound request", 1);
  }

  {
    // Two subsequent requests, each in another completion order, are
    // each returned once.
    TAO_Exclusive_TMS_Idle_State state;
    state.bind ();
    send_done (state);
    reply_done (state);
    state.bind ();
    reply_done (state);
    send_done (state);
    result += check ("subsequent requests", 2);
  }

  if (result == 0)
    {
      ACE_DEBUG ((LM_DEBUG, "(%P|%t) test passed\n"));
    }

  return result;
}
