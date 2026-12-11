// -*- C++ -*-

//=============================================================================
/**
 *  @file    Connector.h
 *
 *  @author Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */
//=============================================================================

#ifndef ACE_CONNECTOR_H
#define ACE_CONNECTOR_H

#include /**/ "ace/pre.h"

#include "ace/Service_Object.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Strategies_T.h"
#include "ace/Synch_Options.h"
#include "ace/Unbounded_Set.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_Connector_Base
 *
 * @brief This base interface allows ACE_NonBlocking_Connect_Handler
 * to only care about the SVC_HANDLER template parameter of the
 * ACE_Connector.  Otherwise, ACE_NonBlocking_Connect_Handler would
 * have to be configured with all the template parameters that
 * ACE_Connector is configured with.
 */
template <class SVC_HANDLER>
class ACE_Connector_Base
{
public:
  virtual ~ACE_Connector_Base () = default;

  /// Initialize the Svc_Handler.
  virtual void initialize_svc_handler (ACE_HANDLE handle,
                                       SVC_HANDLER *svc_handler) = 0;

  /// Return the handle set representing the non-blocking connects in
  /// progress.
  virtual ACE_Unbounded_Set<ACE_HANDLE> &non_blocking_handles () = 0;
};

/**
 * @class ACE_NonBlocking_Connect_Handler
 *
 * @brief Performs non-blocking connects on behalf of the Connector.
 */
template <class SVC_HANDLER>
class ACE_NonBlocking_Connect_Handler : public ACE_Event_Handler
{
public:
  ACE_NonBlocking_Connect_Handler (ACE_Connector_Base<SVC_HANDLER> &connector,
                                   SVC_HANDLER *,
                                   long timer_id);

  ~ACE_NonBlocking_Connect_Handler () override;

  /// Close up and return underlying SVC_HANDLER through @c sh.
  /**
   * If the return value is true the close was performed successfully,
   * implying that this object was removed from the reactor and thereby
   * (by means of reference counting decremented to 0) deleted.
   * If the return value is false, the close was not successful.
   * The @c sh does not have any connection to the return
   * value. The argument will return a valid svc_handler object if a
   * valid one exists within the object. Returning a valid svc_handler
   * pointer also invalidates the svc_handler contained in this
   * object.
   */
  bool close (SVC_HANDLER *&sh);

  /// Get SVC_HANDLER.
  SVC_HANDLER *svc_handler ();

  /// Get handle.
  ACE_HANDLE handle ();

  /// Set handle.
  void handle (ACE_HANDLE);

  /// Get timer id.
  long timer_id ();

  /// Set timer id.
  void timer_id (long timer_id);

  /// Called by ACE_Reactor when asynchronous connections fail.
  int handle_input (ACE_HANDLE) override;

  /// Called by ACE_Dev_Poll_Reactor when asynchronous connections fail.
  int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override;

  /// Called by ACE_Reactor when asynchronous connections succeed.
  int handle_output (ACE_HANDLE) override;

  /// Called by ACE_Reactor when asynchronous connections suceeds (on
  /// some platforms only).
  int handle_exception (ACE_HANDLE fd) override;

  /// This method is called if a connection times out before
  /// completing.
  int handle_timeout (const ACE_Time_Value &tv, const void *arg) override;

  /// Should Reactor resume us if we have been suspended before the upcall?
  int resume_handler () override;

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

private:
  /// Connector base.
  ACE_Connector_Base<SVC_HANDLER> &connector_;

  /// Associated SVC_HANDLER.
  SVC_HANDLER *svc_handler_;

  /// Same as svc_handler_ if svc_handler_ is reference counted.
  SVC_HANDLER *cleanup_svc_handler_;

  /// Associated timer id.
  long timer_id_;
};

/**
 * @class ACE_Connector
 *
 * @brief Generic factory for actively connecting clients and creating
 * service handlers (SVC_HANDLERs).
 *
 * Implements the strategy for actively establishing connections with
 * clients.  Both blocking and non-blocking connects are supported.
 * Moreover, non-blocking connects support timeouts.
 *
 * An ACE_Connector is parameterized by concrete types that conform to
 * the interfaces of SVC_HANDLER and PEER_CONNECTOR described below.
 *
 * @tparam SVC_HANDLER The name of the concrete type that performs the
 *         application-specific service.  The SVC_HANDLER typically
 *         inherits from ACE_Svc_Handler.  @see Svc_Handler.h.
 *
 * @tparam PEER_CONNECTOR The name of the class that implements the
 *         PEER_CONNECTOR endpoint (e.g., ACE_SOCK_Connector) to
 *         passively establish connections.  A PEER_CONNECTOR
 *         implementation must provide a PEER_STREAM and PEER_ADDR
 *         trait to identify the type of stream (e.g.,
 *         ACE_SOCK_Stream) and type of address (e.g., ACE_INET_Addr)
 *         used by the endpoint.
 */
