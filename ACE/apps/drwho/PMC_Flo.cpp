#include "Options.h"
#include "BS_Client.h"
#include "PMC_Flo.h"
#include "ace/ACE.h"
#include "ace/Log_Msg.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_unistd.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_Memory.h"
#include <cstdio>
#include <cstring>

// This function "encodes" a list of friends by putting the userid's
// in a contiguous block.  This block can then be transmitted over to
// the network to servers on other subnets.  Several things are added
// to make decoding easier on the other end:
//
// * A count of the number of friends is prepended (assumption: there
//   are no more than 9999999 friends... ;-))
// * The login userids are separated by a single space. */

int
PMC_Flo::encode (char *packet, int &packet_length)
{
  if (Options::get_opt (Options::DEBUGGING))
    {
      ACE_DEBUG ((LM_DEBUG,
                  "in PMC_Flo::encode"));
    }

  Search_Struct *lookup {};
  ACE_NEW_RETURN (lookup, BS_Client, -1);
  this->ss.reset (lookup);

  drwho_set_packet_type (packet, Options::PROTO_FLO);
  char *buf_ptr = drwho_skip_packet_type (packet);

  std::sprintf (buf_ptr,
                   "%d",
                   this->friend_count ());

  buf_ptr += MAXUSERIDNAMELEN;

  // Iterate through all the friends, copying them into the packet
  // buffer.

  for (Protocol_Record *prp; (prp = this->get_next_friend ()) != nullptr; )
    {
      buf_ptr = ACE_OS::strecpy (buf_ptr,
                                 prp->get_login ());
    }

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
PMC_Flo::decode (char *packet, int &packet_length)
{
  if (packet == nullptr || packet_length <= 0)
    {
      return -1;
    }

  if (Options::get_opt (Options::DEBUGGING) != 0)
    {
      ACE_DEBUG ((LM_DEBUG,
                  "in PMC_Flo::decode, packet_length = %d\n",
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
      ++cp;
    }

  return cp < end && *cp == '\n' ? 1 : -1;
}

Protocol_Record *
PMC_Flo::insert_protocol_info (Protocol_Record &protocol_record)
{
  Protocol_Record *prp = PM_Client::insert_protocol_info (protocol_record);
  int const length = std::strlen (prp->get_real ());

  if (length > this->max_key_length)
  {
    this->max_key_length = length;
  }

  return prp;
}

void
PMC_Flo::process ()
{
  ACE_DEBUG ((LM_DEBUG,
              "remote friends logged on\n"));
  PM_Client::process ();
}
