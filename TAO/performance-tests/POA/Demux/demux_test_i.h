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
  ~Demux_Test_i () override;
  Demux_Test_i (Demux_Test_i const &) = delete;
  Demux_Test_i &operator= (Demux_Test_i const &) = delete;
  Demux_Test_i (Demux_Test_i &&) = delete;
  Demux_Test_i &operator= (Demux_Test_i &&) = delete;
  // dtor

  /// Returns the default POA of this servant.
  PortableServer::POA_ptr _default_POA (/*env*/) override
    {
      return PortableServer::POA::_duplicate (this->poa_.in ());
    };

  void M302 () override;

  void shutdown () override;

private:
  /// Stores the distinct default POA used by this servant.
  PortableServer::POA_var poa_;
};

#endif /* TAO_DEMUX_TEST_I_H */
