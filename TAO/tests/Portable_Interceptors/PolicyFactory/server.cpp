#include "Server_ORBInitializer.h"
#include "Policy.h"
#include "tao/Policy_Set.h"
#include "tao/ORBInitializer_Registry.h"
#include "testC.h"
#include "tao/PortableServer/PortableServer.h"
#include "ace/Log_Msg.h"

namespace
{
  class Copy_Once_Policy : public Policy
  {
  public:
    explicit Copy_Once_Policy (bool can_copy) : Policy (0), can_copy_ (can_copy) {}

    CORBA::Policy_ptr copy () override
    {
      if (!this->can_copy_)
        {
          throw CORBA::NO_MEMORY ();
        }
      return new Copy_Once_Policy (false);
    }

  private:
    bool const can_copy_;
  };

  class Cache_Slot_Policy : public Policy
  {
  public:
    explicit Cache_Slot_Policy (TAO_Cached_Policy_Type slot) : Policy (0), slot_ (slot) {}

    TAO_Cached_Policy_Type _tao_cached_type () const override
    {
      return this->slot_;
    }

    CORBA::Policy_ptr copy () override
    {
      return new Cache_Slot_Policy (this->slot_);
    }

  private:
    TAO_Cached_Policy_Type const slot_;
  };

  class Destroy_Counting_Policy : public Cache_Slot_Policy
  {
  public:
    Destroy_Counting_Policy (CORBA::PolicyType type, unsigned &calls)
      : Cache_Slot_Policy (TAO_CACHED_POLICY_LIFESPAN), type_ (type), calls_ (calls) {}

    CORBA::PolicyType policy_type () override
    {
      return this->type_;
    }

    CORBA::Policy_ptr copy () override
    {
      return new Destroy_Counting_Policy (this->type_, this->calls_);
    }

    void destroy () override
    {
      ++this->calls_;
      if (this->type_ != Test::POLICY_TYPE)
        {
          throw CORBA::INTERNAL (this->type_, CORBA::COMPLETED_NO);
        }
    }

  private:
    CORBA::PolicyType const type_;
    unsigned &calls_;
  };

  void check_failed_policy_cleanup ()
  {
    unsigned calls[3] {};
    TAO_Policy_Set policies (TAO_POLICY_POA_SCOPE);
    for (CORBA::ULong i {}; i < 3; ++i)
      {
        CORBA::Policy_var entry = new Destroy_Counting_Policy (Test::POLICY_TYPE + i, calls[i]);
        policies.set_policy (entry.in ());
      }

    CORBA::PolicyList empty;
    try
      {
        policies.set_policy_overrides (empty, CORBA::SET_OVERRIDE);
        ACE_TEST_ASSERT (false);
      }
    catch (CORBA::INTERNAL const &ex)
      {
        ACE_TEST_ASSERT (ex.minor () == Test::POLICY_TYPE + 1);
      }

    ACE_TEST_ASSERT (policies.num_policies () == 0);
    ACE_TEST_ASSERT (policies.get_cached_const_policy (TAO_CACHED_POLICY_LIFESPAN) == nullptr);
    for (unsigned count : calls)
      {
        ACE_TEST_ASSERT (count == 1);
      }
    CORBA::Policy_var entry = new Destroy_Counting_Policy (Test::POLICY_TYPE, calls[0]);
    policies.set_policy (entry.in ());
    policies.set_policy_overrides (empty, CORBA::SET_OVERRIDE);
    ACE_TEST_ASSERT (calls[0] == 2);
  }

  void check_partial_copy_cleanup ()
  {
    unsigned calls {};
    {
      TAO_Policy_Set source (TAO_POLICY_POA_SCOPE);
      CORBA::Policy_var first = new Destroy_Counting_Policy (Test::POLICY_TYPE + 1, calls);
      CORBA::Policy_var second = new Copy_Once_Policy (true);
      source.set_policy (first.in ());
      source.set_policy (second.in ());

      TAO_Policy_Set copy (source);
      ACE_TEST_ASSERT (calls == 1);
      ACE_TEST_ASSERT (copy.num_policies () == 0);
      ACE_TEST_ASSERT (copy.get_cached_const_policy (TAO_CACHED_POLICY_LIFESPAN) == nullptr);
      ACE_TEST_ASSERT (source.num_policies () == 2);
    }
    ACE_TEST_ASSERT (calls == 2);
  }

  void check_policy_cache_range ()
  {
    TAO_Policy_Set policies (TAO_POLICY_POA_SCOPE);
    CORBA::Policy_var first = new Cache_Slot_Policy (TAO_CACHED_POLICY_LIFESPAN);
    policies.set_policy (first.in ());
    CORBA::Policy_var const previous = policies.get_cached_policy (TAO_CACHED_POLICY_LIFESPAN);
    ACE_TEST_ASSERT (!CORBA::is_nil (previous.in ()));

    CORBA::Policy_var policy = new Cache_Slot_Policy (TAO_CACHED_POLICY_MAX_CACHED);
    policies.set_policy (policy.in ());
    ACE_TEST_ASSERT (policies.num_policies () == 1);
    ACE_TEST_ASSERT (policies.get_cached_const_policy (TAO_CACHED_POLICY_LIFESPAN) == nullptr);
    TAO_Policy_Set copy (policies);
    TAO_Policy_Set replacement (TAO_POLICY_POA_SCOPE);
    replacement.copy_from (&copy);
    CORBA::Policy_var found = replacement.get_policy (policy->policy_type ());
    ACE_TEST_ASSERT (!CORBA::is_nil (found.in ()));

    for (TAO_Cached_Policy_Type type : {TAO_CACHED_POLICY_UNCACHED, TAO_CACHED_POLICY_MAX_CACHED,
                                        static_cast<TAO_Cached_Policy_Type> (-2)})
      {
        ACE_TEST_ASSERT (policies.get_cached_const_policy (type) == nullptr);
        CORBA::Policy_var const cached = policies.get_cached_policy (type);
        ACE_TEST_ASSERT (CORBA::is_nil (cached.in ()));
      }
  }

