#include "tao/Policy_Set.h"
#include "tao/SystemException.h"
#include "tao/debug.h"
#include "ace/CORBA_macros.h"

#if !defined (__ACE_INLINE__)
# include "tao/Policy_Set.inl"
#endif /* ! __ACE_INLINE__ */

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace
{
  constexpr bool is_cacheable (TAO_Cached_Policy_Type type)
  {
    return type >= 0 && type < TAO_CACHED_POLICY_MAX_CACHED;
  }
}

TAO_Policy_Set::TAO_Policy_Set (TAO_Policy_Scope scope)
  : scope_ (scope)
{
}

TAO_Policy_Set::~TAO_Policy_Set ()
{
  try
    {
      this->cleanup_i ();
    }
  catch (::CORBA::Exception const &)
    {
      // Ignore exceptions...
    }
}

TAO_Policy_Set::TAO_Policy_Set (TAO_Policy_Set const &rhs)
  : scope_ (rhs.scope_)
{
  // Copy over the policy list.
  this->policy_list_.length (rhs.policy_list_.length ());

  try
    {
      for (CORBA::ULong i {}; i < rhs.policy_list_.length (); ++i)
        {
          CORBA::Policy_ptr policy = rhs.policy_list_[i];

          if (CORBA::is_nil (policy))
            {
              continue;
            }

          CORBA::Policy_var copy = policy->copy ();

          TAO_Cached_Policy_Type const cached_type = copy->_tao_cached_type ();

          // Add the "cacheable" policies into the cache.
          if (is_cacheable (cached_type))
            {
              this->cached_policies_[cached_type] = copy.ptr ();
            }

          this->policy_list_[i] = copy._retn ();
        }
    }
  catch (::CORBA::Exception const &ex)
    {
      if (TAO_debug_level > 4)
      {
        ex._tao_print_exception ("TAO_Policy_Set::TAO_Policy_Set");
      }

      // Recover with an empty set, including the borrowed references in the cache.
      this->cached_policies_.fill (nullptr);
      this->policy_list_.length (0);
    }
}

void
TAO_Policy_Set::copy_from (TAO_Policy_Set const *source)
{
  if (source == nullptr || source == this)
    {
      return;
    }

  TAO_Policy_Set replacement (this->scope_);

  for (CORBA::ULong i {}; i < source->policy_list_.length (); ++i)
    {
      CORBA::Policy_ptr policy = source->policy_list_[i];

      if (CORBA::is_nil (policy))
        {
          continue;
        }

      if (! this->compatible_scope (policy->_tao_scope()))
        {
          throw ::CORBA::NO_PERMISSION ();
        }

      CORBA::Policy_var copy = policy->copy ();

      TAO_Cached_Policy_Type const cached_type =
        copy->_tao_cached_type ();

      CORBA::ULong const length = replacement.policy_list_.length ();
      replacement.policy_list_.length (length + 1);

      // Add the "cacheable" policies into the cache.
      if (is_cacheable (cached_type))
        {
          replacement.cached_policies_[cached_type] = copy.ptr ();
        }

      replacement.policy_list_[length] = copy._retn ();
    }
  this->cleanup_i ();
  this->policy_list_.swap (replacement.policy_list_);
  this->cached_policies_.swap (replacement.cached_policies_);
}

void
TAO_Policy_Set::cleanup_i ()
{
  CORBA::ULong const len = this->policy_list_.length ();
  // Cleanup the policy list.
  for (CORBA::ULong i {}; i < len; ++i)
    {
      this->policy_list_[i]->destroy ();
      this->policy_list_[i] = CORBA::Policy::_nil ();
    }

  this->policy_list_.length (0);

  // Cleanup the cache.
  this->cached_policies_.fill (nullptr);
}

  // @@ !!! Add comments regarding Policy lifetimes, etc.
