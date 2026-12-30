#include "orbsvcs/Trader/Interpreter.h"
#include <cstring>
#include <memory>
#include "orbsvcs/Trader/Constraint_Visitors.h"
#include "ace/OS_NS_string.h"

template<class T> class Literal_Interpreter;

template<class T>
class Literal_Visitor: public TAO_Constraint_Visitor
{
public:
  Literal_Visitor (Literal_Interpreter<T> * const interp);
  ~Literal_Visitor () override;
  Literal_Visitor (Literal_Visitor const &) = delete;
  Literal_Visitor (Literal_Visitor &&) = delete;
  Literal_Visitor &operator= (Literal_Visitor const &) = delete;
  Literal_Visitor &operator= (Literal_Visitor &&) = delete;

  int visit_constraint (TAO_Unary_Constraint *) override;

  int visit_with (TAO_Unary_Constraint *) override { return 1; }
  int visit_min (TAO_Unary_Constraint *) override { return 1; }
  int visit_max (TAO_Unary_Constraint *) override { return 1; }
  int visit_first (TAO_Noop_Constraint *) override { return 1; }
  int visit_random (TAO_Noop_Constraint *) override { return 1; }

  int visit_and (TAO_Binary_Constraint *) override { return 1; }
  int visit_or (TAO_Binary_Constraint *) override { return 1; }
  int visit_not (TAO_Unary_Constraint *) override { return 1; }

  int visit_exist (TAO_Unary_Constraint *) override { return 1; }
  int visit_unary_minus (TAO_Unary_Constraint *) override { return 1; }

  int visit_add (TAO_Binary_Constraint *) override { return 1; }
  int visit_sub (TAO_Binary_Constraint *) override { return 1; }
  int visit_mult (TAO_Binary_Constraint *) override { return 1; }
  int visit_div (TAO_Binary_Constraint *) override { return 1; }

  int visit_twiddle (TAO_Binary_Constraint *) override { return 1; }
  int visit_in (TAO_Binary_Constraint *) override { return 1; }

  int visit_less_than (TAO_Binary_Constraint *) override { return 1; }
  int visit_less_than_equal (TAO_Binary_Constraint *) override { return 1; }
  int visit_greater_than (TAO_Binary_Constraint *) override { return 1; }
  int visit_greater_than_equal (TAO_Binary_Constraint *) override { return 1; }
  int visit_equal (TAO_Binary_Constraint *) override { return 1; }
  int visit_not_equal (TAO_Binary_Constraint *) override { return 1; }

  int visit_literal (TAO_Literal_Constraint *) override;
  int visit_property (TAO_Property_Constraint *) override { return 1; }

private:
  Literal_Interpreter<T> *interp_ {};
};

template<class T>
Literal_Visitor<T>::Literal_Visitor (Literal_Interpreter<T> * const interp) : interp_ (interp)
{
}

template<class T>
Literal_Visitor<T>::~Literal_Visitor () = default;

template<class T> int
Literal_Visitor<T>::visit_constraint (TAO_Unary_Constraint *c)
{
  return c->operand ()->accept (this);
}

template<class T> int
Literal_Visitor<T>::visit_literal (TAO_Literal_Constraint *literal)
{
  this->interp_->constraint (*literal);
  return 1;
}

template<class T>
class Literal_Interpreter: public TAO_Interpreter
{
public:
  Literal_Interpreter ();
  virtual ~Literal_Interpreter ();
  Literal_Interpreter (Literal_Interpreter const &) = delete;
  Literal_Interpreter (Literal_Interpreter &&) = delete;
  Literal_Interpreter &operator= (Literal_Interpreter const &) = delete;
  Literal_Interpreter &operator= (Literal_Interpreter &&) = delete;

  bool test (char const *str, T expected);
  void constraint (TAO_Literal_Constraint const &constraint);
  TAO_Literal_Constraint const &constraint () const;

private:
  bool compare (T expected) const;

  TAO_Literal_Constraint constraint_;
};

template<class T>
Literal_Interpreter<T>::Literal_Interpreter () = default;

template<class T>
Literal_Interpreter<T>::~Literal_Interpreter () = default;

template<class T> bool
Literal_Interpreter<T>::test (char const *str, T expected)
{
  this->build_tree (str);
  if (this->root_ == nullptr)
    {
      ACE_ERROR ((LM_ERROR, "ERROR: Invalid interpreter string.\n"));
      return false;
    }

  Literal_Visitor<T> visitor (this);
  this->root_->accept (std::addressof (visitor));

  return this->compare (expected);
}

template<> bool
Literal_Interpreter<char const *>::compare (char const *expected) const
{
  return (std::strcmp(static_cast<char const*> (this->constraint_), expected) == 0);
}

template<class T> bool
Literal_Interpreter<T>::compare (T expected) const
{
  return ACE::is_equal (static_cast<T> (this->constraint_), expected);
}

template<class T> void
Literal_Interpreter<T>::constraint (TAO_Literal_Constraint const &constraint)
{
  this->constraint_ = constraint;
}

template<class T> TAO_Literal_Constraint const &
Literal_Interpreter<T>::constraint () const
{
  return this->constraint_;
}

int
ACE_TMAIN (int, ACE_TCHAR **)
{
  int status {};
  {
    Literal_Interpreter<CORBA::ULongLong> u_interp;
    if (!u_interp.test ("993834343433882",
                        ACE_UINT64_LITERAL (993834343433882)))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: CORBA::ULongLong test failed.\n"));
      }

    Literal_Interpreter<CORBA::LongLong> interp;
    if (!interp.test ("-1879048193", -1879048193))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: CORBA::LongLong test failed.\n"));
      }

    // Since we're comparing signed and unsigned, the signed should get
    // promoted to unsigned.  However, it gets logically promoted, not
    // binarily.  So, a negative value is converted into zero as an
    // unsigned value.
    if (interp.constraint () > u_interp.constraint ())
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: Mixed greater than test 1 failed.\n"));
      }
  }
  {
    Literal_Interpreter<CORBA::Double> u_interp;
    if (!u_interp.test ("993834343433882.88837719", 993834343433882.88837719))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: CORBA::Double test 1 failed.\n"));
      }

    Literal_Interpreter<CORBA::Double> interp;
    if (!interp.test ("-993834343433882.88837719",
                       -993834343433882.88837719))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: CORBA::Double test 2 failed.\n"));
      }

    if (interp.constraint () > u_interp.constraint ())
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: Mixed greater than test 2 failed.\n"));
      }
  }
  {
    Literal_Interpreter<CORBA::Boolean> interp;
    if (!interp.test ("TRUE", true))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: CORBA::Boolean test 1 failed.\n"));
      }
  }
  {
    Literal_Interpreter<CORBA::Boolean> interp;
    if (!interp.test ("FALSE", false))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: CORBA::Boolean test 2 failed.\n"));
      }
  }
  {
    Literal_Interpreter<char const *> interp;
    if (!interp.test ("'This is a test'", "This is a test"))
      {
        ++status;
        ACE_ERROR ((LM_ERROR, "ERROR: const char* test failed.\n"));
      }
  }
  return status;
}
