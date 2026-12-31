/**
 * @file main.cpp
 * @brief Exercise implicit and explicit defaults across union discriminator types.
 */

#include "testC.h"
#include "tao/CDR.h"
#include "ace/Log_Msg.h"
#include "ace/OS_main.h"
#include <type_traits>
#include <utility>

template <typename Union, typename = void>
struct Has_Default : std::false_type
{
};

template <typename Union>
struct Has_Default<Union, std::void_t<decltype (std::declval<Union &> ()._default ())>> : std::true_type
{
};

static_assert (!Has_Default<CharFullCoverage>::value);
static_assert (!Has_Default<Int8FullCoverage>::value);
static_assert (!Has_Default<Uint8FullCoverage>::value);
static_assert (!Has_Default<OctetFullCoverage>::value);

static int
failure (char const *name, char const *operation)
{
  ACE_ERROR ((LM_ERROR, ACE_TEXT ("%C: %C failed\n"), name, operation));
  return 1;
}

template <typename Union, typename Discriminator_Type>
static int
check_discriminator (char const *name, char const *operation,
                     Union const &value, Discriminator_Type expected)
{
  if (value._d () != expected)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("%C: %C discriminator is %d, expected %d\n"),
                  name, operation, static_cast<int> (value._d ()), static_cast<int> (expected)));
      return 1;
    }
  return 0;
}

template <typename Union>
static bool
round_trip (Union const &value, Union &copy)
{
  TAO_OutputCDR output;
  if (!(output << value))
    {
      return false;
    }
  TAO_InputCDR input (output);
  return static_cast<bool> (input >> copy);
}

template <typename Union, typename Discriminator_Type>
static int
check_implicit_default (char const *name, Discriminator_Type expected)
{
  Union value;
  int errors = check_discriminator (name, "constructor", value, expected);
  value.covered (17);
  value._default ();
  errors += check_discriminator (name, "_default", value, expected);
  if (errors != 0)
    {
      return errors;
    }

  Union copy;
  if (!round_trip (value, copy))
    {
      return failure (name, "CDR round trip");
    }
  return check_discriminator (name, "CDR round trip", copy, expected);
}

template <typename Union, typename Discriminator_Type>
static int
check_explicit_default (char const *name, Discriminator_Type expected)
{
  Union value;
  int errors = check_discriminator (name, "constructor", value, expected);
  value.covered (17);
  value.other (29);
  errors += check_discriminator (name, "default branch setter", value, expected);
  if (errors != 0)
    {
      return errors;
    }

  Union copy;
  if (!round_trip (value, copy))
    {
      return failure (name, "CDR round trip");
    }
  errors += check_discriminator (name, "CDR round trip", copy, expected);
  if (copy.other () != 29)
    {
      errors += failure (name, "default branch value");
    }
  return errors;
}

template <typename Union, typename Discriminator_Type>
static int
check_full_coverage (char const *name, Discriminator_Type discriminator)
{
  Union value;
  value.covered (17);
  value._d (discriminator);
  Union copy;
  if (!round_trip (value, copy))
    {
      return failure (name, "CDR round trip");
    }
  int errors = check_discriminator (name, "CDR round trip", copy, discriminator);
  if (copy.covered () != 17)
    {
      errors += failure (name, "covered branch value");
    }
  return errors;
}

int
ACE_TMAIN (int, ACE_TCHAR *[])
{
  try
    {
      int errors {};
      errors += check_implicit_default<Char127Default> ("char, 127 labels", static_cast<CORBA::Char> (127));
      errors += check_implicit_default<Char128Default> ("char, 128 labels", static_cast<CORBA::Char> (128));
      errors += check_implicit_default<Char200Default> ("char, default 200", static_cast<CORBA::Char> (200));
      errors += check_explicit_default<CharExplicitDefault> ("char, explicit default", static_cast<CORBA::Char> (128));
      errors += check_implicit_default<Int8Default> ("int8, 128 labels", static_cast<CORBA::Int8> (-128));
      errors += check_explicit_default<Int8ExplicitDefault> ("int8, explicit default", static_cast<CORBA::Int8> (-128));
      errors += check_implicit_default<Uint8BoundaryDefault> ("uint8, default 128", static_cast<CORBA::UInt8> (128));
      errors += check_implicit_default<Uint8Default> ("uint8, default 200", static_cast<CORBA::UInt8> (200));
      errors += check_explicit_default<Uint8ExplicitDefault> (
        "uint8, explicit default", static_cast<CORBA::UInt8> (200));
      errors += check_implicit_default<OctetBoundaryDefault> ("octet, default 128", static_cast<CORBA::Octet> (128));
      errors += check_implicit_default<OctetDefault> ("octet, default 200", static_cast<CORBA::Octet> (200));
      errors += check_explicit_default<OctetExplicitDefault> (
        "octet, explicit default", static_cast<CORBA::Octet> (200));

      errors += check_full_coverage<CharFullCoverage> ("char, 256 labels", static_cast<CORBA::Char> (255));
      errors += check_full_coverage<Int8FullCoverage> ("int8, 256 labels", static_cast<CORBA::Int8> (-128));
      errors += check_full_coverage<Uint8FullCoverage> ("uint8, 256 labels", static_cast<CORBA::UInt8> (255));
      errors += check_full_coverage<OctetFullCoverage> ("octet, 256 labels", static_cast<CORBA::Octet> (255));

      errors += check_implicit_default<ShortDefault> ("short", static_cast<CORBA::Short> (-32767));
      errors += check_implicit_default<UShortDefault> ("unsigned short", static_cast<CORBA::UShort> (200));
      errors += check_implicit_default<LongDefault> ("long", static_cast<CORBA::Long> (-2147483646));
      errors += check_implicit_default<ULongDefault> ("unsigned long", static_cast<CORBA::ULong> (200));
      errors += check_implicit_default<LongLongDefault> ("long long", static_cast<CORBA::LongLong> (1));
      errors += check_implicit_default<ULongLongDefault> ("unsigned long long", static_cast<CORBA::ULongLong> (200));
      errors += check_implicit_default<BooleanDefault> ("boolean", true);
      errors += check_implicit_default<EnumDefault> ("enum", unused);
      errors += check_implicit_default<WcharDefault> ("wchar", static_cast<CORBA::WChar> (0));
      return errors == 0 ? 0 : 1;
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Union discriminator defaults");
      return 1;
    }
}