void
TAO_Policy_Set::set_policy_overrides (CORBA::PolicyList const &policies,
                                      CORBA::SetOverrideType set_add)
{
  // @@ The spec does not say what to do on this case.
  if (set_add != CORBA::SET_OVERRIDE && set_add != CORBA::ADD_OVERRIDE)
    {
      throw ::CORBA::BAD_PARAM ();
    }

  if (set_add == CORBA::SET_OVERRIDE)
    {
      this->cleanup_i ();
    }

  // Flag, indicating whether we have already overridden
  // RTCORBA::ServerProtocolPolicy during this call.
  bool server_protocol_set {};

  CORBA::ULong const plen = policies.length ();

  for (CORBA::ULong i {}; i < plen; ++i)
    {
      CORBA::Policy_ptr policy = policies[i];

      if (CORBA::is_nil (policy))
        {
          continue;
        }

      CORBA::PolicyType const policy_type = policy->policy_type ();

      if (policy_type == TAO_RT_SERVER_PROTOCOL_POLICY_TYPE)
        {
          // Only one ServerProtocolPolicy should be included in a
          // given PolicyList (section 4.15.2 of RTCORBA 1.0, i.e.,
          // ptc/99-05-03).
          // User-caused exceptional conditions can leave the Policy
          // Manager in an inconsistent state.  It is the
          // responsibility of the user to return it to consistent state.
          if (server_protocol_set)
            {
              throw ::CORBA::INV_POLICY ();
            }

          server_protocol_set = true;
        }

      this->set_policy (policy);
    }
}

void
TAO_Policy_Set::set_policy (CORBA::Policy_ptr const policy)
{
  if (! this->compatible_scope (policy->_tao_scope()))
    {
      throw ::CORBA::NO_PERMISSION ();
    }

  CORBA::PolicyType const policy_type = policy->policy_type ();

  CORBA::Policy_var copy = policy->copy ();

  TAO_Cached_Policy_Type const cached_type = copy->_tao_cached_type ();
  CORBA::ULong const length = this->policy_list_.length ();
  CORBA::ULong index {};
  for (; index < length; ++index)
    {
      CORBA::Policy_ptr const previous = this->policy_list_[index];
      if (previous->policy_type () == policy_type)
        {
          TAO_Cached_Policy_Type const previous_type = previous->_tao_cached_type ();
          previous->destroy ();
          if (is_cacheable (previous_type) && this->cached_policies_[previous_type] == previous)
            {
              this->cached_policies_[previous_type] = nullptr;
            }
          break;
        }
    }

  if (index == length)
    {
      this->policy_list_.length (length + 1);
    }
  if (is_cacheable (cached_type))
    {
      this->cached_policies_[cached_type] = copy.in ();
    }
  this->policy_list_[index] = copy._retn ();
}

CORBA::PolicyList *
TAO_Policy_Set::get_policy_overrides (CORBA::PolicyTypeSeq const &types)
{
  CORBA::ULong const slots = types.length ();
  CORBA::PolicyList *raw_policy_list {};

  if (slots == 0)
    {
      // Copy our own policy list.
      ACE_NEW_THROW_EX (raw_policy_list,
                        CORBA::PolicyList (this->policy_list_),
                        CORBA::NO_MEMORY ());

      return raw_policy_list;
    }

  ACE_NEW_THROW_EX (raw_policy_list,
                    CORBA::PolicyList (slots),
                    CORBA::NO_MEMORY ());
  CORBA::PolicyList_var policy_list (raw_policy_list);

  policy_list->length (slots);
  CORBA::ULong n {};

  for (CORBA::ULong j {}; j < slots; ++j)
    {
      CORBA::ULong const slot = types[j];
      CORBA::ULong const length = this->policy_list_.length ();

      for (CORBA::ULong i {}; i < length; ++i)
        {
          CORBA::ULong const current =
            this->policy_list_[i]->policy_type ();

          if (current != slot)
            {
              continue;
            }

          policy_list[n++] =
            CORBA::Policy::_duplicate (this->policy_list_[i]);
          break;
        }
    }

  policy_list->length (n);  // Truncate buffer if necessary.

  return policy_list._retn ();
}

CORBA::Policy_ptr
TAO_Policy_Set::get_policy (CORBA::PolicyType type)
{
  CORBA::ULong const length = this->policy_list_.length ();

  for (CORBA::ULong i {}; i < length; ++i)
    {
      CORBA::PolicyType const current = this->policy_list_[i]->policy_type ();

      if (current == type)
        {
          return CORBA::Policy::_duplicate (this->policy_list_[i]);
        }
    }

  return CORBA::Policy::_nil ();
}

CORBA::Policy_ptr
TAO_Policy_Set::get_cached_const_policy (TAO_Cached_Policy_Type type) const
{
  if (is_cacheable (type))
    {
      return this->cached_policies_[type];
    }

  return CORBA::Policy::_nil ();
}

CORBA::Policy_ptr
TAO_Policy_Set::get_cached_policy (TAO_Cached_Policy_Type type)
{
  return CORBA::Policy::_duplicate (this->get_cached_const_policy (type));
}

TAO_END_VERSIONED_NAMESPACE_DECL
