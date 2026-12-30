#ifndef FOO_I_H
#define FOO_I_H

#include "FooS.h"
#include "CallbackC.h"
#include "ace/SString.h"

class FooServantList;

class Foo_i : public virtual POA_Foo
{
  public:
    Foo_i(char const* servant_name, FooServantList* mgr);
    ~Foo_i () override = default;
    Foo_i (Foo_i const &) = delete;
    Foo_i (Foo_i &&) = delete;
    Foo_i &operator= (Foo_i const &) = delete;
    Foo_i &operator= (Foo_i &&) = delete;

    void op1 () override;

    void op2 (CORBA::Long value) override;

    CORBA::Long op3 () override;

    void op4 (CORBA::Long value) override;

    void op5 () override;

    CORBA::Boolean op6 (
        char const * user_name,
        char *& message) override;

    void test_unbounded_string_arg (
        char const * message) override;

    void test_bounded_string_arg (
        char const * message) override;

    void test_fixed_array_arg (::Fixed_Array const message) override;

    void test_var_array_arg (::Var_Array const messages) override;

    void test_bounded_var_size_arg (
        ::Bounded_Var_Size const & message) override;

    void test_unbounded_var_size_arg (
        ::Unbounded_Var_Size const & message) override;

    void test_fixed_size_arg (
        ::TimeOfDay const & t) override;

    void test_fixed_size_arg_two_way (
        ::TimeOfDay const & t) override;

    void test_special_basic_arg (
        ::CORBA::Boolean value) override;

    void test_objref_arg (
        ::Callback_ptr cb) override;

    void callback_object (
        ::Callback_ptr cb) override;

    void test_callback () override;

    void done () override;

    void active (bool const flag);

    bool active () const;

  private:
    using AtomicLong = ACE_Atomic_Op <TAO_SYNCH_MUTEX, CORBA::Long>;
    using AtomicUnsigned = ACE_Atomic_Op <TAO_SYNCH_MUTEX, unsigned>;
    using AtomicBool = ACE_Atomic_Op <TAO_SYNCH_MUTEX, bool>;

    AtomicLong value_;
    AtomicUnsigned count_op1_;
    AtomicUnsigned count_op2_;
    AtomicUnsigned count_op3_;
    AtomicUnsigned count_op4_;
    AtomicUnsigned count_op5_;

    ACE_CString     servant_name_;
    FooServantList *mgr_;
    AtomicBool      active_;
    Callback_var callback_;
};

#endif
