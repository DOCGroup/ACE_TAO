/**
 *  @file Endpoint.h
 * @brief Endpoint interface, part of TAO pluggable protocol framework.
 *  @author Marina Spivak <marina@cs.wustl.edu>
 */

#ifndef TAO_ENDPOINT_H
#define TAO_ENDPOINT_H

#include /**/ "ace/pre.h"
#include "ace/Thread_Mutex.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include /**/ "tao/TAO_Export.h"
#include "tao/Basic_Types.h"
#include "tao/orbconf.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_ORB_Core;

/**
 * @class TAO_Endpoint
 *
 * @brief Defines the Endpoint interface in the Pluggable Protocol
 * framework.
 *
 * Lightweight encapsulation of addressing information for a
 * single acceptor endpoint.  In other words, Endpoint represents
 * a single point of contact for the server, and is the smallest
 * unit of addressing information necessary for a client to connect
 * to a server.
 * A Profile contains one or more Endpoints, i.e., knows of
 * one or more ways to contact server(s).
 */
class TAO_Export TAO_Endpoint
{
public:
  explicit TAO_Endpoint (CORBA::ULong tag,
                         CORBA::Short priority = TAO_INVALID_PRIORITY);

  virtual ~TAO_Endpoint () = default;

  /// IOP protocol tag accessor.
  CORBA::ULong tag () const;

  /// @c priority_ attribute setter.
  void priority (CORBA::Short priority);

  /// @c priority_ attribute getter.
  CORBA::Short priority () const;

  /**
   * @name TAO_Endpoint Template Methods
   *
   * Abstract methods to be implemented by concrete subclasses.
   */
  /// @{
  /**
   * @return true if this endpoint is equivalent to @a other_endpoint.
   */
  virtual CORBA::Boolean is_equivalent (TAO_Endpoint const *other_endpoint) = 0;

  /// Endpoints can be linked in a list.
  /**
   * @return The next endpoint in the list, if any.
   */
  virtual TAO_Endpoint *next () = 0;

  /**
   * Return the next endpoint in the list, but use protocol-specific
   * filtering to constrain the value. The orb core is needed to supply
   * any sort of filter arguments, and the root endpoint is needed in case
   * the algorithm needs to rewind. If the supplied root is nullptr, then this
   * is assumed to be the candidate next endpoint.
   *
   * To use this, the caller starts off the change with root == nullptr. This
   * is a bit of a violation in logic, a more correct implementation would
   * accept this == nullptr and a non-null root.
   * To do iteration using next_filtered, do:
   *   for (TAO_Endpoint *ep = root_endpoint->next_filtered (orb_core, nullptr);
   *        ep != nullptr;
   *        ep = ep->next_filtered (orb_core, root_endpoint)) { }
   */
  virtual TAO_Endpoint *next_filtered (TAO_ORB_Core *, TAO_Endpoint *root);

  /// Return a string representation for the address.
  /**
   * The purpose of this method is to provide a general interface to
   * the underlying address object's @c addr_to_string method.  This
   * allows the protocol implementor to select the appropriate string
   * format.
   *
   * @return -1 if buffer is too small.
   */
  virtual int addr_to_string (char *buffer, size_t length) = 0;

  /// This method returns a deep copy of the corresponding endpoints by
  /// allocating memory.
  virtual TAO_Endpoint *duplicate () = 0;

  /// Return a hash value for this object.
  virtual CORBA::ULong hash ()  = 0;

protected:
  /// Format a host and port, leaving the buffer untouched if the address does not fit.
  static int format_host_port (char *buffer, size_t length, char const *host, CORBA::UShort port,
                               bool bracket_host = false);

  /// Lock for the address lookup.
  /**
   * @todo This lock should be strategized so that we dont lock in
   *       single threaded configurations.  It is not possible to do
   *       this now as most of the information is available in the
   *       ORB_Core which is not available here.
   */
  mutable TAO_SYNCH_MUTEX addr_lookup_lock_;

  /// Cache the hash value
  CORBA::ULong hash_val_ {};

  /// IOP tag, identifying the protocol for which this endpoint
  /// contains addressing info.
  CORBA::ULong const tag_;

  /**
   * CORBA priority of the acceptor this Endpoint is representing.
   * This is part of TAO 'prioritized endpoints' architecture, and is
   * currently used for RTCORBA only.
   */
  CORBA::Short priority_;

private:
  /// Endpoints should not be copied.
  TAO_Endpoint () = delete;
  TAO_Endpoint (TAO_Endpoint const &) = delete;
  TAO_Endpoint &operator= (TAO_Endpoint const &) = delete;
  TAO_Endpoint (TAO_Endpoint &&) = delete;
  TAO_Endpoint &operator= (TAO_Endpoint &&) = delete;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
# include "tao/Endpoint.inl"
#endif /* __ACE_INLINE__ */

#include /**/ "ace/post.h"
#endif  /* TAO_PROFILE_H */
