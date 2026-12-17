#ifndef JAWS_DATAGRAM_H
#define JAWS_DATAGRAM_H

#include "ace/Addr.h"
#include "ace/Synch.h"
#include "ace/Singleton.h"
#include "ace/SOCK_Dgram.h"

#include "jaws3/Export.h"
#include "jaws3/Event_Completer.h"

class JAWS_Export JAWS_Datagram_Impl
{
public:
  virtual ~JAWS_Datagram_Impl () {}

  /// The address to @a new_dgram is passed back as the data member of
  /// the JAWS_Event_Result that is returned to the completer.
  virtual void accept ( ACE_Addr const &local_sap
                      , ACE_SOCK_Dgram &new_dgram
                      , JAWS_Event_Completer *completer
                      , void *act = nullptr
                      ) = 0;
  // The address to new_dgram is passed back as the data member of
  // the JAWS_Event_Result that is returned to the completer.

  /// The address to @a new_dgram is passed back as the data member of
  /// the JAWS_Event_Result that is returned to the completer.
  /// ADDR_ANY is assumed for the local access point.
  virtual void connect ( ACE_Addr const &remote_sap
                       , ACE_SOCK_Dgram &new_dgram
                       , JAWS_Event_Completer *completer
                       , void *act = nullptr
                       ) = 0;
  // The address to new_dgram is passed back as the data member of
  // the JAWS_Event_Result that is returned to the completer.
  // ADDR_ANY is assumed for the local access point.

  /// The address to @a new_dgram is passed back as the data member of
  /// the JAWS_Event_Result that is returned to the completer.
  /// Use the specified local access point.
  virtual void connect ( ACE_Addr const &remote_sap
                       , ACE_SOCK_Dgram &new_dgram
                       , ACE_Addr const &local_sap
                       , JAWS_Event_Completer *completer
                       , void *act = nullptr
                       ) = 0;
  // The address to new_dgram is passed back as the data member of
  // the JAWS_Event_Result that is returned to the completer.
  // Use the specified local access point.

  /// The address to @a new_dgram is passed back as the data member of
  /// the JAWS_Event_Result that is returned to the completer.
  virtual void accept ( ACE_Addr const &local_sap
                      , ACE_SOCK_Dgram &new_dgram
                      , JAWS_Event_Completer *completer
                      , ACE_Time_Value const &timeout
                      , void *act = nullptr
                      ) = 0;
  // The address to new_dgram is passed back as the data member of
  // the JAWS_Event_Result that is returned to the completer.

  /// The address to @a new_dgram is passed back as the data member of
  /// the JAWS_Event_Result that is returned to the completer.
  /// ADDR_ANY is assumed for the local access point.
  virtual void connect ( ACE_Addr const &remote_sap
                       , ACE_SOCK_Dgram &new_dgram
                       , JAWS_Event_Completer *completer
                       , ACE_Time_Value const &timeout
                       , void *act = nullptr
                       ) = 0;
  // The address to new_dgram is passed back as the data member of
  // the JAWS_Event_Result that is returned to the completer.
  // ADDR_ANY is assumed for the local access point.

  /// The address to @a new_dgram is passed back as the data member of
  /// the JAWS_Event_Result that is returned to the completer.
  /// Use the specified local access point.
  virtual void connect ( ACE_Addr const &remote_sap
                       , ACE_SOCK_Dgram &new_dgram
                       , ACE_Addr const &local_sap
                       , JAWS_Event_Completer *completer
                       , ACE_Time_Value const &timeout
                       , void *act = nullptr
                       ) = 0;
  // The address to new_dgram is passed back as the data member of
  // the JAWS_Event_Result that is returned to the completer.
  // Use the specified local access point.
};

class JAWS_Export JAWS_Datagram
{
public:
  JAWS_Datagram (JAWS_Datagram_Impl *impl = nullptr);

  static JAWS_Datagram * instance ()
  {
    return ACE_Singleton<JAWS_Datagram, ACE_SYNCH_MUTEX>::instance ();
  }

  void accept ( ACE_Addr const &local_sap
              , ACE_SOCK_Dgram &new_dgram
              , JAWS_Event_Completer *completer
              , void *act = nullptr
              );

  void connect ( ACE_Addr const &remote_sap
               , ACE_SOCK_Dgram &new_dgram
               , JAWS_Event_Completer *completer
               , void *act = nullptr
               );

  void connect ( ACE_Addr const &remote_sap
               , ACE_SOCK_Dgram &new_dgram
               , ACE_Addr const &local_sap
               , JAWS_Event_Completer *completer
               , void *act = nullptr
               );

  void accept ( ACE_Addr const &local_sap
              , ACE_SOCK_Dgram &new_dgram
              , JAWS_Event_Completer *completer
              , ACE_Time_Value const &timeout
              , void *act = nullptr
              );

  void connect ( ACE_Addr const &remote_sap
               , ACE_SOCK_Dgram &new_dgram
               , JAWS_Event_Completer *completer
               , ACE_Time_Value const &timeout
               , void *act = nullptr
               );

  void connect ( ACE_Addr const &remote_sap
               , ACE_SOCK_Dgram &new_dgram
               , ACE_Addr const &local_sap
               , JAWS_Event_Completer *completer
               , ACE_Time_Value const &timeout
               , void *act = nullptr
               );

private:
  JAWS_Datagram_Impl *impl_;
};

#endif /* JAWS_DATAGRAM_H */
