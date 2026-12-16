#ifndef _DLL_SERVICE_H_
#define _DLL_SERVICE_H_

#include "DLL_Service_export.h"

class ACE_DLL_SERVICE_Export ACE_DLL_Service
{
public:
  ACE_DLL_Service ();

  virtual ~ACE_DLL_Service ();

  ACE_DLL_Service (ACE_DLL_Service const &) = delete;
  ACE_DLL_Service (ACE_DLL_Service &&) = delete;
  ACE_DLL_Service &operator= (ACE_DLL_Service const &) = delete;
  ACE_DLL_Service &operator= (ACE_DLL_Service &&) = delete;

  virtual int init (int , ACE_TCHAR * []);

  virtual int fini ();

  /// This is only here for destruction purposes
  virtual void destroy ();
};

#define ACE_DLL_SERVICE_DECL(export_macro, symbol) \
  extern "C" export_macro ACE_DLL_Service * symbol ()

#define ACE_DLL_SERVICE_IMPL(classname, symbol) \
  ACE_DLL_Service * symbol () \
  { \
    classname * service {}; \
    ACE_NEW_RETURN (service, classname (), 0); \
    return service; \
  }

#endif
