#include "tao/corba.h"
#include "ace/Log_Msg.h"
#include "ace/Log_Msg_Backend.h"
#include "ace/Log_Record.h"
#include <array>
#include <memory>

ACE_TCHAR const *mykey = ACE_TEXT ("KEY");

class Backend : public ACE_Log_Msg_Backend
{
public:
  Backend ()
    : ok_ (false) {}
  Backend (Backend const &) = delete;
  Backend (Backend &&) = delete;
  Backend &operator= (Backend const &) = delete;
  Backend &operator= (Backend &&) = delete;

  int open (ACE_TCHAR const *logger_key) override;

  int reset () override;

  int close () override;

  ssize_t log (ACE_Log_Record &log_record) override;

  bool ok () const;

private:
  bool ok_ {};
};

int
Backend::open (ACE_TCHAR const *key)
{
  if (ACE_OS::strcmp (key, mykey) == 0)
  {
    this->ok_ = true;
  }
  return 0;
}

int
Backend::reset ()
{
  return 0;
}

int
Backend::close ()
{
  return 0;
}

ssize_t
Backend::log (ACE_Log_Record &)
{
  return 1;
}

bool
Backend::ok () const
{
  return this->ok_;
}

int ACE_TMAIN (int, ACE_TCHAR *argv[])
{
  Backend b {};
  ACE_Log_Msg_Backend *old_b = ACE_Log_Msg::msg_backend (std::addressof (b));

  ACE_LOG_MSG->set_flags (ACE_Log_Msg::CUSTOM);

  std::array<ACE_TCHAR *, 3> my_argv {};
  my_argv[0] = argv[0];
  my_argv[1] = const_cast<ACE_TCHAR *> (ACE_TEXT ("-ORBServiceConfigLoggerKey"));
  my_argv[2] = const_cast<ACE_TCHAR *> (mykey);
  int my_argc = 3;

  CORBA::ORB_var orb2_ = CORBA::ORB_init (my_argc, my_argv.data (), "ServerORB1");

  if (!b.ok ())
    {
      ACE_ERROR_RETURN ((LM_ERROR, "ERROR: Key not ok!\n"), 1);
    }

  // Reset the backend to avoid references to our soon-to-be-destroyed one.
  ACE_Log_Msg::msg_backend (old_b);

  return 0;
}
