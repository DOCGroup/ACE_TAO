/**
 * @file ECT_Driver.h
 * @brief Base interface for Event Channel throughput test drivers.
 */

#ifndef ECT_DRIVER_H
#define ECT_DRIVER_H

#include "tao/orbconf.h"
#include "ace/Stats.h"
#include "ace/CORBA_macros.h"
#include "ace/Throughput_Stats.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL
namespace CORBA
{
  class Environment;
}
TAO_END_VERSIONED_NAMESPACE_DECL

/// Common driver interface for collocated and non-collocated Event Channel throughput tests.
class ECT_Driver
{
public:
  ECT_Driver& operator= (ECT_Driver const&) = delete;
  ECT_Driver& operator= (ECT_Driver&&) = delete;
  virtual ~ECT_Driver ();

  virtual void shutdown_consumer (void* consumer_cookie) = 0;
  // Callback method for consumers, each consumer will call this
  // method once it receives all the shutdown events from the
  // suppliers.
};

#endif /* ECT_CONSUMER_H */