  void check_policy_index (CORBA::Policy_ptr policy)
  {
    TAO_Policy_Set policies (TAO_POLICY_POA_SCOPE);
    CORBA::Policy_var entry = policies.get_policy_by_index (0);
    ACE_TEST_ASSERT (CORBA::is_nil (entry.in ()));

    policies.set_policy (policy);
    entry = policies.get_policy_by_index (0);
    ACE_TEST_ASSERT (!CORBA::is_nil (entry.in ()));
    ACE_TEST_ASSERT (entry->policy_type () == policy->policy_type ());

    entry = policies.get_policy_by_index (policies.num_policies ());
    ACE_TEST_ASSERT (CORBA::is_nil (entry.in ()));
  }

  void check_failed_policy_set_copy (PortableServer::POA_ptr poa)
  {
    TAO_Policy_Set source (TAO_POLICY_POA_SCOPE);
    CORBA::Policy_var first = poa->create_id_assignment_policy (PortableServer::SYSTEM_ID);
    CORBA::Policy_var second = new Copy_Once_Policy (true);
    source.set_policy (first.in ());
    TAO_Policy_Set destination (TAO_POLICY_POA_SCOPE);
    destination.copy_from (&source);
    CORBA::Policy_var const original = destination.get_cached_policy (TAO_CACHED_POLICY_ID_ASSIGNMENT);
    ACE_TEST_ASSERT (original.in () != nullptr
                     && original.in () != source.get_cached_const_policy (TAO_CACHED_POLICY_ID_ASSIGNMENT));
    destination.copy_from (&destination);
    ACE_TEST_ASSERT (destination.num_policies () == 1);
    ACE_TEST_ASSERT (destination.get_cached_const_policy (TAO_CACHED_POLICY_ID_ASSIGNMENT) == original.in ());

    source.set_policy (second.in ());
    try
      {
        destination.copy_from (&source);
        ACE_TEST_ASSERT (false);
      }
    catch (CORBA::NO_MEMORY const &)
      {
        ACE_TEST_ASSERT (destination.num_policies () == 1);
        ACE_TEST_ASSERT (destination.get_cached_const_policy (TAO_CACHED_POLICY_ID_ASSIGNMENT) == original.in ());
      }

    TAO_Policy_Set copy (source);
    ACE_TEST_ASSERT (source.num_policies () == 2);
    ACE_TEST_ASSERT (copy.num_policies () == 0);
    ACE_TEST_ASSERT (copy.get_cached_const_policy (TAO_CACHED_POLICY_ID_ASSIGNMENT) == nullptr);
  }
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      PortableInterceptor::ORBInitializer_ptr temp_initializer {};

      ACE_NEW_RETURN (temp_initializer,
                      Server_ORBInitializer,
                      -1);  // No CORBA exceptions yet!
      PortableInterceptor::ORBInitializer_var const orb_initializer =
        temp_initializer;

      PortableInterceptor::register_orb_initializer (orb_initializer.in ());

      CORBA::ORB_var const orb = CORBA::ORB_init (argc,
                                                  argv,
                                                  "test_orb");

      // Create the test policy.

      CORBA::ULong const val (40442);
      CORBA::Any any {};
      any <<= val;

      CORBA::Policy_var const p (orb->create_policy (Test::POLICY_TYPE,
                                                     any));

      CORBA::PolicyType const ptype (p->policy_type ());

      // Sanity check.
      if (ptype != Test::POLICY_TYPE)
      {
        throw CORBA::INTERNAL ();
      }

      Test::Policy_var const policy (Test::Policy::_narrow (p.in ()));

      CORBA::ULong const pval (policy->value ());

      // Sanity check.
      if (val != pval)
      {
        throw CORBA::INTERNAL ();
      }

      CORBA::Object_var const obj =
        orb->resolve_initial_references ("RootPOA");

      PortableServer::POA_var const root_poa =
        PortableServer::POA::_narrow (obj.in ());

      if (CORBA::is_nil (root_poa.in ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "Unable to obtain RootPOA reference.\n"),
                            -1);
        }

      check_failed_policy_cleanup ();
      check_partial_copy_cleanup ();
      check_policy_cache_range ();
      check_policy_index (policy.in ());
      check_failed_policy_set_copy (root_poa.in ());

      PortableServer::POAManager_var const poa_manager =
        root_poa->the_POAManager ();

      CORBA::PolicyList policies (1);
      policies.length (1);

      policies[0] = policy->copy ();

      PortableServer::POA_var const poa =
        root_poa->create_POA ("Test POA",
                              poa_manager.in (),
                              policies);

      policy->destroy ();

      poa_manager->activate ();

      root_poa->destroy (true, true);

      orb->destroy ();

      ACE_DEBUG ((LM_INFO,
                  "\n"
                  "PolicyFactory test succeeded.\n"));
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("PolicyFactory test:");

      return -1;
    }

  return 0;
}
