#ifndef FOO_I_H
#define FOO_I_H

#include "FooS.h"


class Foo_i
{
  public:
    Foo_i(unsigned num_clients);
    virtual ~Foo_i () = default;
    Foo_i (Foo_i const &) = delete;
    Foo_i (Foo_i &&) = delete;
    Foo_i &operator= (Foo_i const &) = delete;
    Foo_i &operator= (Foo_i &&) = delete;

    virtual void op1 ();

    virtual void op2 (CORBA::Long value);

    virtual CORBA::Long op3 ();

    virtual void op4 (CORBA::Long value);

    virtual void op5 ();

    virtual void done ();


  private:
    CORBA::Long value_;
    unsigned num_clients_;

    CORBA::ORB_var orb_;

    unsigned count_op1_;
    unsigned count_op2_;
    unsigned count_op3_;
    unsigned count_op4_;
    unsigned count_op5_;
};

#endif
