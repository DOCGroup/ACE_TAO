#ifndef MESSAGE_I_H
#define MESSAGE_I_H

#include "MessengerC.h"

#include "tao/Valuetype/ValueFactory.h"

class MessageImpl : public virtual OBV_Message,
                    public virtual CORBA::DefaultValueRefCountBase
{
public:
  MessageImpl();

  MessageImpl(
    char const* address,
    char const* user,
    char const* subject,
    char const* txt
    );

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

  ::Message::AddrList* getAddresses() override;
  virtual void addAddress(char const*);

  char* user() override;
  virtual void user(char const*);

  char* subject() override;
  virtual void subject(char const*);

  char* text() override;
  virtual void text(char const*);

  void print() override;

protected:
  ~MessageImpl() override;
};

class MessageFactory
  : public virtual CORBA::ValueFactoryBase
{
public:
  static void register_new_factory(CORBA::ORB& orb);

private:
  CORBA::ValueBase* create_for_unmarshal() override;
};

#endif
