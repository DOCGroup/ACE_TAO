#ifndef MESSAGE_I_H
#define MESSAGE_I_H

#include "MessengerC.h"

#include "tao/Valuetype/ValueFactory.h"

class MessageImpl : public virtual OBV_Message,
                    public virtual CORBA::DefaultValueRefCountBase
{
public:
  MessageImpl () = default;

  MessageImpl (char const *address, char const *user, char const *subject, char const *txt);

  MessageImpl(
    ::Message::AddrList &address,
    char const* user,
    char const* subject,
    char const* txt
    );
  MessageImpl (MessageImpl const &) = delete;
  MessageImpl (MessageImpl &&) = delete;
  MessageImpl &operator= (MessageImpl const &) = delete;
  MessageImpl &operator= (MessageImpl &&) = delete;

  ::CORBA::ValueBase *_copy_value () override;

  ::Message::AddrList *getAddresses () override;
  void addAddress(char const*) override;

  char *user () override;
  void user(char const*) override;

  char *subject () override;
  void subject(char const*) override;

  char *text () override;
  void text(char const*) override;

  void print () override;

protected:
  ~MessageImpl () override = default;
};

class MessageFactory
  : public virtual CORBA::ValueFactoryBase
{
public:
  MessageFactory &operator= (MessageFactory const &) = delete;
  MessageFactory &operator= (MessageFactory &&) = delete;
  static void register_new_factory (CORBA::ORB &orb);

private:
  CORBA::ValueBase *create_for_unmarshal () override;
};

#endif
