#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_string.h"
#include <cstring>
#include "URL_Visitor.h"
#include "Options.h"
#include "HTTP_URL.h"
#include <memory>

ACE_URL_Addr const &
HTTP_URL::url_addr () const
{
  return this->url_addr_;
}

HTTP_URL::HTTP_URL (ACE_URL_Addr const &url_addr,
                    HTTP_URL *cp)
  : url_addr_ (url_addr),
    containing_page_ (cp == nullptr ? this : cp)
{
  ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("HTTP_URL %s\n"), url_addr.addr_to_string ()));
}

ssize_t
HTTP_URL::send_request ()
{
  size_t const commandsize =
    ACE_OS::strlen (this->url_addr ().get_path_name ())
    + ACE_OS::strlen (this->url_addr ().get_host_name ())
    + 20 // Extra
    + 1 // NUL byte
    + 16; // Protocol filler...

  char *command {};
  ACE_NEW_RETURN (command,
                  char[commandsize],
                  -1);

  // Ensure that the <command> memory is deallocated.
  std::unique_ptr<char[]> cmd_ptr (command);

  ACE_OS::sprintf (cmd_ptr.get (),
                   "GET /%s HTTP/1.1\r\n",
                   ACE_TEXT_ALWAYS_CHAR (this->url_addr ().get_path_name ()));

  // Send the GET command to the connected server.
  if (this->stream ().send_n (cmd_ptr.get (),
                              std::strlen (cmd_ptr.get ()),
                              const_cast<ACE_Time_Value *>
                                (OPTIONS::instance ()->timeout ()))  > 0)
    {
      ACE_OS::sprintf (cmd_ptr.get (),
                       "Host: %s\r\n\r\n",
                       this->url_addr ().get_host_name ());

      // The complete Host header must be sent.
      ssize_t const retval =
        this->stream ().send_n (cmd_ptr.get (),
                                std::strlen (cmd_ptr.get ()),
                                const_cast<ACE_Time_Value *>
                                  (OPTIONS::instance ()->timeout ()));
      this->stream ().svc_handler ()->idle (0);
      if (retval <= 0)
        {
          return -1;
        }
      else
        return retval;
    }
  else
    {
      return -1;
    }
}

int
HTTP_URL::accept (URL_Visitor *visitor)
{
  // This is part of the visitor pattern.
  return visitor->visit (*this);
}

int
HTTP_URL::destroy ()
{
  delete this;
  return 0;
}
