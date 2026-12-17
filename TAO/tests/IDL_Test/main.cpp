/**
 *  @file main.cpp
 *
 *  @brief We test the pragma prefixes generated in pragma.idl, and
 *  the values of some generated constants in constants.idl.
 *
 *  @author Jeff Parsons <parsons@cs.wustl.edu>
 */

#include "pragmaS.h"
#include "unionC.h"
#include "repo_id_modC.h"
#include "constantsC.h"
#include "nested_scopeS.h"
#include "typedefC.h"
#include "expressionsC.h"
#include "structC.h"
#include "valuetypeC.h"
#include "valuetype_opt_accessorC.h"
#include "fixedA.h"
#include "keywordsS.h"
#include "array_anon_nestedC.h"

#include "ace/Log_Msg.h"
#include "tao/AnyTypeCode/Any.h"
#include "tao/BD_String_Argument_T.h"
#include "tao/Vector_CDR_T.h"
#include "tao/Environment.h"
#include "tao/Queued_Data.h"
#include "tao/Base_Transport_Property.h"
#include "tao/ETCL/TAO_ETCL_Constraint.h"
#include "tao/Policy_Set.h"

#include <cstring>
#include <memory>
#include <type_traits>
#include <utility>
#include <iterator>

static_assert (std::is_abstract_v<OBV_Supports_Inherited_Operation>,
               "A valuetype that supports an inherited operation is abstract");
static_assert (std::is_nothrow_move_constructible_v<CORBA::Any>
               && std::is_nothrow_move_assignable_v<CORBA::Any>
               && std::is_nothrow_move_constructible_v<CORBA::Any_var>
               && std::is_nothrow_move_assignable_v<CORBA::Any_var>
               && std::is_move_constructible_v<CORBA::Any_out>
               && std::is_move_assignable_v<CORBA::Any_out>,
               "Any and its wrappers accept rvalues");
static_assert (std::is_move_constructible_v<CORBA::Environment>
               && std::is_move_assignable_v<CORBA::Environment>
               && std::is_move_constructible_v<TAO_Base_Transport_Property>
               && std::is_move_constructible_v<TAO_ETCL_Literal_Constraint>
               && std::is_move_assignable_v<TAO_ETCL_Literal_Constraint>
               && std::is_move_constructible_v<ETCL_Literal_Constraint>
               && std::is_move_assignable_v<ETCL_Literal_Constraint>
               && std::is_move_constructible_v<TAO_Policy_Set>,
               "Copyable TAO classes accept rvalues through their copy operations");
static_assert (!std::is_move_constructible_v<TAO_Queued_Data>,
               "Queued nodes cannot be move constructed");
static_assert (std::is_constructible_v<TAO_ETCL_Literal_Constraint,
                                       CORBA::Any const *>,
               "ETCL literals accept a const Any");
static_assert (!std::is_abstract_v<OBV_Supports_Abstract_Operation>,
               "A directly supported abstract-interface operation uses its generated default");
static_assert (!std::is_abstract_v<OBV_Copy_Derived>,
               "A concrete derived valuetype gets its own copy implementation");
static_assert (std::is_abstract_v<OBV_Copy_Operation_Derived>,
               "A derived operation-bearing valuetype requires its own copy");
static_assert (std::is_abstract_v<OBV_Copy_Factory_Derived>,
               "A factory-bearing derived valuetype must provide its own copy");
static_assert (std::is_abstract_v<OBV_Copy_Factory_Operation_Derived>,
               "A derived valuetype must not inherit a sliced copy through a factory base");
static_assert (std::is_base_of_v<CORBA::ValueFactoryBase,
                                 Accessor_Optimized_Derived_init>,
               "An optimized derived valuetype retains its concrete factory");
static_assert (!std::is_abstract_v<Accessor_Optimized_Refcount_Derived>,
               "An optimized valuetype inherits supported-interface refcount overrides");
static_assert (!std::is_abstract_v<Accessor_Optimized_Refcount_Inherited>,
               "An optimized valuetype can add a supported interface with an inherited counter");
static_assert (std::is_abstract_v<Accessor_Optimized_Operation_Derived>,
               "An optimized derived valuetype must not inherit a sliced copy");

template <typename String_Var>
void
test_bounded_string_clone (
  typename String_Var::s_traits::char_type *source,
  typename String_Var::s_traits::char_type const *expected,
  int &error_count)
{
  using Argument = TAO::In_BD_String_Clonable_Argument_T<
    String_Var, 4, TAO::Any_Insert_Policy_Noop>;

  Argument original (source);
  std::unique_ptr<TAO::Argument> const copy (original.clone ());
  Argument const * const cloned = dynamic_cast<Argument const *> (copy.get ());
  if (source != nullptr && source[0] != 0)
    {
      source[0] = 0;
    }

  if (cloned == nullptr
      || (expected == nullptr && cloned->arg () != nullptr)
      || (expected != nullptr
          && (cloned->arg () == nullptr
              || ACE_OS::strcmp (cloned->arg (), expected) != 0)))
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Bounded string argument clone failed\n"));
    }
}

class hello_i : public virtual POA_hello
{
};

class con_i : public virtual POA_con
{
};

class goodbye_i : public virtual POA_goodbye
{
};

class sayonara_i : public virtual POA_salutation::sayonara
{
};

class ciao_i : public virtual POA_ciao
{
};

class aloha_i : public virtual POA_aloha
{
};

class schmooze_i : public virtual gleep::schmooze
{
};

class schmeer_i : public virtual gleep::schmeer
{
};

class Application_Factory_Value_impl :
  public virtual OBV_Application_Factory_Value,
  public CORBA::DefaultValueRefCountBase
{
public:
  explicit Application_Factory_Value_impl (CORBA::Long extra_state)
    : extra_state_ (extra_state)
  {
  }

  CORBA::ValueBase *_copy_value () override
  {
    Application_Factory_Value_impl *copy {};
    ACE_NEW_THROW_EX (copy,
                      Application_Factory_Value_impl (this->extra_state_),
                      CORBA::NO_MEMORY ());
    copy->value (this->value ());
    return copy;
  }

  CORBA::Long extra_state () const
  {
    return this->extra_state_;
  }

private:
  CORBA::Long extra_state_;
};

class schlemiel_i : public virtual gleep::schlemiel
{
};

class spilkis_i : public virtual gleep::spilkis
{
};

class schmuck_i : public virtual gleep::floop::schmuck
{
};

class schmendrick_i : public virtual gleep::floop::schmendrick
{
};

class schlemazel_i : public virtual gleep::floop::verklempt::schlemazel
{
};

class schmegegging_i : public virtual gleep::schmegegging
{
};

struct something_handler
  : public POA_bug_1985_c::d::AMI_somethingHandler
{
};

