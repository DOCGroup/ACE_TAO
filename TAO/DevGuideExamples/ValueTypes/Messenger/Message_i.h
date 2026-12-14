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
    const char* address,
    const char* user,
    const char* subject,
    const char* txt
    );

  MessageImpl(
    ::Message::AddrList &address,
    const char* user,
    const char* subject,
    const char* txt
    );

  ::CORBA::ValueBase *_copy_value () override;

  ::Message::AddrList* getAddresses() override;
  virtual void addAddress(const char*);

  char* user() override;
  virtual void user(const char*);

  char* subject() override;
  virtual void subject(const char*);

  char* text() override;
  virtual void text(const char*);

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
