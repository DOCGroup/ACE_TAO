// -*- C++ -*-
#include "tao/Exclusive_TMS.h"
#include "tao/Reply_Dispatcher.h"
#include "tao/Pluggable_Messaging_Utils.h"
#include "ace/Barrier.h"
#include "ace/Log_Msg.h"
#include "ace/Thread_Manager.h"
#include <atomic>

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

namespace
{
  /// Reply dispatcher counting the callbacks it receives.
  /// Number of destroyed Counting_Reply_Dispatcher instances.
  std::atomic<int> destroyed_dispatchers {};

  class Counting_Reply_Dispatcher : public TAO_Reply_Dispatcher
  {
  public:
    ~Counting_Reply_Dispatcher () override
    {
      ++destroyed_dispatchers;
    }

    int dispatch_reply (TAO_Pluggable_Reply_Params &) override
    {
      ++this->replies_;
      return 1;
    }

    void reply_timed_out () override
    {
      ++this->timeouts_;
    }

    void connection_closed () override
    {
      ++this->closes_;
    }

    int callbacks () const
    {
      return this->replies_ + this->timeouts_ + this->closes_;
    }

    std::atomic<int> replies_ {};
    std::atomic<int> timeouts_ {};
    std::atomic<int> closes_ {};
  };

  using Dispatcher_Ptr = ACE_Intrusive_Auto_Ptr<TAO_Reply_Dispatcher>;

  int
  expect (char const *scenario, bool condition)
  {
    if (!condition)
      {
        ACE_ERROR ((LM_ERROR, "(%P|%t) ERROR: %C failed\n", scenario));
        return 1;
      }

    ACE_DEBUG ((LM_DEBUG, "(%P|%t) %C passed\n", scenario));
    return 0;
  }

  int
  dispatch (TAO_Exclusive_TMS &tms, CORBA::ULong request_id)
  {
    TAO_Pluggable_Reply_Params params (nullptr);
    params.request_id_ = request_id;
    return tms.dispatch_reply (params);
  }

  /// Run the transport mux strategy without a transport, the
  /// transport is returned to the cache when idle_after_send() returns
  /// true.
  int
  test_tms ()
  {
    int result {};

    {
      // AMI request with a nil reply handler binds no dispatcher.
      TAO_Exclusive_TMS tms (nullptr);
      tms.bind_dispatcher (2, Dispatcher_Ptr ());
      result += expect ("nil dispatcher returned after send",
                        tms.idle_after_send ());
    }

    {
      // Reply after the send, the sender keeps the transport busy.
      TAO_Exclusive_TMS tms (nullptr);
      Counting_Reply_Dispatcher *rd = new Counting_Reply_Dispatcher;
      Dispatcher_Ptr const owner (rd, false);
      tms.bind_dispatcher (4, owner);
      result += expect ("bound dispatcher kept after send",
                        !tms.idle_after_send ());
      result += expect ("reply dispatched", dispatch (tms, 4) == 1);
      tms.reply_timed_out (4);
      result += expect ("timeout after reply ignored",
                        rd->replies_ == 1 && rd->timeouts_ == 0);
    }

    {
      // Reply before the send finished, the sender returns the
      // transport.
      TAO_Exclusive_TMS tms (nullptr);
      Counting_Reply_Dispatcher *rd = new Counting_Reply_Dispatcher;
      Dispatcher_Ptr const owner (rd, false);
      tms.bind_dispatcher (6, owner);
      dispatch (tms, 6);
      tms.idle_after_reply ();
      result += expect ("reply before send returned after send",
                        tms.idle_after_send ());
    }

    {
      // Timeout wins, a late reply and unbind find nothing.
      TAO_Exclusive_TMS tms (nullptr);
      Counting_Reply_Dispatcher *rd = new Counting_Reply_Dispatcher;
      Dispatcher_Ptr const owner (rd, false);
      tms.bind_dispatcher (8, owner);
      tms.reply_timed_out (8);
      result += expect ("late reply after timeout ignored",
                        dispatch (tms, 8) == 0);
      result += expect ("unbind after timeout fails",
                        tms.unbind_dispatcher (8) == -1);
      result += expect ("timeout dispatched once",
                        rd->timeouts_ == 1 && rd->replies_ == 0);
    }

    {
      // Unbind wins, f.i. when the reply timer couldn't be scheduled.
      TAO_Exclusive_TMS tms (nullptr);
      Counting_Reply_Dispatcher *rd = new Counting_Reply_Dispatcher;
      Dispatcher_Ptr const owner (rd, false);
      tms.bind_dispatcher (10, owner);
      result += expect ("unbind succeeds", tms.unbind_dispatcher (10) == 0);
      tms.reply_timed_out (10);
      result += expect ("callbacks after unbind ignored",
                        dispatch (tms, 10) == 0 && rd->callbacks () == 0);
    }

    {
      // Closing the connection takes the dispatcher, a later timeout
      // or reply can't claim the closed request anymore.
      TAO_Exclusive_TMS tms (nullptr);
      Counting_Reply_Dispatcher *rd = new Counting_Reply_Dispatcher;
      Dispatcher_Ptr owner (rd, false);
      tms.bind_dispatcher (12, owner);
      tms.connection_closed ();
      result += expect ("close leaves no request", !tms.has_request ());
      tms.reply_timed_out (12);
      result += expect ("callbacks after close ignored",
                        dispatch (tms, 12) == 0 &&
                        rd->closes_ == 1 && rd->callbacks () == 1);

      // The strategy doesn't keep a reference after the close, so
      // dropping ours destroys the dispatcher.
      int const destroyed = destroyed_dispatchers;
      owner.reset ();
      result += expect ("close drops the strategy reference",
                        destroyed_dispatchers == destroyed + 1);
    }

    return result;
  }

  /// State shared by the threads racing the reply and its timeout.
  struct Race
  {
    Race () : barrier_ (2) {}

    TAO_Exclusive_TMS tms_ {nullptr};
    ACE_Barrier barrier_;
    CORBA::ULong request_id_ {};
  };

  int const race_iterations = 2000;

  ACE_THR_FUNC_RETURN
  race_reply (void *arg)
  {
    Race *race = static_cast<Race *> (arg);
    for (int i = 0; i < race_iterations; ++i)
      {
        race->barrier_.wait ();
        dispatch (race->tms_, race->request_id_);
        race->barrier_.wait ();
      }
    return 0;
  }

  /// Race the reply against its timeout, exactly one of them has to
  /// reach the dispatcher.
  int
  test_race ()
  {
    Race race;

    if (ACE_Thread_Manager::instance ()->spawn (race_reply, &race) == -1)
      {
        ACE_ERROR_RETURN ((LM_ERROR,
                           "(%P|%t) ERROR: cannot spawn thread\n"),
                          1);
      }

    int errors {};
    for (int i = 0; i < race_iterations; ++i)
      {
        Counting_Reply_Dispatcher *rd = new Counting_Reply_Dispatcher;
        Dispatcher_Ptr const owner (rd, false);
        race.request_id_ = static_cast<CORBA::ULong> (2 * (i + 1));
        race.tms_.bind_dispatcher (race.request_id_, owner);

        race.barrier_.wait ();
        race.tms_.reply_timed_out (race.request_id_);
        race.barrier_.wait ();

        if (rd->callbacks () != 1)
          {
            ++errors;
          }
      }

    ACE_Thread_Manager::instance ()->wait ();

    return expect ("reply racing its timeout dispatched once", errors == 0);
  }
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  int result {};

  result += test_tms ();
  result += test_race ();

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