template <typename Type>
void
expect_equals (int &error_count, char const *name, Type actual, Type expected)
{
  if (actual != expected)
    {
      *ACE_DEFAULT_LOG_STREAM
        << "ERROR: For " << name << " expected: " << expected
        << ", but got " << actual << "\n";
      ++error_count;
    }
}

template <typename Callable>
void
expect_bad_param (int &error_count, char const *name, Callable callable)
{
  try
    {
      callable ();
      *ACE_DEFAULT_LOG_STREAM
        << "ERROR: " << name << " didn't throw CORBA::BAD_PARAM\n";
      ++error_count;
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
}

void
test_expressions (int &error_count)
{
  expect_equals<CORBA::Short> (error_count, "ShortValues::a", ShortValues::a, 6);
  expect_equals<CORBA::Short> (error_count, "ShortValues::b", ShortValues::b, 3);
  expect_equals<CORBA::Short> (error_count, "ShortValues::div", ShortValues::div, 2);
  expect_equals<CORBA::Short> (error_count, "ShortValues::mul", ShortValues::mul, 18);
  expect_equals<CORBA::Short> (error_count, "ShortValues::add", ShortValues::add, 9);
  expect_equals<CORBA::Short> (error_count, "ShortValues::sub", ShortValues::sub, 3);
  expect_equals<CORBA::Short> (error_count, "ShortValues::mod", ShortValues::mod, 0);

  expect_equals<CORBA::Long> (error_count, "LongValues::a", LongValues::a, 6);
  expect_equals<CORBA::Long> (error_count, "LongValues::b", LongValues::b, 3);
  expect_equals<CORBA::Long> (error_count, "LongValues::div", LongValues::div, 2);
  expect_equals<CORBA::Long> (error_count, "LongValues::mul", LongValues::mul, 18);
  expect_equals<CORBA::Long> (error_count, "LongValues::add", LongValues::add, 9);
  expect_equals<CORBA::Long> (error_count, "LongValues::sub", LongValues::sub, 3);
  expect_equals<CORBA::Long> (error_count, "LongValues::mod", LongValues::mod, 0);

  expect_equals<CORBA::Long> (error_count, "MixedIntValues::div", MixedIntValues::div, 2);
  expect_equals<CORBA::Long> (error_count, "MixedIntValues::mul", MixedIntValues::mul, 18);
  expect_equals<CORBA::Long> (error_count, "MixedIntValues::add", MixedIntValues::add, 9);
  expect_equals<CORBA::Long> (error_count, "MixedIntValues::sub", MixedIntValues::sub, 3);
  expect_equals<CORBA::Long> (error_count, "MixedIntValues::mod", MixedIntValues::mod, 0);

  expect_equals<CORBA::Float> (error_count, "FloatValues::a", FloatValues::a, 6.0f);
  expect_equals<CORBA::Float> (error_count, "FloatValues::b", FloatValues::b, 3.0f);
  expect_equals<CORBA::Float> (error_count, "FloatValues::div", FloatValues::div, 2.0f);
  expect_equals<CORBA::Float> (error_count, "FloatValues::mul", FloatValues::mul, 18.0f);
  expect_equals<CORBA::Float> (error_count, "FloatValues::add", FloatValues::add, 9.0f);
  expect_equals<CORBA::Float> (error_count, "FloatValues::sub", FloatValues::sub, 3.0f);

  expect_equals<CORBA::Double> (error_count, "DoubleValues::a", DoubleValues::a, 6.0);
  expect_equals<CORBA::Double> (error_count, "DoubleValues::b", DoubleValues::b, 3.0);
  expect_equals<CORBA::Double> (error_count, "DoubleValues::div", DoubleValues::div, 2.0);
  expect_equals<CORBA::Double> (error_count, "DoubleValues::mul", DoubleValues::mul, 18.0);
  expect_equals<CORBA::Double> (error_count, "DoubleValues::add", DoubleValues::add, 9.0);
  expect_equals<CORBA::Double> (error_count, "DoubleValues::sub", DoubleValues::sub, 3.0);

  expect_equals<CORBA::Double> (error_count, "MixedFloatValues::div", MixedFloatValues::div, 2.0);
  expect_equals<CORBA::Double> (error_count, "MixedFloatValues::mul", MixedFloatValues::mul, 18.0);
  expect_equals<CORBA::Double> (error_count, "MixedFloatValues::add", MixedFloatValues::add, 9.0);
  expect_equals<CORBA::Double> (error_count, "MixedFloatValues::sub", MixedFloatValues::sub, 3.0);
}

void
test_default_initialized_struct (int &error_count)
{
  Test::DefaultInitialized value;

  expect_equals<CORBA::Boolean> (
    error_count, "DefaultInitialized::boolean_value",
    value.boolean_value, false);
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitialized::long_value", value.long_value, 0);
  expect_equals<CORBA::Double> (
    error_count, "DefaultInitialized::double_value", value.double_value, 0.0);
  expect_equals<Test::S90> (
    error_count, "DefaultInitialized::enum_value",
    value.enum_value, Test::S90_1);
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitialized::array_value[0]",
    value.array_value[0], 0);
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitialized::array_value[1]",
    value.array_value[1], 0);
  expect_equals<CORBA::Boolean> (
    error_count, "DefaultInitialized::nested_value.a",
    value.nested_value.a, false);
}

void
test_default_initialized_exception (int &error_count)
{
  Test::DefaultInitializedException exception;

  expect_equals<CORBA::Boolean> (
    error_count, "DefaultInitializedException::boolean_value",
    exception.boolean_value, false);
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitializedException::long_value",
    exception.long_value, 0);
}

void
test_default_initialized_valuetype (int &error_count)
{
  OBV_DefaultInitializedValue value;

  expect_equals<CORBA::Boolean> (
    error_count, "DefaultInitializedValue::boolean_value",
    value.boolean_value (), false);
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitializedValue::long_value",
    value.long_value (), 0);
}

