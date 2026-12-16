#include "ORT_test_IORInterceptor.h"
#include "ObjectReferenceFactory.h"

#include "tao/ORB_Constants.h"

#include <cstring>

namespace
{
  void check_adapter_name (PortableInterceptor::ObjectReferenceTemplate *value,
                           PortableInterceptor::AdapterName const &expected)
  {
    PortableInterceptor::AdapterName_var name = value->adapter_name ();
    ACE_TEST_ASSERT (name->length () == expected.length ());
    for (CORBA::ULong i {}; i < expected.length (); ++i)
      {
        ACE_TEST_ASSERT (std::strcmp (name[i], expected[i]) == 0);
      }
  }
}

ORT_test_IORInterceptor::ORT_test_IORInterceptor ()
  : establish_count_ (0),
    components_establish_count_ (0)
{
}

char *
ORT_test_IORInterceptor::name ()
{
  return CORBA::string_dup ("ORT_IORInterceptor");
}

void
ORT_test_IORInterceptor::destroy ()
{
  ACE_ASSERT (this->establish_count_ > 0
              && this->components_establish_count_ > 0
              && this->establish_count_ == this->components_establish_count_);
}

void
ORT_test_IORInterceptor::establish_components (
    PortableInterceptor::IORInfo_ptr /* info */)
{
  ++this->establish_count_;

  ACE_DEBUG ((LM_DEBUG,
              "establish_components() has been invoked %d times\n",
              this->establish_count_));
}

void
ORT_test_IORInterceptor::components_established (
    PortableInterceptor::IORInfo_ptr info)
{
  ++this->components_establish_count_;

  ACE_DEBUG ((LM_DEBUG,
              "components_established() has been invoked %d times\n",
              this->establish_count_));

  PortableInterceptor::ObjectReferenceTemplate_var original = info->adapter_template ();
  PortableInterceptor::AdapterName_var expected = original->adapter_name ();
  {
    CORBA::ValueBase_var value = original->_copy_value ();
    PortableInterceptor::ObjectReferenceTemplate * const copy =
      PortableInterceptor::ObjectReferenceTemplate::_downcast (value.in ());
    ACE_TEST_ASSERT (copy != nullptr && copy != original.in ());
    check_adapter_name (copy, expected.in ());
  }
  check_adapter_name (original.in (), expected.in ());

  // Swap out the current ObjectReferenceFactory with our own.

  // Save a copy of the current ObjectReferenceFactory.
  PortableInterceptor::ObjectReferenceFactory_var old_orf =
    info->current_factory ();

  PortableInterceptor::ObjectReferenceFactory * tmp;
  ACE_NEW_THROW_EX (tmp,
                    ObjectReferenceFactory (old_orf.in ()),
                    CORBA::NO_MEMORY (
                      CORBA::SystemException::_tao_minor_code (
                        TAO::VMCID,
                        ENOMEM),
                      CORBA::COMPLETED_NO));

  PortableInterceptor::ObjectReferenceFactory_var orf = tmp;

  info->current_factory (orf.in ());
  CORBA::ULong const refs = orf->_refcount_value ();
  info->current_factory (orf.in ());
  ACE_TEST_ASSERT (orf->_refcount_value () == refs);

  PortableInterceptor::ObjectReferenceFactory_var current = info->current_factory ();
  ACE_TEST_ASSERT (current.in () == orf.in ());
}

void
ORT_test_IORInterceptor::adapter_manager_state_changed (
    char const *id,
    PortableInterceptor::AdapterState)
{
  ACE_DEBUG ((LM_DEBUG,
              "The AdapterManager [id=%C] state has changed.\n", id));
}

void
ORT_test_IORInterceptor:: adapter_state_changed (
    PortableInterceptor::ObjectReferenceTemplateSeq const &,
    PortableInterceptor::AdapterState)
{
}
