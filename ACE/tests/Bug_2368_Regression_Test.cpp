/**
 * @file Bug_2368_Regression_Test.cpp
 *
 * @brief Reproduces the problems reported in bug 2368:
 *   https://github.com/DOCGroup/bugzilla/issues/2368
 *
 * @author Johnny Willemsen  <jwillemsen@remedy.nl>
 */

#include "test_config.h"
#include "ace/Service_Config.h"
#include "ace/Reactor.h"
#include "ace/Log_Msg.h"
#include "ace/Signal.h"

#include <memory>

static bool handleA_close_called = false;
static bool handleB_close_called = false;

class My_HandlerA : public ACE_Event_Handler
{
public:
  int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override
  {
    ACE_DEBUG ((LM_DEBUG,
                "Handle close called\n"));
    handleA_close_called = true;

    return 0;
  }

  int handle_signal (int, siginfo_t *, ucontext_t *) override
  {
    ACE_DEBUG ((LM_DEBUG,
                "Handle signal called\n"));

    return 0;
  }
};

class My_HandlerB : public ACE_Event_Handler
{
public:
  int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override
  {
    ACE_DEBUG ((LM_DEBUG,
                "Handle close called\n"));
    handleB_close_called = true;

    return 0;
  }

  int handle_signal (int, siginfo_t *, ucontext_t *) override
  {
    ACE_DEBUG ((LM_DEBUG,
                "Handle signal called\n"));

    return 0;
  }
};

int
run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("Bug_2368_Regression_Test"));

  My_HandlerA my_handlerA;
  My_HandlerB my_handlerB;

  // Set up an ACE signal handler.
  if (ACE_Reactor::instance ()->register_handler
      (SIGINT,
       std::addressof (my_handlerA)) == -1)
    {
      ACE_ERROR ((LM_DEBUG,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("register_handlerA")));
    }

  if (ACE_Reactor::instance ()->register_handler
      (SIGTERM,
       std::addressof (my_handlerB)) == -1)
    {
      ACE_ERROR ((LM_DEBUG,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("register_handlerB")));
    }

  ACE_Sig_Action *new_disp {};
  if (ACE_Reactor::instance ()->remove_handler
      (SIGINT,
       new_disp) == -1)
    {
      ACE_ERROR ((LM_DEBUG,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("remove_handlerB")));
    }

  if (ACE_Reactor::instance ()->close () == -1)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("close")));
    }

  if (!handleA_close_called)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Handle close hasn't been called for A.\n")));
    }

  if (!handleB_close_called)
    {
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Handle close hasn't been called for B.\n")));
    }

  ACE_END_TEST;

  return 0;
}
