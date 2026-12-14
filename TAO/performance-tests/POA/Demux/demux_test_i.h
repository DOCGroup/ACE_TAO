#if !defined (TAO_DEMUX_TEST_I_H)
#define TAO_DEMUX_TEST_I_H

// Implementation of TAO's Demux_Test interface

#include "demux_testS.h"

class Demux_Test_i : public POA_Demux_Test
{
public:
  Demux_Test_i ();
  //ctor.

  Demux_Test_i (PortableServer::POA_ptr poa)
    : poa_ (PortableServer::POA::_duplicate (poa))
    {
    };
  // ctor

  ~Demux_Test_i ();
  // dtor

  // Return the Default POA of this Servant
  PortableServer::POA_ptr _default_POA (/*env*/)
    {
      return PortableServer::POA::_duplicate (this->poa_.in ());
    };

  virtual void M302 ();

  virtual void shutdown ();

private:
  /// Stores the distinct default POA used by this servant.
  PortableServer::POA_var poa_;
};

#endif /* TAO_DEMUX_TEST_I_H */