template <typename SVC_HANDLER, typename PEER_CONNECTOR>
class ACE_Connector : public ACE_Connector_Base<SVC_HANDLER>, public ACE_Service_Object
{
public:
  /// Useful STL-style traits.
  using addr_type = typename SVC_HANDLER::addr_type;
  using connector_type = PEER_CONNECTOR;
  using handler_type = SVC_HANDLER;
  using stream_type = typename SVC_HANDLER::stream_type;
  using peer_addr_type = typename PEER_CONNECTOR::PEER_ADDR;
  using PEER_ADDR_TYPEDEF = typename PEER_CONNECTOR::PEER_ADDR;

  /**
   * Initialize a connector.  @a flags indicates how SVC_HANDLER's
   * should be initialized prior to being activated.  Right now, the
   * only flag that is processed is ACE_NONBLOCK, which enabled
   * non-blocking I/O on the SVC_HANDLER when it is opened.
   */
  ACE_Connector (ACE_Reactor *r = ACE_Reactor::instance (),
                 int flags = 0);

  /**
   * Initialize a connector.  @a flags indicates how SVC_HANDLER's
   * should be initialized prior to being activated.  Right now, the
   * only flag that is processed is ACE_NONBLOCK, which enabled
   * non-blocking I/O on the SVC_HANDLER when it is opened.
   */
  virtual int open (ACE_Reactor *r = ACE_Reactor::instance (),
                    int flags = 0);

  /// Shutdown a connector and release resources.
  ~ACE_Connector () override;

  /// @name Connection establishment methods
  /// @{

  /**
   * Initiate connection of @a svc_handler to peer at @a remote_addr
   * using @a synch_options.  If the caller wants to designate the
   * selected @a local_addr they can (and can also insist that the
   * @a local_addr be reused by passing a value @a reuse_addr ==
   * 1). @a flags and @a perms can be used to pass any flags that are
   * needed to perform specific operations such as opening a file
   * within connect with certain permissions.  If the connection fails
   * the @c close hook on the @a svc_handler will be called
   * automatically to prevent resource leaks.
   */
  virtual int connect (SVC_HANDLER *&svc_handler,
                       const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                       const ACE_Synch_Options &synch_options = ACE_Synch_Options::defaults,
                       const typename PEER_CONNECTOR::PEER_ADDR &local_addr
                         = reinterpret_cast<const peer_addr_type &>(peer_addr_type::sap_any),
                       int reuse_addr = 0,
                       int flags = O_RDWR,
                       int perms = 0);

  /**
   * This is a variation on the previous @c connect method.  On cached
   * connectors the @a svc_handler_hint variable can be used as a hint
   * for future lookups.  Since this variable is modified in the
   * context of the internal cache its use is thread-safe.  But the
   * actual svc_handler for the current connection is returned in the
   * second parameter @a svc_handler.  If the connection fails the
   * @c close hook on the @a svc_handler will be called automatically to
   * prevent resource leaks.
   */
  virtual int connect (SVC_HANDLER *&svc_handler_hint,
                       SVC_HANDLER *&svc_handler,
                       const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                       const ACE_Synch_Options &synch_options = ACE_Synch_Options::defaults,
                       const typename PEER_CONNECTOR::PEER_ADDR &local_addr
                         = reinterpret_cast<const peer_addr_type &>(peer_addr_type::sap_any),
                       int reuse_addr = 0,
                       int flags = O_RDWR,
                       int perms = 0);

  /**
   * Initiate connection of @a n @a svc_handlers to peers at
   * @a remote_addrs using @a synch_options.  Returns -1 if failure
   * occurs and 0 otherwise.  If @a failed_svc_handlers is non-NULL, a
   * 1 is placed in the corresponding index of @a failed_svc_handlers
   * for each @c svc_handlers[i] that failed to connect, else a 0 is
   * placed in that index.
   */
  virtual int connect_n (size_t n,
                         SVC_HANDLER *svc_handlers[],
                         typename PEER_CONNECTOR::PEER_ADDR remote_addrs[],
                         ACE_TCHAR *failed_svc_handlers = nullptr,
                         const ACE_Synch_Options &synch_options =
                         ACE_Synch_Options::defaults);

