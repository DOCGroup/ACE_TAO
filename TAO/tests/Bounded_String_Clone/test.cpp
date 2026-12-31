/**
 * @file test.cpp
 * @brief Verify bounded string argument clones retain their terminator and own their data.
 */
#include "tao/AnyTypeCode/Any.h"
#include "tao/BD_String_Argument_T.h"
#include "tao/CORBA_String.h"
#include "tao/CDR.h"
#include "ace/Log_Msg.h"
#include "ace/OS_main.h"
#include <memory>

template <class String_Var>
bool test_clone (typename String_Var::s_traits::char_type const *text)
{
  constexpr size_t bound = 20;
  using Character = typename String_Var::s_traits::char_type;
  using Argument = TAO::In_BD_String_Clonable_Argument_T<String_Var, bound, TAO::Any_Insert_Policy_Noop>;

  Character source[bound + 1] {};
  ACE_OS::strsncpy (source, text, bound + 1);
  Argument argument (source);
  std::unique_ptr<TAO::Argument> clone (argument.clone ());
  Argument const * const cloned_argument = dynamic_cast<Argument const *> (clone.get ());
  if (cloned_argument == nullptr || cloned_argument->arg () == source
      || ACE_OS::strcmp (cloned_argument->arg (), text) != 0)
    {
      return false;
    }

  source[0] = static_cast<Character> ('X');
  TAO_OutputCDR output;
  if (!clone->marshal (output))
    {
      return false;
    }
  TAO_InputCDR input (output);
  String_Var decoded;
  return (input >> decoded.out ()) && ACE_OS::strcmp (decoded.in (), text) == 0;
}

int ACE_TMAIN (int, ACE_TCHAR *[])
{
  if (!test_clone<CORBA::String_var> ("")
      || !test_clone<CORBA::String_var> ("short")
      || !test_clone<CORBA::String_var> ("12345678901234567890")
      || !test_clone<CORBA::WString_var> (L"")
      || !test_clone<CORBA::WString_var> (L"short")
      || !test_clone<CORBA::WString_var> (L"12345678901234567890"))
    {
      ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Bounded string clone test failed\n")), 1);
    }
  return 0;
}
