#ifndef FOO_I_H
#define FOO_I_H

#include "FooS.h"
#include "CallbackC.h"
#include "ace/SString.h"
#include "ace/CORBA_macros.h"
#include "tao/Environment.h"

class FooServantList;

class Foo_i : public virtual POA_Foo
{
  public:
    Foo_i(const char* servant_name);
    ~Foo_i() override;
    Foo_i (Foo_i const &) = delete;
    Foo_i (Foo_i &&) = delete;
    Foo_i & operator= (Foo_i const &) = delete;
    Foo_i & operator= (Foo_i &&) = delete;

    void op1() override;

    void op2(CORBA::Long value) override;

    CORBA::Long op3() override;

    void op4(CORBA::Long value) override;

    void op5() override;

    CORBA::Boolean op6 (
        const char * user_name,
        char *& message
      ) override;

    void test_unbounded_string_arg (
        const char * message
      ) override;

    void test_bounded_string_arg (
        char const * message
      ) override;

    virtual void test_fixed_array_arg (
        const ::Fixed_Array message
      );

    virtual void test_var_array_arg (
        const ::Var_Array messages
      );

    void test_bounded_var_size_arg (
        const ::Bounded_Var_Size & message
      ) override;

    void test_unbounded_var_size_arg (
        const ::Unbounded_Var_Size & message
      ) override;

    void test_fixed_size_arg (
        const ::TimeOfDay & t
      ) override;

    void test_fixed_size_arg_two_way (
        const ::TimeOfDay & t
      ) override;

    void test_special_basic_arg (
        ::CORBA::Boolean value
      ) override;

    void test_objref_arg (
        ::Callback_ptr cb
      ) override;

    void callback_object (
        ::Callback_ptr cb
      ) override;

    void test_callback (
      ) override;

    void done() override;


  private:
    CORBA::Long value_;

    unsigned count_op1_;
    unsigned count_op2_;
    unsigned count_op3_;
    unsigned count_op4_;
    unsigned count_op5_;

    ACE_CString     servant_name_;
    Callback_var    callback_;
};

#endif