  /**
   * Cancel the @a svc_handler that was started asynchronously.
   *
   * @note This is the only case when the Connector does not actively close
   * the @a svc_handler. It is left up to the caller of @c cancel to
   * decide the fate of the @a svc_handler.
   */
  virtual int cancel (SVC_HANDLER *svc_handler);
  /// @}

  /// Close down the Connector.  All pending non-blocking connects are
  /// canceled and the corresponding svc_handler is closed.
  virtual int close ();

  /// Return the underlying PEER_CONNECTOR object.
  virtual PEER_CONNECTOR &connector () const;

  /// Initialize Svc_Handler.
  void initialize_svc_handler (ACE_HANDLE handle,
                               SVC_HANDLER *svc_handler) override;

  /// Set Reactor.
  void reactor (ACE_Reactor *reactor) override;

  /// Get Reactor.
  ACE_Reactor *reactor () const override;

  /// Dump the state of an object.
  void dump () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

protected:
  /**
   * Flags that indicate how SVC_HANDLER's should be initialized
   * prior to being activated.  Right now, the only flag that is
   * processed is ACE_NONBLOCK, which enabled non-blocking I/O on
   * the SVC_HANDLER when it is opened.
   */
  int flags_;

  /// Helper type for nonblocking connection handlers.
  using NBCH = ACE_NonBlocking_Connect_Handler<SVC_HANDLER>;

  /** @name Connector strategy bridge methods
   * These methods define how the Connector creates, connects, and activates
   * SVC_HANDLER instances.
   */
  /// @{

  /**
   * Bridge method for creating a SVC_HANDLER.  The default is to
   * create a new SVC_HANDLER only if @a sh == 0, else @a sh is
   * unchanged.  However, subclasses can override this policy to
   * perform SVC_HANDLER creation in any way that they like (such as
   * creating subclass instances of SVC_HANDLER, using a singleton,
   * dynamically linking the handler, etc.).  Returns -1 if failure,
   * else 0.
   */
  virtual int make_svc_handler (SVC_HANDLER *&sh);

  /**
   * Bridge method for connecting the @a svc_handler to the
   * @a remote_addr.  The default behavior delegates to the
   * @c PEER_CONNECTOR::connect.
   */
  virtual int connect_svc_handler (SVC_HANDLER *&svc_handler,
                                   const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                                   ACE_Time_Value *timeout,
                                   const typename PEER_CONNECTOR::PEER_ADDR &local_addr,
                                   int reuse_addr,
                                   int flags,
                                   int perms);
  virtual int connect_svc_handler (SVC_HANDLER *&svc_handler,
                                   SVC_HANDLER *&sh_copy,
                                   const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                                   ACE_Time_Value *timeout,
                                   const typename PEER_CONNECTOR::PEER_ADDR &local_addr,
                                   int reuse_addr,
                                   int flags,
                                   int perms);

  /**
   * Bridge method for activating a @a svc_handler with the appropriate
   * concurrency strategy.  The default behavior of this method is to
   * activate the SVC_HANDLER by calling its @c open method (which
   * allows the SVC_HANDLER to define its own concurrency strategy).
   * However, subclasses can override this strategy to do more
   * sophisticated concurrency activations (such as creating the
   * SVC_HANDLER as an "active object" via multi-threading or
   * multi-processing).
   */
  virtual int activate_svc_handler (SVC_HANDLER *svc_handler);
  /// @}

  /// Creates and registers ACE_NonBlocking_Connect_Handler.
  int nonblocking_connect (SVC_HANDLER *,
                           const ACE_Synch_Options &);

  /// Implementation of the connect methods.
  virtual int connect_i (SVC_HANDLER *&svc_handler,
                         SVC_HANDLER **sh_copy,
                         const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                         const ACE_Synch_Options &synch_options,
                         const typename PEER_CONNECTOR::PEER_ADDR &local_addr,
                         int reuse_addr,
                         int flags,
                         int perms);