void
test_valuetype_copy (int &error_count)
{
  OBV_Copy_Base base_value;
  base_value.base_value (19);
  CORBA::ValueBase_var base_copy (base_value._copy_value ());
  Copy_Base * const base_downcast = Copy_Base::_downcast (base_copy.in ());
  if (base_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Copy_Base copy has wrong type\n"));
    }
  else
    {
      expect_equals<CORBA::Long> (
        error_count, "Copy_Base member", base_downcast->base_value (), 19);
    }

  OBV_DefaultInitializedValue generated_value;
  generated_value.boolean_value (true);
  generated_value.long_value (17);
  CORBA::ValueBase_var generated_copy (generated_value._copy_value ());
  DefaultInitializedValue * const generated_downcast =
    DefaultInitializedValue::_downcast (generated_copy.in ());
  if (generated_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Generated OBV copy has wrong type\n"));
    }
  else
    {
      expect_equals<CORBA::Boolean> (
        error_count, "Generated OBV copy boolean value",
        generated_downcast->boolean_value (), true);
      expect_equals<CORBA::Long> (
        error_count, "Generated OBV copy long value",
        generated_downcast->long_value (), 17);
    }

  Application_Factory_Value_impl application_value (73);
  application_value.value (29);
  CORBA::ValueBase_var application_copy (application_value._copy_value ());
  Application_Factory_Value_impl * const application_downcast =
    dynamic_cast<Application_Factory_Value_impl *> (application_copy.in ());
  if (application_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "Application_Factory_Value copy has wrong type\n"));
    }
  else
    {
      expect_equals<CORBA::Long> (
        error_count, "Application_Factory_Value copy value",
        application_downcast->value (), 29);
      expect_equals<CORBA::Long> (
        error_count, "Application_Factory_Value copy extra state",
        application_downcast->extra_state (), 73);
    }

  OBV_Supported_Interface_Value supported_value;
  supported_value.value (17);
  CORBA::ValueBase_var supported_copy (supported_value._copy_value ());
  Supported_Interface_Value * const supported_downcast =
    Supported_Interface_Value::_downcast (supported_copy.in ());
  if (supported_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Supported_Interface_Value copy has wrong type\n"));
    }
  else
    {
      expect_equals<CORBA::Long> (
        error_count, "Supported_Interface_Value copy",
        supported_downcast->value (), 17);
    }

  OBV_Copy_Derived derived_value;
  derived_value.base_value (23);
  derived_value.derived_value (42);
  CORBA::ValueBase_var derived_copy (derived_value._copy_value ());
  Copy_Derived * const derived_downcast =
    Copy_Derived::_downcast (derived_copy.in ());
  if (derived_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Copy_Derived copy has wrong type\n"));
    }
  else
    {
      expect_equals<CORBA::Long> (
        error_count, "Copy_Derived base member",
        derived_downcast->base_value (), 23);
      expect_equals<CORBA::Long> (
        error_count, "Copy_Derived member",
        derived_downcast->derived_value (), 42);
    }

  CORBA::ValueBase_var leaf_value (new OBV_Copy_Leaf);
  Copy_Leaf * const leaf = Copy_Leaf::_downcast (leaf_value.in ());
  leaf->leaf_value (51);

  OBV_Copy_Alias_Holder alias_holder;
  alias_holder.leaf (leaf);
  CORBA::ValueBase_var alias_copy (alias_holder._copy_value ());
  Copy_Alias_Holder * const alias_downcast =
    Copy_Alias_Holder::_downcast (alias_copy.in ());
  if (alias_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Copy_Alias_Holder copy has wrong type\n"));
    }
  else
    {
      Copy_Leaf * const copied_leaf = alias_downcast->leaf ();
      if (copied_leaf == leaf)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR, "Copy_Alias_Holder shares its aliased valuetype\n"));
        }
      else
        {
          expect_equals<CORBA::Long> (
            error_count, "Copy_Alias_Holder copied leaf",
            copied_leaf->leaf_value (), 51);
          copied_leaf->leaf_value (52);
          expect_equals<CORBA::Long> (
            error_count, "Copy_Alias_Holder original leaf unchanged",
            leaf->leaf_value (), 51);
        }
    }

  Copy_Leaf_var retained_copy;
  {
    CORBA::ValueBase_var holder_copy (alias_holder._copy_value ());
    Copy_Alias_Holder * const holder_downcast =
      Copy_Alias_Holder::_downcast (holder_copy.in ());
    if (holder_downcast == nullptr)
      {
        ++error_count;
        ACE_ERROR ((LM_ERROR, "Copy_Alias_Holder copy has wrong type\n"));
      }
    else
      {
        Copy_Leaf * const nested_copy = holder_downcast->leaf ();
        nested_copy->_add_ref ();
        retained_copy = nested_copy;
      }
  }
  if (retained_copy.in () != nullptr
      && retained_copy->_refcount_value () != 1)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Copy_Alias_Holder leaked its nested copy\n"));
    }

  Copy_Leaf_Sequence leaves;
  leaves.length (1);
  leaf->_add_ref ();
  Copy_Leaf_var leaf_ref (leaf);
  leaves[0] = leaf_ref;
  OBV_Copy_Sequence_Holder sequence_holder;
  sequence_holder.leaves (leaves);
  CORBA::ValueBase_var sequence_copy (sequence_holder._copy_value ());
  Copy_Sequence_Holder * const sequence_downcast =
    Copy_Sequence_Holder::_downcast (sequence_copy.in ());
  if (sequence_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Copy_Sequence_Holder copy has wrong type\n"));
    }
  else
    {
      Copy_Leaf * const copied_leaf = sequence_downcast->leaves ()[0];
      if (copied_leaf != leaf)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR, "Copy_Sequence_Holder does not share its valuetype\n"));
        }
      else
        {
          expect_equals<CORBA::Long> (
            error_count, "Copy_Sequence_Holder shared leaf",
            copied_leaf->leaf_value (), 51);
          copied_leaf->leaf_value (53);
          expect_equals<CORBA::Long> (
            error_count, "Copy_Sequence_Holder original leaf updated",
            leaf->leaf_value (), 53);
        }
    }

  Copy_Leaf_Struct leaf_struct;
  leaf->_add_ref ();
  leaf_struct.leaf = leaf;
  OBV_Copy_Struct_Holder struct_holder;
  struct_holder.value (leaf_struct);
  CORBA::ValueBase_var struct_copy (struct_holder._copy_value ());
  Copy_Struct_Holder * const struct_downcast =
    Copy_Struct_Holder::_downcast (struct_copy.in ());
  if (struct_downcast == nullptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Copy_Struct_Holder copy has wrong type\n"));
    }
  else
    {
      Copy_Leaf * const copied_leaf = struct_downcast->value ().leaf.in ();
      if (copied_leaf != leaf)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR, "Copy_Struct_Holder does not share its valuetype\n"));
        }
      else
        {
          expect_equals<CORBA::Long> (
            error_count, "Copy_Struct_Holder shared leaf",
            copied_leaf->leaf_value (), 53);
          copied_leaf->leaf_value (54);
          expect_equals<CORBA::Long> (
            error_count, "Copy_Struct_Holder original leaf updated",
            leaf->leaf_value (), 54);
        }
    }
}

