/**
 * @file HTTPS_URL.h
 *
 * @author Martin Corino <mcorino@remedy.nl>
 */

#ifndef ACE_HTTPS_URL_H
#define ACE_HTTPS_URL_H

#include /**/ "ace/pre.h"

#include /**/ "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/INet/INet_SSL_Export.h"
#include "ace/INet/HTTP_URL.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

namespace ACE
  {
    namespace HTTPS
      {
        /**
        * @class ACE_HTTPS_URL
        *
        * @brief Implements HTTPS url support.
        *
        */
        class ACE_INET_SSL_Export URL
          : public ACE::HTTP::URL
          {
            public:
              URL ();
              URL (ACE_CString const& url_string);
              URL (URL const& url);
              virtual ~URL ();

              URL& operator =(URL const& url);

              virtual ACE_CString const& get_scheme () const;

              virtual ACE_CString get_request_uri () const;

              virtual u_short default_port () const;

              static char const* PROTOCOL;

              static ACE_CString const& protocol ();

              enum
              {
                HTTPS_PORT = 443
              };

            protected:
              virtual ACE::INet::ClientRequestHandler* create_default_request_handler () const;

            private:
              class Factory
                : public ACE::INet::URL_Base::Factory
                {
                  public:
                    Factory ();
                    virtual ~Factory ();
                    virtual ACE_CString const& protocol ();
                    virtual ACE::INet::URL_Base* create_from_string (ACE_CString const& url_string);
                };

              typedef ACE_Singleton<Factory,
                                    ACE_Null_Mutex> TURLFactorySingleton;
              static Factory const& factory_;
          };
      }
  }

ACE_END_VERSIONED_NAMESPACE_DECL

#if defined (__ACE_INLINE__)
#include "ace/INet/HTTPS_URL.inl"
#endif

#include /**/ "ace/post.h"
#endif /* ACE_HTTPS_URL_H */