  /// Return the handle set representing the non-blocking connects in
  /// progress.
  ACE_Unbounded_Set<ACE_HANDLE> &non_blocking_handles () override;

  /// @name Dynamic linking hooks
  /// @{

  /// Default version does no work and returns -1.  Must be overloaded
  /// by application developer to do anything meaningful.
  int init (int argc, ACE_TCHAR *argv[]) override;

  /// Calls handle_close() to shutdown the Connector gracefully.
  int fini () override;

  /// Default version returns address info in @a strp.
  int info (ACE_TCHAR **strp, size_t length) const override;
  /// @}

  /// @name Service management hooks
  /// @{

  /// Default version does no work and returns -1.  Must be overloaded
  /// by application developer to do anything meaningful.
  int suspend () override;

  /// Default version does no work and returns -1.  Must be overloaded
  /// by application developer to do anything meaningful.
  int resume () override;
  /// @}

private:
  /// This is the peer connector factory.
  PEER_CONNECTOR connector_;

  /// Pointer to the Reactor.
  ACE_Reactor *reactor_;

  /// Handle set representing the non-blocking connects in progress.
  ACE_Unbounded_Set<ACE_HANDLE> non_blocking_handles_;
};

/**
 * @class ACE_Strategy_Connector
 *
 * @brief Abstract factory for creating a service handler
 * (SVC_HANDLER), connecting the SVC_HANDLER, and activating the
 * SVC_HANDLER.
 *
 * Implements a flexible and extensible set of strategies for
 * actively establishing connections with clients.  There are
 * three main strategies: (1) creating a SVC_HANDLER, (2)
 * actively initiating a new connection from the client,
 * and (3) activating the SVC_HANDLER with a
 * particular concurrency mechanism after the connection is established.
 */