void
test_default_initialized_union (int &error_count)
{
  U87 value;

  DefaultInitializedStructUnion struct_union;
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitializedStructUnion::value::foo",
    struct_union.value ().foo, 0);

  value.b_87_2 (7);

  UBar member;
  member.foo = 42;
  value.b_87_1 (member);
  expect_equals<CORBA::Long> (
    error_count, "U87 setter::b_87_1::foo", value.b_87_1 ().foo, 42);

  U87 copy (value);
  expect_equals<CORBA::Long> (
    error_count, "U87 copy::b_87_1::foo", copy.b_87_1 ().foo, 42);

  U87 assigned;
  assigned.b_87_2 (8);
  assigned = value;
  expect_equals<CORBA::Long> (
    error_count, "U87 assignment::b_87_1::foo",
    assigned.b_87_1 ().foo, 42);

  DefaultInitializedBooleanUnion boolean_union;
  expect_equals<CORBA::Boolean> (
    error_count, "DefaultInitializedBooleanUnion::value",
    boolean_union.value (), false);

  DefaultInitializedLongUnion long_union;
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitializedLongUnion::value",
    long_union.value (), 0);

  DefaultInitializedDoubleUnion double_union;
  expect_equals<CORBA::Double> (
    error_count, "DefaultInitializedDoubleUnion::value",
    double_union.value (), 0.0);

  DefaultInitializedEnumUnion enum_union;
  expect_equals<U90> (
    error_count, "DefaultInitializedEnumUnion::value",
    enum_union.value (), U90_1);

  DefaultInitializedArrayUnion array_union;
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitializedArrayUnion::value[0]",
    array_union.value ()[0], 0);
  expect_equals<CORBA::Long> (
    error_count, "DefaultInitializedArrayUnion::value[1]",
    array_union.value ()[1], 0);

  DefaultInitializedStringUnion string_union;
  expect_equals<char const *> (
    error_count, "DefaultInitializedStringUnion::value",
    string_union.value (), nullptr);

  ResetWithNoopBranches reset_union;
  expect_equals<CORBA::Long> (
    error_count, "ResetWithNoopBranches::struct_value::foo",
    reset_union.struct_value ().foo, 0);
  reset_union.string_value ("value");
  reset_union.long_value (42);
  expect_equals<CORBA::Long> (
    error_count, "ResetWithNoopBranches::long_value",
    reset_union.long_value (), 42);
}

void
test_fixed_typecodes (int &error_count)
{
  CORBA::TypeCode_var whole_number_type =
    FixedPoint::_tc_WholeNumber->content_type ();
  expect_equals<CORBA::UShort> (
    error_count, "FixedPoint::WholeNumber digits",
    whole_number_type->fixed_digits (), 3);
  expect_equals<CORBA::UShort> (
    error_count, "FixedPoint::WholeNumber scale",
    whole_number_type->fixed_scale (), 0);

  CORBA::TypeCode_var amount_type = FixedPoint::_tc_Amount->content_type ();
  expect_equals<CORBA::UShort> (
    error_count, "FixedPoint::Amount digits",
    amount_type->fixed_digits (), 10);
  expect_equals<CORBA::UShort> (
    error_count, "FixedPoint::Amount scale",
    amount_type->fixed_scale (), 3);
}

