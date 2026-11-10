/**
 *  @file HTIOP_Connection_Handler.h
 *  @author Priyanka Gontla <gontla_p@ociweb.com>
 */

#ifndef HTIOP_CONNECTION_HANDLER_H
#define HTIOP_CONNECTION_HANDLER_H
#include /**/ "ace/pre.h"

#include "orbsvcs/HTIOP/HTIOP_Transport.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/corbafwd.h"
#include "tao/Wait_Strategy.h"
#include "tao/Connection_Handler.h"

#include "ace/Acceptor.h"
#include "ace/Reactor.h"
#include "ace/Svc_Handler.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace TAO
{
  namespace HTIOP
  {
    /**
     * @class HTIOP_Connection_Handler
     *
     * @brief  Handles requests on a single connection.
     *
     * The Connection handler which is common for the Acceptor and
     * the Connector
     */

    class HTIOP_Export Connection_Handler : public SVC_HANDLER,
                                            public TAO_Connection_Handler
    {
    public:
      explicit Connection_Handler (ACE_Thread_Manager* t = nullptr);

      /// Constructor.
      explicit Connection_Handler (TAO_ORB_Core *orb_core);
      Connection_Handler (Connection_Handler const&) = delete;
      Connection_Handler (Connection_Handler&&) = delete;
      Connection_Handler& operator= (Connection_Handler const&) = delete;
      Connection_Handler& operator= (Connection_Handler&&) = delete;

      /// Destructor.
      ~Connection_Handler () override;
      Connection_Handler (Connection_Handler const&) = delete;
      Connection_Handler (Connection_Handler&&) = delete;
      Connection_Handler& operator= (Connection_Handler const&) = delete;
      Connection_Handler& operator= (Connection_Handler&&) = delete;

      /// Called by @c Strategy_Acceptor when the handler is completely
      /// connected.  Argument is unused.
      int open (void *) override;

      int open_handler (void *) override;

#if 0  // for now, an active version of HTIOP is not defined, but the
       // methods are kept here as a place-holder.

      /// @name Active object methods
      /// @{
      virtual int activate (long flags = THR_NEW_LWP,
                            int n_threads = 1,
                            int force_active = 0,
                            long priority = ACE_DEFAULT_THREAD_PRIORITY,
                            int grp_id = -1,
                            ACE_Task_Base *task = nullptr,
                            ACE_hthread_t thread_handles[] = nullptr,
                            void *stack[] = nullptr,
                            size_t stack_size[] = nullptr,
                            ACE_thread_t  thread_names[] = nullptr);

      /// Only used when the handler is turned into an active object by
      /// calling @c activate.  This serves as the event loop in such cases.
      int svc () override;
      /// @}
#endif /* 0 */

      /// @name Event Handler overloads
      /// @{
      int resume_handler () override;
      int close_connection () override;
      int handle_input (ACE_HANDLE) override;
      int handle_output (ACE_HANDLE) override;
      int handle_close (ACE_HANDLE, ACE_Reactor_Mask) override;
      int close (u_long = 0) override;
      /// @}

      /// Add ourselves to Cache.
      int add_transport_to_cache ();

      /// Process @c listen_list.
      int process_listen_point_list (::HTIOP::ListenPointList &listen_list);

      ///Set the Diff-Serv codepoint if the Policy dicates the setting of
      ///Network Priority This method is a no-op, but implemented to
      ///satisfy the base class interface.
      int set_dscp_codepoint (CORBA::Boolean set_network_priority) override;
      int set_dscp_codepoint (CORBA::Long dscp) override;

      /// @name TAO_Connection_Handler overloads
      /// @{
      int release_os_resources () override;
      int handle_write_ready (ACE_Time_Value const *timeout) override;
      /// @}

    private:
    };
  }
}

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"
#endif /* HTIOP_CONNECTION_HANDLER_H */
