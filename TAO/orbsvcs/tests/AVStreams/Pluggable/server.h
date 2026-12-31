/**
 *  @file server.h
 *  @brief Ftp server to receive data
 *  @author Yamuna Krishnamurthy <yamuna@cs.wustl.edu>
 */


#include "orbsvcs/Naming/Naming_Client.h"
#include "orbsvcs/AV/AVStreams_i.h"
#include "orbsvcs/AV/Endpoint_Strategy.h"
#include "orbsvcs/AV/Policy.h"


/**
 * @class FTP_Server_Callback
 *
 * @brief Defines a class for the server application callback.
 *
 * This class overrides the methods of the TAO_AV_Callback so the
 * AVStreams can make upcalls to the application.
 */
class FTP_Server_Callback : public TAO_AV_Callback
{
public:
  FTP_Server_Callback &operator= (FTP_Server_Callback const &) = delete;
  FTP_Server_Callback &operator= (FTP_Server_Callback &&) = delete;
  int receive_frame (ACE_Message_Block *frame,
                     TAO_AV_frame_info *frame_info,
                     ACE_Addr const &peer_address) override;
  int handle_destroy () override;
};

/// Server stream endpoint providing the application callback.
class FTP_Server_StreamEndPoint : public TAO_Server_StreamEndPoint
{
public:
  FTP_Server_StreamEndPoint &operator= (FTP_Server_StreamEndPoint const &) = delete;
  FTP_Server_StreamEndPoint &operator= (FTP_Server_StreamEndPoint &&) = delete;
  int get_callback (char const *flowname,
                    TAO_AV_Callback *&callback) override;

private:
  FTP_Server_Callback callback_;
};

/// Server application receiving the streamed file.
class Server
{
public:
  Server ();
  ~Server ();
  Server (Server const &) = delete;
  Server &operator= (Server const &) = delete;
  Server (Server &&) = delete;
  Server &operator= (Server &&) = delete;

  int init (int argc, ACE_TCHAR *argv[]);

protected:
  /// The Naming Service Client.
  TAO_Naming_Client my_naming_client_;

  /// The endpoint reacxtive strategy.
  TAO_AV_Endpoint_Reactive_Strategy_B
  <FTP_Server_StreamEndPoint,TAO_VDev,AV_Null_MediaCtrl> reactive_strategy_;

  /// The server MMDevice.
  TAO_MMDevice *mmdevice_;
};