void
test_union_discriminators (int &error_count)
{
  foo shared_labels;
  shared_labels.foo_str_member ("value");
  shared_labels._d (4);
  expect_equals<CORBA::Short> (
    error_count, "foo::_d valid shared label", shared_labels._d (), 4);
  if (std::strcmp (shared_labels.foo_str_member (), "value") != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  "foo::_d changed the shared-label member value\n"));
      ++error_count;
    }

  expect_bad_param (
    error_count, "foo inactive getter",
    [&shared_labels] () { shared_labels.foo_iface_member2 (); });
  foo const &const_shared_labels = shared_labels;
  expect_bad_param (
    error_count, "foo inactive const getter",
    [&const_shared_labels] () { const_shared_labels.foo_iface_member2 (); });

  try
    {
      shared_labels._d (0);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "foo::_d accepted a discriminator for another member\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }

  expect_equals<CORBA::Short> (
    error_count, "foo::_d unchanged after BAD_PARAM", shared_labels._d (), 4);
  if (std::strcmp (shared_labels.foo_str_member (), "value") != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  "foo::_d changed the member value after BAD_PARAM\n"));
      ++error_count;
    }

  foo shared_labels_copy (shared_labels);
  expect_equals<CORBA::Short> (
    error_count, "foo shared-label copy discriminator",
    shared_labels_copy._d (), 4);
  if (std::strcmp (shared_labels_copy.foo_str_member (), "value") != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  "foo shared-label copy has the wrong member value\n"));
      ++error_count;
    }

  foo shared_labels_assigned;
  shared_labels_assigned.foo_iface_member2 (1);
  shared_labels_assigned = shared_labels;
  expect_equals<CORBA::Short> (
    error_count, "foo shared-label assignment discriminator",
    shared_labels_assigned._d (), 4);
  if (std::strcmp (shared_labels_assigned.foo_str_member (), "value") != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  "foo shared-label assignment has the wrong member value\n"));
      ++error_count;
    }

  shared_labels.foo_iface_member (10);
  shared_labels._d (10);
  expect_equals<CORBA::Short> (
    error_count, "foo::_d valid explicit default", shared_labels._d (), 10);
  expect_equals<CORBA::Long> (
    error_count, "foo explicit default member value",
    shared_labels.foo_iface_member (), 10);
  expect_bad_param (
    error_count, "foo inactive shared-label getter",
    [&shared_labels] () { shared_labels.foo_str_member (); });

  try
    {
      shared_labels._d (-1);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "foo::_d changed an explicit default member\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
  expect_equals<CORBA::Short> (
    error_count, "foo::_d explicit default unchanged after BAD_PARAM",
    shared_labels._d (), 10);
  expect_equals<CORBA::Long> (
    error_count, "foo explicit default value unchanged after BAD_PARAM",
    shared_labels.foo_iface_member (), 10);

  foo explicit_default_copy (shared_labels);
  expect_equals<CORBA::Short> (
    error_count, "foo explicit-default copy discriminator",
    explicit_default_copy._d (), 10);
  expect_equals<CORBA::Long> (
    error_count, "foo explicit-default copy value",
    explicit_default_copy.foo_iface_member (), 10);

  shared_labels_assigned = shared_labels;
  expect_equals<CORBA::Short> (
    error_count, "foo explicit-default assignment discriminator",
    shared_labels_assigned._d (), 10);
  expect_equals<CORBA::Long> (
    error_count, "foo explicit-default assignment value",
    shared_labels_assigned.foo_iface_member (), 10);

  Data implicit_default;
  implicit_default._d (static_cast<DataType> (42));
  DataType const implicit_default_disc = implicit_default._d ();

  try
    {
      implicit_default._d (dtLong);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "Data::_d selected a member from the implicit default\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
  expect_equals<DataType> (
    error_count, "Data implicit default unchanged after BAD_PARAM",
    implicit_default._d (), implicit_default_disc);
  expect_bad_param (
    error_count, "Data implicit default long getter",
    [&implicit_default] () { implicit_default.longData (); });
  Data const &const_implicit_default = implicit_default;
  expect_bad_param (
    error_count, "Data implicit default short getter",
    [&const_implicit_default] () { const_implicit_default.shortData (); });

  Data implicit_default_copy (implicit_default);
  expect_equals<DataType> (
    error_count, "Data implicit-default copy discriminator",
    implicit_default_copy._d (), implicit_default_disc);

  Data implicit_default_assigned;
  implicit_default_assigned.longData (1);
  implicit_default_assigned = implicit_default;
  expect_equals<DataType> (
    error_count, "Data implicit-default assignment discriminator",
    implicit_default_assigned._d (), implicit_default_disc);

  implicit_default.longData (11);
  implicit_default._d (dtLong);

  try
    {
      implicit_default._d (dtShort);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "Data::_d changed the active member\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
  expect_equals<DataType> (
    error_count, "Data active discriminator unchanged after BAD_PARAM",
    implicit_default._d (), dtLong);
  expect_equals<CORBA::Long> (
    error_count, "Data active value unchanged after BAD_PARAM",
    implicit_default.longData (), 11);
  expect_bad_param (
    error_count, "Data inactive getter",
    [&implicit_default] () { implicit_default.shortData (); });

  FieldValue enum_union;
  enum_union.strValue ("value");
  enum_union._d (FTYPE_VARCHAR);
  expect_equals<FieldType> (
    error_count, "FieldValue::_d valid shared label",
    enum_union._d (), FTYPE_VARCHAR);

  try
    {
      enum_union._d (FTYPE_DEFCHAR);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "FieldValue::_d changed the active member\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
  expect_equals<FieldType> (
    error_count, "FieldValue::_d unchanged after BAD_PARAM",
    enum_union._d (), FTYPE_VARCHAR);
  if (std::strcmp (enum_union.strValue (), "value") != 0)
    {
      ACE_ERROR ((LM_ERROR,
                  "FieldValue::_d changed the member value after BAD_PARAM\n"));
      ++error_count;
    }

  AllBoolUnions::OneBranchTF single_boolean_member;
  single_boolean_member.val (1);
  single_boolean_member._d (false);
  expect_equals<CORBA::Boolean> (
    error_count, "OneBranchTF::_d valid shared label",
    single_boolean_member._d (), false);
  expect_equals<CORBA::Octet> (
    error_count, "OneBranchTF value after valid discriminator",
    single_boolean_member.val (), 1);

  AllBoolUnions::OneBranchTD boolean_default_member;
  boolean_default_member.val (2);
  expect_equals<CORBA::Boolean> (
    error_count, "OneBranchTD initial discriminator",
    boolean_default_member._d (), true);
  boolean_default_member._d (false);
  expect_equals<CORBA::Boolean> (
    error_count, "OneBranchTD::_d valid explicit default",
    boolean_default_member._d (), false);
  expect_equals<CORBA::Octet> (
    error_count, "OneBranchTD value after valid discriminator",
    boolean_default_member.val (), 2);

  AllBoolUnions::OneBranchTD boolean_default_copy (boolean_default_member);
  expect_equals<CORBA::Boolean> (
    error_count, "OneBranchTD copy discriminator",
    boolean_default_copy._d (), false);
  expect_equals<CORBA::Octet> (
    error_count, "OneBranchTD copy value",
    boolean_default_copy.val (), 2);

  AllBoolUnions::OneBranchTD boolean_default_assigned;
  boolean_default_assigned = boolean_default_member;
  expect_equals<CORBA::Boolean> (
    error_count, "OneBranchTD assignment discriminator",
    boolean_default_assigned._d (), false);
  expect_equals<CORBA::Octet> (
    error_count, "OneBranchTD assignment value",
    boolean_default_assigned.val (), 2);

  AllBoolUnions::TwoBranchesTF boolean_union;
  boolean_union.val1 (1);

  try
    {
      boolean_union._d (false);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "TwoBranchesTF::_d changed the active member\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
  expect_equals<CORBA::Boolean> (
    error_count, "TwoBranchesTF::_d unchanged after BAD_PARAM",
    boolean_union._d (), true);
  expect_equals<CORBA::Octet> (
    error_count, "TwoBranchesTF value unchanged after BAD_PARAM",
    boolean_union.val1 (), 1);
  expect_bad_param (
    error_count, "TwoBranchesTF inactive getter",
    [&boolean_union] () { boolean_union.val2 (); });

  AllBoolUnions::TwoBranchesTD boolean_explicit_default;
  boolean_explicit_default.val2 ('v');

  try
    {
      boolean_explicit_default._d (true);
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  "TwoBranchesTD::_d changed the active default member\n"));
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }

  expect_equals<CORBA::Boolean> (
    error_count, "TwoBranchesTD::_d unchanged after BAD_PARAM",
    boolean_explicit_default._d (), false);
  expect_equals<CORBA::Char> (
    error_count, "TwoBranchesTD value unchanged after BAD_PARAM",
    boolean_explicit_default.val2 (), 'v');

  AllBoolUnions::TwoBranchesTD boolean_explicit_default_copy (
    boolean_explicit_default);
  expect_equals<CORBA::Boolean> (
    error_count, "TwoBranchesTD copy discriminator",
    boolean_explicit_default_copy._d (), false);
  expect_equals<CORBA::Char> (
    error_count, "TwoBranchesTD copy value",
    boolean_explicit_default_copy.val2 (), 'v');

  AllBoolUnions::TwoBranchesTD boolean_explicit_default_assigned;
  boolean_explicit_default_assigned.val1 (1);
  boolean_explicit_default_assigned = boolean_explicit_default;
  expect_equals<CORBA::Boolean> (
    error_count, "TwoBranchesTD assignment discriminator",
    boolean_explicit_default_assigned._d (), false);
  expect_equals<CORBA::Char> (
    error_count, "TwoBranchesTD assignment value",
    boolean_explicit_default_assigned.val2 (), 'v');
  U87 struct_union;
  struct_union.b_87_2 (1);
  expect_bad_param (
    error_count, "U87 inactive mutable structure getter",
    [&struct_union] () { struct_union.b_87_1 (); });
  U87 const &const_struct_union = struct_union;
  expect_bad_param (
    error_count, "U87 inactive const structure getter",
    [&const_struct_union] () { const_struct_union.b_87_1 (); });

  U85 array_union;
  U42 array_value {};
  array_union.b_85_2 (array_value);
  expect_bad_param (
    error_count, "U85 inactive array getter",
    [&array_union] () { array_union.b_85_1 (); });
}

void
test_floating_constants (int &error_count)
{
  expect_equals<CORBA::Float> (
    error_count, "root_beer", root_beer, 0.2F);
  expect_equals<CORBA::Double> (
    error_count, "bogey", bogey, 0.2);
  expect_equals<CORBA::Float> (
    error_count, "ClassConstants::Iface::iface_float",
    ClassConstants::Iface::iface_float, 0.2F);
  expect_equals<CORBA::Double> (
    error_count, "ClassConstants::Iface::iface_double",
    ClassConstants::Iface::iface_double, 66.66);
  expect_equals<CORBA::Float> (
    error_count, "ClassConstants::Vt::vt_float",
    ClassConstants::Vt::vt_float, 0.2F);
  expect_equals<CORBA::Double> (
    error_count, "ClassConstants::Vt::vt_long",
    ClassConstants::Vt::vt_long, 66.66);
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  int error_count = 0;

  CORBA::Any source_any;
  source_any <<= CORBA::Long (42);
  CORBA::Any moved_value (std::move (source_any));
  CORBA::Any assigned_value;
  assigned_value <<= CORBA::Long (12);
  assigned_value = std::move (moved_value);
  CORBA::Any * const self_value = std::addressof (assigned_value);
  assigned_value = std::move (*self_value);
  CORBA::Any shared_value (assigned_value);
  assigned_value = std::move (shared_value);
  CORBA::Long extracted_value {};
  if (source_any.impl () != nullptr || moved_value.impl () != nullptr ||
      shared_value.impl () != nullptr ||
      !(assigned_value >>= extracted_value) || extracted_value != 42)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Any move failed\n"));
    }

  CORBA::Any_var original_any (new CORBA::Any);
  CORBA::Any * const original_any_ptr = original_any.ptr ();
  CORBA::Any_var moved_any (std::move (original_any));
  CORBA::Any_var assigned_any (new CORBA::Any);
  assigned_any = std::move (moved_any);
  CORBA::Any_var * const self_any = std::addressof (assigned_any);
  assigned_any = std::move (*self_any);
  if (original_any.ptr () != nullptr || moved_any.ptr () != nullptr ||
      assigned_any.ptr () != original_any_ptr)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Any_var move failed\n"));
    }

  teststruct::_b array = {'a', 'b', 'c', 'd'};
  using array_vector = std::vector<teststruct::_b_slice *>;
  array_vector const source {array};
  TAO_OutputCDR output;
  if (!TAO::marshal_array_vector<teststruct::_b_forany> (output, source))
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Failed to marshal array vector\n"));
    }
  else
    {
      TAO_InputCDR input (output);
      array_vector target;
      bool const decoded =
        TAO::demarshal_array_vector<teststruct::_b_forany> (input, target);
      if (!decoded || target.size () != 1
          || std::memcmp (target[0], array, sizeof array) != 0)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR, "Array vector round trip failed\n"));
        }
      for (teststruct::_b_slice * const element : target)
        {
          teststruct::_b_free (element);
        }
    }

  TAO_OutputCDR truncated_output;
  truncated_output << CORBA::ULong (1);
  truncated_output << ACE_OutputCDR::from_char ('a');
  TAO_InputCDR truncated_input (truncated_output);
  array_vector unchanged {array};
  if (TAO::demarshal_array_vector<teststruct::_b_forany> (
        truncated_input, unchanged)
      || unchanged.size () != 1 || unchanged[0] != array)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Truncated array vector changed the target\n"));
    }

  using object_vector = std::vector<hello_ptr>;
  object_vector const objects {hello::_nil (), hello::_nil ()};
  TAO_OutputCDR objects_output;
  if (!TAO::marshal_objref_vector<hello> (objects_output, objects))
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Failed to marshal object vector\n"));
    }
  else
    {
      TAO_InputCDR objects_input (objects_output);
      object_vector decoded_objects;
      if (!TAO::demarshal_objref_vector<hello> (objects_input, decoded_objects)
          || decoded_objects.size () != objects.size ())
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR, "Object vector round trip failed\n"));
        }
      for (hello_ptr const object : decoded_objects)
        {
          CORBA::release (object);
        }
    }

  TAO_OutputCDR partial_objects_output;
  partial_objects_output << CORBA::ULong (2);
  partial_objects_output << hello::_nil ();
  TAO_InputCDR partial_objects_input (partial_objects_output);
  object_vector unchanged_objects {hello::_nil ()};
  if (TAO::demarshal_objref_vector<hello> (partial_objects_input,
                                            unchanged_objects)
      || unchanged_objects.size () != 1)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR, "Partial object vector changed the target\n"));
    }

  ACE_CDR::ULongLong const test_ull =
    ACE_UINT64_LITERAL (122192928000000000);

  if (test_ull != AAAX)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Generated value of unsigned")
                  ACE_TEXT (" long long AAAX in constants.idl")
                  ACE_TEXT (" is incorrect\n")));
    }

  CORBA::LongLong const test_nll = ACE_INT64_LITERAL (-122192928000000000);

  if (test_nll != NAAA)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Generated value of signed")
                  ACE_TEXT (" long long NAAA in constants.idl")
                  ACE_TEXT (" is incorrect\n")));
    }

  CORBA::LongLong const test_pll = ACE_INT64_LITERAL (122192928000000000);

  if (test_pll != PAAA)
    {
      ++error_count;
      ACE_ERROR ((LM_ERROR,
                  ACE_TEXT ("Generated value of signed")
                  ACE_TEXT (" long long PAAA in constants.idl")
                  ACE_TEXT (" is incorrect\n")));
    }

  try
    {
      CORBA::ORB_var orb = CORBA::ORB_init (argc,
                                            argv);

      CORBA::Object_var object =
        orb->string_to_object ("corbaloc:iiop:127.0.0.1:12345/vector-test");
      hello_var reference = hello::_unchecked_narrow (object.in ());
      TAO_OutputCDR partial_reference_output;
      partial_reference_output << CORBA::ULong (2);
      partial_reference_output << reference.in ();
      TAO_InputCDR partial_reference_input (partial_reference_output);
      object_vector reference_target {hello::_nil ()};
      if (CORBA::is_nil (reference.in ())
          || TAO::demarshal_objref_vector<hello> (partial_reference_input,
                                                  reference_target)
          || reference_target.size () != 1
          || !CORBA::is_nil (reference_target[0]))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR, "Partial object vector decoding failed\n"));
        }

      Accessor_Optimized_Value_init * const opt_accessor_factory =
        new Accessor_Optimized_Value_init;
      orb->register_value_factory (
        opt_accessor_factory->tao_repository_id (),
        opt_accessor_factory);

      CORBA::ValueBase_var opt_accessor_value (
        opt_accessor_factory->create_for_unmarshal ());
      opt_accessor_factory->_remove_ref ();
      if (Accessor_Optimized_Value::_downcast (opt_accessor_value.in ())
          == nullptr)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "Accessor_Optimized_Value factory returned wrong type\n"));
        }

      Accessor_Optimized_Leaf_init * const opt_leaf_factory =
        new Accessor_Optimized_Leaf_init;
      orb->register_value_factory (opt_leaf_factory->tao_repository_id (),
                                   opt_leaf_factory);
      CORBA::ValueBase_var opt_leaf_value (
        opt_leaf_factory->create_for_unmarshal ());
      opt_leaf_factory->_remove_ref ();
      Accessor_Optimized_Leaf * const opt_leaf =
        Accessor_Optimized_Leaf::_downcast (opt_leaf_value.in ());
      opt_leaf->leaf_value (53);

      Accessor_Optimized_Derived_init * const opt_derived_factory =
        new Accessor_Optimized_Derived_init;
      orb->register_value_factory (opt_derived_factory->tao_repository_id (),
                                  opt_derived_factory);
      CORBA::ValueBase_var opt_derived_value (
        opt_derived_factory->create_for_unmarshal ());
      opt_derived_factory->_remove_ref ();
      Accessor_Optimized_Derived * const opt_derived =
        Accessor_Optimized_Derived::_downcast (opt_derived_value.in ());
      opt_derived->value (31);
      opt_derived->derived_value (47);
      opt_derived->child (opt_leaf);
      CORBA::ValueBase_var opt_derived_copy (opt_derived->_copy_value ());
      Accessor_Optimized_Derived * const opt_derived_downcast =
        Accessor_Optimized_Derived::_downcast (opt_derived_copy.in ());
      if (opt_derived_downcast == nullptr
          || opt_derived_downcast->value () != 31
          || opt_derived_downcast->derived_value () != 47
          || opt_derived_downcast->child () == opt_leaf)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "Accessor_Optimized_Derived copy is incomplete\n"));
        }
      else if (opt_derived_downcast->child ()->leaf_value () != 53)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "Accessor_Optimized_Derived nested copy is incorrect\n"));
        }

      Accessor_Optimized_Refcount_Inherited_init * const inherited_factory =
        new Accessor_Optimized_Refcount_Inherited_init;
      CORBA::ValueBase_var inherited_value (
        inherited_factory->create_for_unmarshal ());
      inherited_factory->_remove_ref ();
      Accessor_Optimized_Refcount_Inherited * const inherited_downcast =
        Accessor_Optimized_Refcount_Inherited::_downcast (inherited_value.in ());
      if (inherited_downcast == nullptr)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "Inherited refcount factory returned wrong type\n"));
        }
      else
        {
          inherited_downcast->parent_value (19);
          inherited_downcast->inherited_value (23);
          CORBA::ValueBase_var inherited_copy (
            inherited_downcast->_copy_value ());
          Accessor_Optimized_Refcount_Inherited * const copied_inherited =
            Accessor_Optimized_Refcount_Inherited::_downcast (
              inherited_copy.in ());
          if (copied_inherited == nullptr
              || copied_inherited->parent_value () != 19
              || copied_inherited->inherited_value () != 23)
            {
              ++error_count;
              ACE_ERROR ((LM_ERROR,
                          "Inherited refcount valuetype copy is incorrect\n"));
            }
        }

      Accessor_Optimized_Refcount_Multi_Derived_init * const
        multi_inherited_factory =
          new Accessor_Optimized_Refcount_Multi_Derived_init;
      CORBA::ValueBase_var multi_inherited_value (
        multi_inherited_factory->create_for_unmarshal ());
      multi_inherited_factory->_remove_ref ();
      Accessor_Optimized_Refcount_Multi_Derived * const
        multi_inherited_downcast =
        Accessor_Optimized_Refcount_Multi_Derived::_downcast (
          multi_inherited_value.in ());
      if (multi_inherited_downcast == nullptr)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "Inherited supported-interface factory returned wrong type\n"));
        }
      else
        {
          multi_inherited_downcast->base_value (29);
          multi_inherited_downcast->multi_derived_value (31);
          CORBA::ValueBase_var multi_inherited_copy (
            multi_inherited_downcast->_copy_value ());
          Accessor_Optimized_Refcount_Multi_Derived * const
            copied_multi_inherited =
            Accessor_Optimized_Refcount_Multi_Derived::_downcast (
              multi_inherited_copy.in ());
          if (copied_multi_inherited == nullptr
              || copied_multi_inherited->base_value () != 29
              || copied_multi_inherited->multi_derived_value () != 31)
            {
              ++error_count;
              ACE_ERROR ((LM_ERROR,
                          "Inherited supported-interface valuetype copy is incorrect\n"));
            }
        }

      CORBA::Object_var poa_object =
        orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var root_poa =
        PortableServer::POA::_narrow (poa_object.in ());

      // Test of #pragma prefix behavior.

      CORBA::Object_var obj;

      hello_i h;
      PortableServer::ObjectId_var id = root_poa->activate_object (&h);
      obj = root_poa->id_to_reference (id.in ());
      obj = hello::_narrow (obj.in ());

      if (std::strcmp (obj->_interface_repository_id (),
                          "IDL:anvil.com/hello:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'hello'\n"));
        }

      goodbye_i g;
      id = root_poa->activate_object (&g);
      obj = root_poa->id_to_reference (id.in ());
      obj = goodbye::_narrow (obj.in ());

      if (std::strcmp (obj->_interface_repository_id (),
                          "IDL:anvil.com/goodbye:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'goodbye'\n"));
        }

      sayonara_i s;
      id = root_poa->activate_object (&s);
      obj = root_poa->id_to_reference (id.in ());
      obj = salutation::sayonara::_narrow (obj.in ());

      if (std::strcmp (obj->_interface_repository_id (),
                          "IDL:hammer.com/salutation/sayonara:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'sayonara'\n"));
        }

      // Check whether the implementation of Dubble and Toil are generated
      CommaList::Dubble dub;
      CommaList::Toil toi;
      dub.length (4);
      toi.length (4);

      ciao_i c;
      id = root_poa->activate_object (&c);
      obj = root_poa->id_to_reference (id.in ());
      obj = ciao::_narrow (obj.in ());

      if (std::strcmp (obj->_interface_repository_id (),
                          "IDL:anvil.com/ciao:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'ciao'\n"));
        }

      aloha_i a;
      id = root_poa->activate_object (&a);
      obj = root_poa->id_to_reference (id.in ());
      obj = aloha::_narrow (obj.in ());

      if (std::strcmp (obj->_interface_repository_id (),
                          "IDL:anvil.com/aloha:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'aloha'\n"));
        }

      // Test of typeprefix, typeid, and #pragma version behavior.

      schmooze_i s_schmooze;

      if (std::strcmp (s_schmooze._interface_repository_id (),
                          "IDL:gleep_prefix/gleep/schmooze:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schmooze'\n"));
        }

      schmeer_i s_schmeer;

      if (std::strcmp (s_schmeer._interface_repository_id (),
                          "IDL:gleep_prefix/gleep/schmeer:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schmeer'\n"));
        }

      schlemiel_i s_schlemiel;

      if (std::strcmp (s_schlemiel._interface_repository_id (),
                          "IDL:gleep_prefix/gleep/schlemiel:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schlemiel'\n"));
        }

      spilkis_i s_spilkis;

      if (std::strcmp (s_spilkis._interface_repository_id (),
                          "IDL:gleep_prefix/gleep/spilkis:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'spilkis'\n"));
        }

      schmuck_i s_schmuck;

      if (std::strcmp (s_schmuck._interface_repository_id (),
                          "ABRA:cadabra/hocus/pocus:1.23"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schmuck'\n"));
        }

      schmendrick_i s_schmendrick;

      if (std::strcmp (s_schmendrick._interface_repository_id (),
                          "IDL:floop_prefix/gleep/floop/schmendrick:524.23"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schmendrick'\n"));
        }
      if (std::strcmp (gleep::floop::schmendrick::_desc_repository_id (),
                          "IDL:floop_prefix/gleep/floop/schmendrick:524.23"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error in _desc_repository_id 'schmendrick'\n"));
        }
      if (std::strcmp (gleep::floop::schmendrick::_desc_interface_name (),
                          "schmendrick"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error in _desc_interface_name 'schmendrick'\n"));
        }

      schlemazel_i s_schlemazel;

      if (std::strcmp (
              s_schlemazel._interface_repository_id (),
              "IDL:verklempt_prefix/gleep/floop/verklempt/schlemazel:1.0"
            ))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schlemazel'\n"));
        }

      schmegegging_i s_schmegegging;

      if (std::strcmp (s_schmegegging._interface_repository_id (),
                          "IDL:gleep_prefix/gleep/schmegegging:1.0"))
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "pragma prefix error in object 'schmegegging'\n"));
        }

      {
        something_handler x;
        PortableServer::ServantBase * const servant = &x;
        char const * base[] =
        {
          "IDL:bug_1985_c/d/AMI_somethingHandler:1.0",
          "IDL:bug_1985_a/b/AMI_somethingHandler:1.0",
          "IDL:omg.org/Messaging/ReplyHandler:1.0",
          "IDL:omg.org/CORBA/Object:1.0"
        };

        for (size_t i = 0; i != std::size (base); ++i)
          {
            if (!x._is_a (base[i]))
              {
                ++error_count;
                ACE_ERROR ((LM_ERROR,
                           "something_handler::_is_a should return true for %C\n",
                           base[i]));
              }
          }

        if (!dynamic_cast<POA_bug_1985_c::d::AMI_somethingHandler*> (servant))
          {
            ++error_count;
            ACE_ERROR ((LM_ERROR,
                       "mismatch in downcast for %C\n",
                        base[0]));
          }

        if (!dynamic_cast<POA_bug_1985_a::b::AMI_somethingHandler*> (servant))
          {
            ++error_count;
            ACE_ERROR ((LM_ERROR,
                       "mismatch in downcast for %C\n",
                       base[1]));
          }

        if (!dynamic_cast<POA_Messaging::ReplyHandler*> (servant))
          {
            ++error_count;
            ACE_ERROR ((LM_ERROR,
                       "mismatch in downcast for %C\n",
                       base[2]));
          }
      }

      // Testing (de)marshaling of IDL union values
      // under duplicate and default case labels.

      Field field;
      field.value.strValue (
          CORBA::string_dup ("duplicate case label test string"));
      field.value._d (FTYPE_VARCHAR);
      CORBA::Any any1;
      any1 <<= field;
      Field const *outfield {};

      if ((any1 >>= outfield) == 0)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error in extraction of "
                      "duplicate case label value\n"));
        }

      char const *str = outfield->value.strValue ();

      if (std::strcmp (str, "duplicate case label test string") != 0)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error - corruption of "
                      "duplicate case label value\n"));
        }

      field.value.defstr (CORBA::string_dup ("default case test string"));
      any1 <<= field;

      if ((any1 >>= outfield) == 0)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error in extraction of "
                      "default case label value\n"));
        }

      str = outfield->value.defstr ();

      if (std::strcmp (str, "default case test string") != 0)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error - corruption of "
                      "default case label value\n"));
        }

      if (SignedGen::val !=  -3)
        {
          ++error_count;
          ACE_ERROR ((LM_ERROR,
                      "error - signed integer literal "
                      "generated as unsigned\n"));
        }

      root_poa->destroy (true, true);
    }
  catch (CORBA::Exception const & ex)
    {
      ex._tao_print_exception ("Unexpected exception in main");
      return 1;
    }

  test_expressions (error_count);
  test_floating_constants (error_count);
  test_default_initialized_struct (error_count);
  test_default_initialized_exception (error_count);
  test_default_initialized_valuetype (error_count);
  test_valuetype_copy (error_count);
  test_default_initialized_union (error_count);
  test_fixed_typecodes (error_count);
  test_union_discriminators (error_count);

  char empty[] = "";
  char bounded[] = "abcd";
  char over_bound[] = "abcdef";
  test_bounded_string_clone<CORBA::String_var> (nullptr, nullptr, error_count);
  test_bounded_string_clone<CORBA::String_var> (empty, "", error_count);
  test_bounded_string_clone<CORBA::String_var> (bounded, "abcd", error_count);
  test_bounded_string_clone<CORBA::String_var> (over_bound, "abcdef", error_count);

  CORBA::WChar wide_empty[] = {0};
  CORBA::WChar wide_bounded[] = {'a', 'b', 'c', 'd', 0};
  CORBA::WChar wide_over_bound[] = {'a', 'b', 'c', 'd', 'e', 'f', 0};
  CORBA::WChar const wide_expected[] = {'a', 'b', 'c', 'd', 0};
  CORBA::WChar const wide_over_expected[] = {'a', 'b', 'c', 'd', 'e', 'f', 0};
  test_bounded_string_clone<CORBA::WString_var> (nullptr, nullptr, error_count);
  test_bounded_string_clone<CORBA::WString_var> (wide_empty, wide_empty, error_count);
  test_bounded_string_clone<CORBA::WString_var> (wide_bounded, wide_expected, error_count);
  test_bounded_string_clone<CORBA::WString_var> (wide_over_bound, wide_over_expected, error_count);

  return error_count ? 1 : 0;
}
