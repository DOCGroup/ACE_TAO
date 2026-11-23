
/**
 *  @file UDP_Client_i.h
 *  @brief This class implements the client functionality of the UDP test.
 *  @author Michael Kircher <Michael.Kircher@mchp.siemens.de>
 */

#ifndef UDP_CLIENT_I_H
#define UDP_CLIENT_I_H

#include "ace/Task.h"
#include "tao/ORB.h"

#include "UDPC.h"

/// UDP client interface subclass.
/// Wraps the client functionality in one class.
class UDP_Client_i : public ACE_Task_Base
{
public:
  UDP_Client_i (CORBA::ORB_ptr orb,
                UDP_ptr udp,
                UDP_ptr udpHandler,
                ACE_UINT32 msec,
                ACE_UINT32 iterations);
  ~UDP_Client_i () override;
  UDP_Client_i (UDP_Client_i const &) = delete;
  UDP_Client_i (UDP_Client_i &&) = delete;
  UDP_Client_i &operator= (UDP_Client_i const &) = delete;
  UDP_Client_i &operator= (UDP_Client_i &&) = delete;

  ~UDP_Client_i () override = default;

private:
  /// Runs in a separate thread.
  int svc () override;

private:
  CORBA::ORB_var orb_;

  UDP_var udp_;

  UDP_var udpHandler_;

  ACE_UINT32 delay_;

  ACE_UINT32 iterations_;
};

#endif /* UDP_CLIENT_I_H */
