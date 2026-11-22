/**
 *  @file PICurrent_Guard.h
 *  @author Ossama Othman <ossama@dre.vanderbilt.edu>
 */

#ifndef TAO_PI_CURRENT_GUARD_H
#define TAO_PI_CURRENT_GUARD_H

#include /**/ "ace/pre.h"

#include "tao/PI_Server/pi_server_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/orbconf.h"

#if TAO_HAS_INTERCEPTORS == 1

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/// Forward declarations.
class TAO_ServerRequest;

namespace TAO
{
  class PICurrent_Impl;

  /**
   * @class PICurrent_Guard
   *
   * @brief Class used to make copying between request scope current
   *        and thread scope current exception-safe.
   *
   * Since copies between the request scope current and thread scope
   * current must also occur if an exception is thrown, e.g. made
   * available to the send_exception() interception points, the
   * "guard" idiom is used to make this action exception-safe.
   *
   * @note This Guard class is only used on the server side.
   */
  class PICurrent_Guard
  {
  public:
    PICurrent_Guard () = delete;
    PICurrent_Guard (PICurrent_Guard const &) = delete;
    PICurrent_Guard &operator= (PICurrent_Guard const &) = delete;
    PICurrent_Guard (PICurrent_Guard &&) = delete;
    PICurrent_Guard &operator= (PICurrent_Guard &&) = delete;
    /**
     * This constructor sets up this guard to copy the data held in a
     * given PICurrent when transitioning from that PICurrent's scope
     * to another scope (e.g. request scope to thread scope transition
     * immediately following receive_request_service_contexts() on
     * server side).
     *
     * @param server_request The server request whose PICurrent data is
     *                       copied between scopes.
     * @param tsc_to_rsc true when copying TSC slot table to RSC slot
     *                        table, i.e. after target operation
     *                        completes.
     */
    PICurrent_Guard (TAO_ServerRequest &server_request,
                     bool tsc_to_rsc);
    /**
     * The destructor copies (a logical copy whenever possible) data
     * held in a given PICurrent when transitioning from one PICurrent
     * scope to another immediately before any ending interception
     * points are invoked, and after the starting and intermediate (if
     * any) interception points are invoked.
     */
    ~PICurrent_Guard ();

  private:
    PICurrent_Guard () = delete;
    PICurrent_Guard (PICurrent_Guard const &) = delete;
    PICurrent_Guard &operator= (PICurrent_Guard const &) = delete;
    PICurrent_Guard (PICurrent_Guard &&) = delete;
    PICurrent_Guard &operator= (PICurrent_Guard &&) = delete;

    /// Non-owning source PICurrent implementation whose slot table is copied.
    PICurrent_Impl *src_ {};

    /// Non-owning destination PICurrent implementation whose slot table is
    /// filled with the source slot table contents.
    PICurrent_Impl *dest_ {};
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#endif  /* TAO_HAS_INTERCEPTORS == 1 */

#include /**/ "ace/post.h"

#endif /* TAO_PI_CURRENT_GUARD_H */
