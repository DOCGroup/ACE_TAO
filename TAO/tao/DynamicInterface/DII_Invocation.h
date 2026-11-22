/**
 *  @file DII_Invocation.h
 *  @brief The DII invocation classes.
 *  @author Carlos O'Ryan <coryan@cs.wustl.edu>
 *  @author Alexander Babu Arulanthu <alex@cs.wustl.edu>
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */

#ifndef TAO_DII_INVOCATION_H
#define TAO_DII_INVOCATION_H

#include /**/ "ace/pre.h"

#include "tao/DynamicInterface/dynamicinterface_export.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
#  pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "tao/Synch_Invocation.h"
#include "tao/Messaging/Asynch_Invocation.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

class TAO_DII_Deferred_Reply_Dispatcher;
class TAO_DII_Asynch_Reply_Dispatcher;

namespace Dynamic
{
  class ParameterList;
}

namespace TAO
{
  class TAO_DynamicInterface_Export DII_Invocation:
    public Synch_Twoway_Invocation
  {
  public:
    DII_Invocation () = delete;
    DII_Invocation (DII_Invocation const &) = delete;
    DII_Invocation &operator= (DII_Invocation const &) = delete;
    DII_Invocation (DII_Invocation &&) = delete;
    DII_Invocation &operator= (DII_Invocation &&) = delete;
    friend class DII_Invocation_Adapter;

    DII_Invocation (CORBA::Object_ptr otarget,
                    Profile_Transport_Resolver &resolver,
                    TAO_Operation_Details &detail,
                    CORBA::ExceptionList *excp,
                    CORBA::Request_ptr req,
                    bool response_expected = true);

    DII_Invocation () = delete;
    DII_Invocation (DII_Invocation const &) = delete;
    DII_Invocation &operator= (DII_Invocation const &) = delete;
    DII_Invocation (DII_Invocation &&) = delete;
    DII_Invocation &operator= (DII_Invocation &&) = delete;

#if TAO_HAS_INTERCEPTORS ==1
    virtual Dynamic::ParameterList *arguments ();
#endif /*TAO_HAS_INTERCEPTORS == 1*/

  protected:
    Invocation_Status handle_user_exception (TAO_InputCDR &cdr) override;

  private:
    CORBA::ExceptionList *excp_list_ {};

    /// Back pointer to the DII request that created us.
    CORBA::Request_ptr host_ {};
  };

  class TAO_DynamicInterface_Export DII_Deferred_Invocation
    : public Asynch_Remote_Invocation
  {
  public:
    DII_Deferred_Invocation () = delete;
    DII_Deferred_Invocation (DII_Deferred_Invocation const &) = delete;
    DII_Deferred_Invocation &operator= (DII_Deferred_Invocation const &) = delete;
    DII_Deferred_Invocation (DII_Deferred_Invocation &&) = delete;
    DII_Deferred_Invocation &operator= (DII_Deferred_Invocation &&) = delete;
    friend class DII_Deferred_Invocation_Adapter;

    DII_Deferred_Invocation (CORBA::Object_ptr otarget,
                             Profile_Transport_Resolver &resolver,
                             TAO_Operation_Details &detail,
                             TAO_DII_Deferred_Reply_Dispatcher *rd,
                             bool response_expected = true);

    DII_Deferred_Invocation () = delete;
    DII_Deferred_Invocation (DII_Deferred_Invocation const &) = delete;
    DII_Deferred_Invocation &operator= (DII_Deferred_Invocation const &) = delete;
    DII_Deferred_Invocation (DII_Deferred_Invocation &&) = delete;
    DII_Deferred_Invocation &operator= (DII_Deferred_Invocation &&) = delete;

#if TAO_HAS_INTERCEPTORS ==1
    virtual Dynamic::ParameterList *arguments ();
#endif /*TAO_HAS_INTERCEPTORS == 1*/
  };
}

TAO_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"

#endif /* TAO_DII_INVOCATION_H */
