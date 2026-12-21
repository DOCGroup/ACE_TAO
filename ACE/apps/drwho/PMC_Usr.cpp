#include "Options.h"
#include "SL_Client.h"
#include "PMC_Usr.h"
#include "ace/ACE.h"
#include "ace/Log_Msg.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_unistd.h"
#include "ace/OS_Memory.h"

int
PMC_Usr::encode (char *packet, int &packet_length)
{
  if (Options::get_opt (Options::DEBUGGING))
    {
      ACE_DEBUG ((LM_DEBUG,
                  "in PMC_Usr::encode"));
    }

  Search_Struct *lookup {};
  ACE_NEW_RETURN (lookup, SL_Client (this->usr_name), -1);
  this->ss.reset (lookup);

  drwho_set_packet_type (packet, Options::PROTO_USR);

  char *buf_ptr = drwho_skip_packet_type (packet);

  buf_ptr = ACE_OS::strecpy (buf_ptr,
                             this->get_next_friend ()->get_login ());

  packet_length = buf_ptr - packet;

  if (Options::get_opt (Options::DEBUGGING))
    {
      ACE_DEBUG ((LM_DEBUG,
                  "packet_length = %d\n",
                  packet_length));
      ACE_OS::write (ACE_STDERR, packet, packet_length);
      ACE_DEBUG ((LM_DEBUG,
                  "\n"));
    }
  return 1;
}

// This method is responsible for transforming the msg from the server
// back into a form usable by the client.

int
PMC_Usr::decode (char *packet, int &packet_length)
{
  if (packet == nullptr || packet_length <= 0)
    {
      return -1;
    }

  if (Options::get_opt (Options::DEBUGGING) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "in PMC_Usr::decode, packet_length = %d\n",
                  packet_length));
      ACE_OS::write (ACE_STDERR, packet, packet_length);
      ACE_DEBUG ((LM_DEBUG,
                  "\n"));
    }

  char const *const end = packet + packet_length;
  char const *cp = packet;
  if (*cp != '\n')
    {
      char const *const login_name = cp;
      cp = next_field (cp, end);
      do
        {
          cp = this->handle_protocol_entries (cp, end, login_name);
          if (cp == nullptr || cp >= end)
            {
              return -1;
            }
        }
      while (*cp != '\t');
    }

  return 1;
}

void
PMC_Usr::process ()
{
  Protocol_Record *prp = this->get_each_friend ();
  Drwho_Node *np  = prp->get_drwho_list ();

  if (np == nullptr)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "<unknown>"));
    }
  else
    {
      // First try to get a login session that is active...

      for (; np != nullptr; np = np->next_)
        {
          if (np->active_count_ > 0)
            {
              ACE_DEBUG ((LM_DEBUG,
                          "%s ",
                          np->get_host_name ()));

              if (!Options::get_opt (Options::USE_VERBOSE_FORMAT))
                {
                  return;
                }
            }
        }

      for (np = prp->get_drwho_list ();
           np != nullptr;
           np = np->next_)
        {
          if (np->active_count_ == 0)
            {
              ACE_DEBUG ((LM_DEBUG,
                          "%s ",
                          np->get_host_name ()));

              if (!Options::get_opt (Options::USE_VERBOSE_FORMAT))
                {
                  return;
                }
            }
        }
    }
}

PMC_Usr::PMC_Usr (char *u_name)
  : usr_name (u_name)
{
}
