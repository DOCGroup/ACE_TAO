
/**
 *  @file source_i.h
 *
 *  @brief This class implements the source for a three tier system
 *  Adapted from TAO/examples/Simple/time
 *
 *  @author Dale Wilson <wilsond@ociweb.com>
 */
//=============================================================================

#ifndef SOURCE_I_H
#define SOURCE_I_H

#include "ThreeTierC.h"

/**
 * @class Source_i
 *
 * @brief Source interface subclass.
 *
 * a source of data for the three tier test
 */
class Source_i
{
public:
  Source_i (ThreeTier_ptr target);
  ~Source_i () = default;
  Source_i (Source_i const &) = delete;
  Source_i &operator= (Source_i const &) = delete;
  Source_i (Source_i &&) = delete;
  Source_i &operator= (Source_i &&) = delete;

  bool parse_args (int argc, ACE_TCHAR *argv[]);

  /// Execute the methods
  int run ();

private:
  ThreeTier_var target_;

  /// Number of messages to send (make this configurable)
  unsigned long const counter_ {5};
};

#endif /* SOURCE_I_H */