template <class SVC_HANDLER, typename PEER_CONNECTOR>
class ACE_Strategy_Connector
  : public ACE_Connector <SVC_HANDLER, PEER_CONNECTOR>
{
public:
  /// @name Strategy types
  /// @{
  using creation_strategy_type = ACE_Creation_Strategy<SVC_HANDLER>;
  using connect_strategy_type = ACE_Connect_Strategy<SVC_HANDLER, PEER_CONNECTOR>;
  using concurrency_strategy_type = ACE_Concurrency_Strategy<SVC_HANDLER>;
  using base_type = ACE_Connector<SVC_HANDLER, PEER_CONNECTOR>;

  using CREATION_STRATEGY = ACE_Creation_Strategy<SVC_HANDLER>;
  using CONNECT_STRATEGY = ACE_Connect_Strategy<SVC_HANDLER, PEER_CONNECTOR>;
  using CONCURRENCY_STRATEGY = ACE_Concurrency_Strategy<SVC_HANDLER>;
  using SUPER = ACE_Connector<SVC_HANDLER, PEER_CONNECTOR>;
  /// @}

  /**
   * Initialize a connector.  @a flags indicates how SVC_HANDLER's
   * should be initialized prior to being activated.  Right now, the
   * only flag that is processed is ACE_NONBLOCK, which enabled
   * non-blocking I/O on the SVC_HANDLER when it is opened.
   */
  ACE_Strategy_Connector (ACE_Reactor *r = ACE_Reactor::instance (),
                          ACE_Creation_Strategy<SVC_HANDLER> * = nullptr,
                          ACE_Connect_Strategy<SVC_HANDLER, PEER_CONNECTOR> * = nullptr,
                          ACE_Concurrency_Strategy<SVC_HANDLER> * = nullptr,
                          int flags = 0);

  /**
   * Initialize a connector.  @a flags indicates how SVC_HANDLER's
   * should be initialized prior to being activated.  Right now, the
   * only flag that is processed is ACE_NONBLOCK, which enabled
   * non-blocking I/O on the SVC_HANDLER when it is opened.
   * Default strategies would be created and used.
   */
  virtual int open (ACE_Reactor *r,
                    int flags);

  /**
   * Initialize a connector.  @a flags indicates how SVC_HANDLER's
   * should be initialized prior to being activated.  Right now, the
   * only flag that is processed is ACE_NONBLOCK, which enabled
   * non-blocking I/O on the SVC_HANDLER when it is opened.
   */
  virtual int open (ACE_Reactor *r = ACE_Reactor::instance (),
                    ACE_Creation_Strategy<SVC_HANDLER> * = nullptr,
                    ACE_Connect_Strategy<SVC_HANDLER, PEER_CONNECTOR> * = nullptr,
                    ACE_Concurrency_Strategy<SVC_HANDLER> * = nullptr,
                    int flags = 0);

  /// Shutdown a connector and release resources.
  virtual ~ACE_Strategy_Connector ();

  /// Close down the Connector
  virtual int close ();

  // = Strategies accessors
  virtual ACE_Creation_Strategy<SVC_HANDLER> *creation_strategy () const;
  virtual ACE_Connect_Strategy<SVC_HANDLER, PEER_CONNECTOR> *connect_strategy () const;
  virtual ACE_Concurrency_Strategy<SVC_HANDLER> *concurrency_strategy () const;

  /// Declare the dynamic allocation hooks.
  ACE_ALLOC_HOOK_DECLARE;

protected:
  // = The following three methods define the <Connector>'s strategies
  // for creating, connecting, and activating SVC_HANDLER's,
  // respectively.

  /**
   * Bridge method for creating a SVC_HANDLER.  The strategy for
   * creating a SVC_HANDLER are configured into the Connector via
   * it's @c creation_strategy_.  The default is to create a new
   * SVC_HANDLER only if @a sh == 0, else @a sh is unchanged.
   * However, subclasses can override this policy to perform
   * SVC_HANDLER creation in any way that they like (such as
   * creating subclass instances of SVC_HANDLER, using a singleton,
   * dynamically linking the handler, etc.).  Returns -1 if failure,
   * else 0.
   */
  virtual int make_svc_handler (SVC_HANDLER *&sh);

  /**
   * Bridge method for connecting the new connection into the
   * SVC_HANDLER.  The default behavior delegates to the
   * @c PEER_CONNECTOR::connect in the @c Connect_Strategy.
   */
  virtual int connect_svc_handler (SVC_HANDLER *&sh,
                                   const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                                   ACE_Time_Value *timeout,
                                   const typename PEER_CONNECTOR::PEER_ADDR &local_addr,
                                   int reuse_addr,
                                   int flags,
                                   int perms);

  /**
   * Bridge method for connecting the new connection into the
   * SVC_HANDLER.  The default behavior delegates to the
   * @c PEER_CONNECTOR::connect in the @c Connect_Strategy.
   * @a sh_copy is used to obtain a copy of the @a sh pointer, but that
   * can be kept in the stack; the motivation is a bit too long to
   * include here, but basically we want to modify @a sh safely, using
   * the internal locks in the Connect_Strategy, while saving a TSS
   * copy in @a sh_copy, usually located in the stack.
   */
  virtual int connect_svc_handler (SVC_HANDLER *&sh,
                                   SVC_HANDLER *&sh_copy,
                                   const typename PEER_CONNECTOR::PEER_ADDR &remote_addr,
                                   ACE_Time_Value *timeout,
                                   const typename PEER_CONNECTOR::PEER_ADDR &local_addr,
                                   int reuse_addr,
                                   int flags,
                                   int perms);

  /**
   * Bridge method for activating a SVC_HANDLER with the appropriate
   * concurrency strategy.  The default behavior of this method is to
   * activate the SVC_HANDLER by calling its @c open method (which
   * allows the SVC_HANDLER to define its own concurrency strategy).
   * However, subclasses can override this strategy to do more
   * sophisticated concurrency activations (such as creating the
   * SVC_HANDLER as an "active object" via multi-threading or
   * multi-processing).
   */
  virtual int activate_svc_handler (SVC_HANDLER *svc_handler);

  // = Strategy objects.

  /// Creation strategy for an Connector.
  CREATION_STRATEGY *creation_strategy_;

  /// True if Connector created the creation strategy and thus should
  /// delete it, else false.
  bool delete_creation_strategy_;

  /// Connect strategy for a Connector.
  CONNECT_STRATEGY *connect_strategy_;

  /// True if Connector created the connect strategy and thus should
  /// delete it, else false.
  bool delete_connect_strategy_;

  /// Concurrency strategy for a Connector.
  CONCURRENCY_STRATEGY *concurrency_strategy_;

  /// True if Connector created the concurrency strategy and thus should
  /// delete it, else false.
  bool delete_concurrency_strategy_;
};

ACE_END_VERSIONED_NAMESPACE_DECL

#include "ace/Connector.cpp"

#include /**/ "ace/post.h"

#endif /* ACE_CONNECTOR_H */
