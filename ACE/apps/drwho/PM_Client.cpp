#include "Options.h"
#include <cstdlib>
#include <cstring>
#include "PM_Server.h"
#include "PM_Client.h"
#include "ace/ACE.h"
#include "ace/Log_Msg.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_stdlib.h"

// This function is used to merge the LOGIN_NAME from server HOST_NAME
// into the userids kept on the client's side.  Note that we must
// allocate memory for HOST_NAME...

Protocol_Record *
PM_Client::insert_protocol_info (Protocol_Record &protocol_record)
{
  Protocol_Record *prp = this->ss->insert (protocol_record.get_login ());
  Drwho_Node *current_node = protocol_record.get_drwho_list ();
  Drwho_Node *np = this->get_drwho_node (ACE::strnew (current_node->get_host_name ()),
                                         prp->drwho_list_);

  // Update the active and inactive counts.

  if (np->get_active_count () < current_node->get_active_count ())
    {
      np->set_active_count (current_node->get_active_count ());
      prp->is_active_ = 1;
    }

  if (np->get_inactive_count () < current_node->get_inactive_count())
  {
    np->set_inactive_count (current_node->get_inactive_count ());
  }

  return prp;
}

// This routine does all the dirty work, and actually prints out the
// friends info in a nicely formatted manner.

void
PM_Client::process ()
{
  char const *(Protocol_Record::*get_name)();

  if (Options::get_opt (Options::PRINT_LOGIN_NAME))
    {
      get_name = &Protocol_Record::get_login;
    }
  else
    {
      get_name = &Protocol_Record::get_real;
    }

  int active_friends = 0;
  int const users = this->Protocol_Manager::get_total_users ();

  ACE_DEBUG ((LM_DEBUG,
              "------------------------\n"));

  if (Options::get_opt (Options::PRINT_LOGIN_NAME))
  {
    this->max_key_length = MAXUSERIDNAMELEN;
  }

  // Goes through the queue of all the logged in friends and prints
  // out the associated information.

  for (Protocol_Record *prp = this->Protocol_Manager::get_each_friend ();
       prp != nullptr;
       prp = this->Protocol_Manager::get_each_friend ())
    {
      ACE_DEBUG ((LM_DEBUG,
                  "%c%-*s [", (prp->is_active_ != 0 ? '*' : ' '),
                  this->max_key_length,
                  (prp->*get_name) ()));

      for (Drwho_Node *np = prp->get_drwho_list (); ;)
        {
          ACE_DEBUG ((LM_DEBUG,
                      np->get_host_name (),
                      stdout));

          active_friends += np->get_active_count ();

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
          else
            {
              ACE_DEBUG ((LM_DEBUG,
                          " "));
            }
        }

      ACE_DEBUG ((LM_DEBUG,
                  "]\n"));
    }

  ACE_DEBUG ((LM_DEBUG,
              "------------------------\n"));
  ACE_DEBUG ((LM_DEBUG,
              "friends: %d\tusers: %d\n",
              active_friends,
              users));
}

char const *
PM_Client::next_field (char const *cp, char const *end)
{
  if (cp == nullptr || cp >= end)
    {
      return nullptr;
    }
  char const *const terminator = static_cast<char const *> (std::memchr (cp, '\0', end - cp));
  return terminator == nullptr ? nullptr : terminator + 1;
}

char *
PM_Client::handle_protocol_entries (char const *cp,
                                    char const *end,
                                    char const *login_name,
                                    char const *real_name)
{
  char const *const record_end = next_field (cp, end);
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
  char const *host = std::strchr (active, ' ');
  if (host == nullptr)
    {
      return nullptr;
    }
  ++host;

  static Protocol_Record protocol_record (1);
  Drwho_Node *current_node = protocol_record.get_drwho_list ();
  protocol_record.set_login (login_name);
  protocol_record.set_real (real_name);
  current_node->set_inactive_count (std::atoi (cp));
  current_node->set_active_count (std::atoi (active));
  current_node->set_host_name (host);
  this->insert_protocol_info (protocol_record);

  return const_cast<char *> (record_end);
}

PM_Client::PM_Client ()
  : max_key_length (0)
{
}

PM_Client::~PM_Client () = default;
