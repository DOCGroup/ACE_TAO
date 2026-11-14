#ifndef testBroadcaster_h
#define testBroadcaster_h

#include "bug3688_export.h"

#include "orbsvcs/CosNotifyChannelAdminC.h"

#include <string>

class bug3688_Export TestBroadcaster
{
  // public types and methods
  public:
    TestBroadcaster ();
    ~TestBroadcaster () noexcept;
    TestBroadcaster (TestBroadcaster const&) = delete;
    TestBroadcaster (TestBroadcaster&&) = delete;
    TestBroadcaster& operator= (TestBroadcaster const&) = delete;
    TestBroadcaster& operator= (TestBroadcaster&&) = delete;

    ~TestBroadcaster () noexcept;

    bool connect (
      CORBA::ORB_ptr orb,
      std::string const& channel_ior);

    bool disconnect ();

    bool isConnected() const;

    bool sendData();

  // protected types and methods
  protected:
  // private methods and instance variables
  private:
    CosNotifyChannelAdmin::SequenceProxyPushConsumer_var mv_sequenceProxyPushConsumer;
}; /* end of TestBroadcaster */

#endif /* testBroadcaster_h */
