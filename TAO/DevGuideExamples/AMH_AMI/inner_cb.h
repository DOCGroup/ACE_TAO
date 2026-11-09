#ifndef INNER_CB_H
#define INNER_CB_H

#include "innerS.h"
#include "middleC.h"

class  Inner_callback_i : public virtual POA_AMI_InnerHandler
{
public:
  Inner_callback_i (PortableServer::POA_ptr p,
                    AMH_MiddleResponseHandler_ptr rh);

  ~Inner_callback_i () override;

  void answer (char const *ami_return_val) override;

  void answer_excep (Messaging::ExceptionHolder *excep_holder) override;

  Inner_callback_i (Inner_callback_i const &) = delete;
  Inner_callback_i (Inner_callback_i &&) = delete;
  Inner_callback_i &operator= (Inner_callback_i const &) = delete;
  Inner_callback_i &operator= (Inner_callback_i &&) = delete;

  void answer (char const *ami_return_val) override;

  void answer_excep (Messaging::ExceptionHolder *excep_holder) override;

private:
  PortableServer::POA_var poa_;
  AMH_MiddleResponseHandler_var response_handler_;
};

#endif
