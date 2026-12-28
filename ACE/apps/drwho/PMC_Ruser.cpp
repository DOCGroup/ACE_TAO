#include "global.h"
#include <cstdlib>
#include "Options.h"
#include "HT_Client.h"
#include "PMC_Ruser.h"
#include "ace/ACE.h"
#include "ace/Log_Msg.h"
#include "ace/OS_NS_string.h"
#include <cstring>
#include "ace/OS_NS_unistd.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_Memory.h"
#include "ace/os_include/os_netdb.h"

// This function is pretty much a no-op that just sets up the
// appropriate lookup function to use.

int
PMC_Ruser::encode (char *packet, int &packet_length)
{
  if (Options::get_opt (Options::DEBUGGING) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "in PMC_Ruser::encode\n"));
    }

  ACE_NEW_RETURN (this->ss,
                  HT_Client,
                  -1);

  SET_PACKET_TYPE (packet, Options::PROTO_RUSER);

  char *buf_ptr = SKIP_PACKET_TYPE (packet);

  *buf_ptr++ = char (Options::get_opt (Options::PRINT_LOGIN_NAME));

  packet_length = buf_ptr - packet;
  return 1;
}

// This method is responsible for transforming the msg from the server
// back into a form usable by the client.  Note that it reads the
// REAL_NAME from the packet (since the server placed it there)...

int
PMC_Ruser::decode (char *packet, int &packet_length)
{
  if (packet == nullptr || packet_length <= 0)
    {
      return -1;
    }

  if (Options::get_opt (Options::DEBUGGING) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "in PMC_Ruser::decode, packet_length = %d\n",
                  packet_length));
      ACE_OS::write (ACE_STDERR, packet, packet_length);
      ACE_DEBUG ((LM_DEBUG,
                  "\n"));
    }
  char const *const end = packet + packet_length;
  char const *cp = next_field (packet, end);
  if (cp == nullptr)
    {
      return -1;
    }
  int remote_users {};
  if (sscanf (packet, "Users   %d", &remote_users) != 1)
    {
      return -1;
    }
  this->increment_total_users (remote_users);

  while (cp < end && *cp != '\n')
    {
      char const *const host_name = cp;
      cp = next_field (cp, end);
      do
        {
          cp = this->handle_protocol_entries (cp, end, host_name);
          if (cp == nullptr || cp >= end)
            {
              return -1;
            }
        }
      while (*cp != '\t');
      ++cp;
    }

  return cp < end && *cp == '\n' ? 1 : -1;
}

Protocol_Record *
PMC_Ruser::insert_protocol_info (Protocol_Record &protocol_record)
{
  Protocol_Record *prp = this->ss->insert (protocol_record.get_host (),
                                           MAXHOSTNAMELEN);
  Drwho_Node *current_node = protocol_record.get_drwho_list ();
  Drwho_Node *np = this->get_drwho_node (ACE::strnnew (current_node->get_login_name (),
                                                       MAXUSERIDNAMELEN),
                                         prp->drwho_list_);
  int const length = std::strlen (prp->get_host ());

  np->set_real_name (ACE::strnew (current_node->get_real_name ()));

  if (np->get_active_count () < current_node->get_active_count ())
  {
    np->set_active_count (current_node->get_active_count ());
  }
  if (np->get_inactive_count () < current_node->get_inactive_count())
  {
    np->set_inactive_count (current_node->get_inactive_count ());
  }

  if (length > this->max_key_length)
  {
    this->max_key_length = length;
  }

  return prp;
}

char *
PMC_Ruser::handle_protocol_entries (char const *cp,
                                    char const *end,
                                    char const *host_name,
                                    char const *)
{
  char const *const real_name = next_field (cp, end);
  char const *const record_end = next_field (real_name, end);
  if (record_end == nullptr)
    {
      return nullptr;
    }
  char const *active = std::strchr (cp, ' ');
  if (active == nullptr)
    {
      return nullptr;
    }
  ++active;
  char const *login_name = std::strchr (active, ' ');
  if (login_name == nullptr)
    {
      return nullptr;
    }
  ++login_name;

  static Protocol_Record protocol_record (1);
  Drwho_Node *current_node = protocol_record.get_drwho_list ();
  protocol_record.set_host (host_name);
  current_node->set_inactive_count (std::atoi (cp));
  current_node->set_active_count (std::atoi (active));
  current_node->set_login_name (login_name);
  current_node->set_real_name (real_name);
  this->insert_protocol_info (protocol_record);

  return const_cast<char *> (record_end);
}

void
PMC_Ruser::process ()
{
  char const *(Drwho_Node::*get_name)();

  if (Options::get_opt (Options::PRINT_LOGIN_NAME))
    {
      get_name = &Drwho_Node::get_login_name;
    }
  else
  {
    get_name = &Drwho_Node::get_real_name;
  }

  for (Protocol_Record *prp;
       (prp = this->Protocol_Manager::get_each_friend ()) != nullptr;
       )
    {
      ACE_DEBUG ((LM_DEBUG,
                  "%-*s ",
                  this->max_key_length,
                  prp->get_host ()));

      for (Drwho_Node *np = prp->get_drwho_list (); ;)
        {
          ACE_DEBUG ((LM_DEBUG,
                      "%s",
                      (np->*get_name) ()));

          if (np->get_inactive_count () != 0)
            {
              if (np->get_active_count () != 0)
                {
                  ACE_DEBUG ((LM_DEBUG,
                              "*(%d)",
                              np->get_active_count ()));
                }
            }
          else if (np->get_active_count () > 1)
            {
              ACE_DEBUG ((LM_DEBUG,
                          "*(%d)",
                          np->get_active_count ()));
            }
          else if (np->get_active_count () == 1)
            {
              ACE_DEBUG ((LM_DEBUG,
                          "*"));
            }

          np = np->next_;
          if (np == nullptr)
            {
              break;
            }
          else if (Options::get_opt (Options::PRINT_LOGIN_NAME))
            {
              ACE_DEBUG ((LM_DEBUG,
                          " "));
            }
          else
            {
              ACE_DEBUG ((LM_DEBUG,
                          ", "));
            }
        }

      ACE_DEBUG ((LM_DEBUG,
                  "\n"));
    }
}
