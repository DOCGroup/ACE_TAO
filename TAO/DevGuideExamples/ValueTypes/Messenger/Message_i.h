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

  virtual ::CORBA::ValueBase *_copy_value ();

  virtual ::Message::AddrList* getAddresses();
  virtual void addAddress(char const*);

  virtual char* user();
  virtual void user(char const*);

  virtual char* subject();
  virtual void subject(char const*);

  virtual char* text();
  virtual void text(char const*);

  virtual void print();

protected:
  virtual ~MessageImpl();
};

class MessageFactory
  : public virtual CORBA::ValueFactoryBase
{
public:
  static void register_new_factory(CORBA::ORB& orb);

private:
  virtual CORBA::ValueBase* create_for_unmarshal();
};

#endif
