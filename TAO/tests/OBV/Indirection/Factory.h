#include "tao/Valuetype/ValueFactory.h"
#include "tao/ORB.h"
#include "MessengerC.h"

/// The ORB runtime assumes ownership of values returned by these factories.
class NodeFactory : public CORBA::ValueFactoryBase
{
 public:
  static void register_new_factory(CORBA::ORB& orb);
  CORBA::ValueBase* create_for_unmarshal() override;
};


class BoxedValueFactory : public CORBA::ValueFactoryBase
{
 public:
  static void register_new_factory(CORBA::ORB& orb);
  CORBA::ValueBase* create_for_unmarshal() override;
};


class BaseValueFactory : public CORBA::ValueFactoryBase
{
 public:
  static void register_new_factory(CORBA::ORB& orb);
  CORBA::ValueBase* create_for_unmarshal() override;
};


class TValueFactory : public CORBA::ValueFactoryBase
{
 public:
  static void register_new_factory (CORBA::ORB& orb);
  CORBA::ValueBase *create_for_unmarshal () override;
};

class ConfigValueFactory : public CORBA::ValueFactoryBase
{
 public:
  static void register_new_factory (CORBA::ORB& orb);
  CORBA::ValueBase *create_for_unmarshal () override;
};

class ConfigValueImpl : public ::OBV_demo::value::idl::ConfigValue
{
public:
  ConfigValueImpl (char const *name, char const *value);
};

