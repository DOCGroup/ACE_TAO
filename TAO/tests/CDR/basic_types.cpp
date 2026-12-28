/**
 *  @file basic_types.cpp
 *
 * @brief Test the basic funcionality of a CDR stream by encoding some
 * basic types and then decoding them again.
 *
 *  @author Carlos O'Ryan
 */

#include "tao/ORB.h"
#include <cstring>
#include "tao/debug.h"
#include "tao/CDR.h"
#include "tao/AnyTypeCode/Any.h"
#include "tao/PortableServer/Basic_SArguments.h"
#include "tao/PortableServer/Special_Basic_SArguments.h"

#include "ace/Get_Opt.h"
#include "ace/Log_Msg.h"

static int
test_std_string_bounds ()
{
  std::string const value (5, 'x');
  TAO_OutputCDR output;
  if (!(output << ACE_OutputCDR::from_std_string (value, 5)))
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Bounded std::string insertion failed\n"), 1);
  }

  try
    {
      output << ACE_OutputCDR::from_std_string (value, 4);
      ACE_ERROR_RETURN ((LM_ERROR, "Oversized std::string was accepted\n"), 1);
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }

#if !defined(ACE_LACKS_STD_WSTRING)
  std::wstring const wide (5, L'x');
  if (!(output << ACE_OutputCDR::from_std_wstring (wide, 5)))
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Bounded std::wstring insertion failed\n"), 1);
  }
  try
    {
      output << ACE_OutputCDR::from_std_wstring (wide, 4);
      ACE_ERROR_RETURN ((LM_ERROR, "Oversized std::wstring was accepted\n"), 1);
    }
  catch (CORBA::BAD_PARAM const &)
    {
    }
#endif

  std::size_t const max_length = (std::numeric_limits<ACE_CDR::ULong>::max) ();
  if (!TAO_VERSIONED_NAMESPACE_NAME::tao_valid_std_string_length (max_length - 1, 0) ||
      TAO_VERSIONED_NAMESPACE_NAME::tao_valid_std_string_length (max_length, 0) ||
      TAO_VERSIONED_NAMESPACE_NAME::tao_valid_std_string_length (5, 4) ||
      TAO_VERSIONED_NAMESPACE_NAME::tao_valid_std_string_length (5, 3))
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Incorrect std::string length validation\n"), 1);
  }
  if (sizeof (std::size_t) > sizeof (ACE_CDR::ULong) &&
      TAO_VERSIONED_NAMESPACE_NAME::tao_valid_std_string_length (max_length + 1, 0))
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Unrepresentable CDR length accepted\n"), 1);
  }

  return 0;
}

static int n = 4096;
static int nloops = 100;

template<typename Holder>
static int
test_boolean_holder ()
{
  Holder holder;
  if (holder.arg ())
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Default Boolean holder is not false\n"), 1);
  }

  TAO_OutputCDR output;
  if (!holder.marshal (output))
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Boolean holder marshal failed\n"), 1);
  }

  TAO_InputCDR input (output);
  CORBA::Octet octet;
  if (!input.read_octet (octet) || octet != 0)
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Default Boolean was not encoded as octet 0\n"), 1);
  }

  CORBA::Boolean value = true;
  TAO_InputCDR round_trip (output);
  if (!round_trip.read_boolean (value) || value)
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Default Boolean round-trip failed\n"), 1);
  }

  return 0;
}

static int
test_sargument_initialization ()
{
  using Boolean_Traits = TAO::SArg_Traits<ACE_InputCDR::to_boolean>;
  using Long_Traits = TAO::SArg_Traits<CORBA::Long>;

  Boolean_Traits::ret_val boolean_ret;
  Boolean_Traits::out_arg_val boolean_out;
  Long_Traits::ret_val long_ret;
  Long_Traits::out_arg_val long_out;

  if (boolean_ret.arg () || boolean_out.arg () || long_ret.arg () != 0 || long_out.arg () != 0)
  {
    ACE_ERROR_RETURN ((LM_ERROR, "Default skeleton argument holder is not value-initialized\n"), 1);
  }

  if (test_boolean_holder<Boolean_Traits::ret_val> () != 0 ||
      test_boolean_holder<Boolean_Traits::out_arg_val> () != 0)
  {
    return 1;
  }

  return 0;
}

struct CDR_Test_Types
{
  CDR_Test_Types ();

  CORBA::Octet o;
  CORBA::Short s;
  CORBA::Long l;
  char const *str;
  CORBA::Double d;
  CORBA::Any any;

  enum {
    ARRAY_SIZE = 10
  };

  CORBA::Short a[ARRAY_SIZE];
};

CDR_Test_Types::CDR_Test_Types ()
  : o (1), s (2), l (4),
    str ("abc"), d (8)
{
  any <<= CORBA::Short (s);

  for (int i = 0; i < CDR_Test_Types::ARRAY_SIZE; ++i)
    {
      a[i] = i;
    }
}

static int
test_put (TAO_OutputCDR &cdr, CDR_Test_Types &test_types)
{
  for (int i = 0; i < n; ++i)
    {
      if (cdr.write_octet (test_types.o) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "write_octet[%d] failed\n",
                             i),
                            1);
        }
      if (cdr.write_short (test_types.s) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "write_short[%d] failed\n",
                             i),
                            1);
        }
      if (cdr.write_octet (test_types.o) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "write_octet-2[%d] failed\n",
                             i),
                            1);
        }
      if (cdr.write_long (test_types.l) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "write_long[%d] failed\n",
                             i),
                            1);
        }
      if (cdr.write_long (test_types.l) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "write_long-2[%d] failed\n",
                             i),
                            1);
        }
#if 0
      if (cdr.write_string (test_types.str) == 0)
        ACE_ERROR_RETURN ((LM_ERROR,
                           "write_string[%d] failed\n",
                           i),
                          1);
#endif
      if (!(cdr << test_types.any))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "encode Any [%d] failed\n",
                             i),
                            1);
        }
    }

  return 0;
}

static int
test_get (TAO_InputCDR &cdr, CDR_Test_Types const &test_types)
{
  CORBA::Octet xo {};
  CORBA::Short xs {};
  CORBA::Long xl {};
  CORBA::Any any {};

  for (int i = 0; i < n; ++i)
    {
      if (cdr.read_octet (xo) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "read_octet[%d] failed\n",
                             i),
                            1);
        }
      if (xo != test_types.o)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "octet[%d] differs\n",
                             i),
                            1);
        }
      if (cdr.read_short (xs) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "read_short[%d] failed\n",
                             i), 1);
        }
      if (xs != test_types.s)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "short[%d] differs\n",
                             i),
                            1);
        }
      if (cdr.read_octet (xo) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "read_octet-2[%d] failed\n",
                             i),
                            1);
        }
      if (xo != test_types.o)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "octet-2[%d] differs\n",
                             i),
                            1);
        }
      if (cdr.read_long (xl) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "read_long[%d] failed\n",
                             i),
                            1);
        }
      if (xl != test_types.l)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "long[%d] differs\n",
                             i),
                            1);
        }
      if (cdr.read_long (xl) == 0)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "read_long-2[%d] failed\n",
                             i),
                            1);
        }
      if (xl != test_types.l)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "long-2[%d] differs\n",
                             i),
                            1);
        }
#if 0
      CORBA::String xstr;
      if (cdr.read_string (xstr) == 0)
        ACE_ERROR_RETURN ((LM_ERROR,
                           "read_string2[%d] failed\n",
                           i),
                          1);
      if (std::strcmp (xstr, test_types.str) != 0)
        ACE_ERROR_RETURN ((LM_ERROR,
                           "string[%d] differs\n",
                           i),
                          1);
      CORBA::string_free (xstr);
#endif
      if (cdr >> any)
        {
          CORBA::Short s {};
          if (any >>= s)
            {
              if (test_types.s != s)
                {
                  ACE_ERROR_RETURN ((LM_ERROR,
                                     "Any short mismatch [%d != %d in loop %d]\n",
                                     test_types.s,
                                     s,
                                     i),
                                    1);
                }
            }
          else
            {
              ACE_ERROR_RETURN ((LM_ERROR,
                                 "Any did not receive a short [%d]\n",
                                 i),
                                1);
            }
        }
      else
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "Any decode failed [%d]\n",
                             i),
                            1);
        }
    }

  return 0;
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  try
    {
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (test_std_string_bounds () != 0)
      {
        return 1;
      }

      if (test_sargument_initialization () != 0)
      {
        return 1;
      }

      ACE_Get_Opt get_opt (argc, argv, ACE_TEXT ("dn:l:"));
      int opt {};

      while ((opt = get_opt ()) != EOF)
              {
                switch (opt)
                  {
                    case 'd':
                      ++TAO_debug_level;
                      break;
                    case 'n':
                      n = ACE_OS::atoi (get_opt.opt_arg ());
                      break;
                    case 'l':
                      nloops = ACE_OS::atoi (get_opt.opt_arg ());
                      break;
                    case '?':
                    default:
                      ACE_DEBUG ((LM_DEBUG,
                                  "Usage: %s "
                                  "-d debug"
                                  "-n <num> "
                                  "-l <loops> "
                                  "\n",
                                  argv[0]));
                      return -1;
                    }
              }

      for (int i = 0; i < nloops; ++i)
              {
                TAO_OutputCDR output;
                CDR_Test_Types test_types;

                if (test_put (output, test_types) != 0)
                  {
                    return 1;
                  }
                TAO_InputCDR input (output);
                if (TAO_debug_level > 0)
                  {
                    ACE_DEBUG ((LM_DEBUG, "Output CDR:\n"));
                    ACE_HEX_DUMP ((LM_DEBUG, input.rd_ptr (), 64));
                    ACE_DEBUG ((LM_DEBUG, "Input CDR:\n"));
                    ACE_HEX_DUMP ((LM_DEBUG, input.rd_ptr (), 64));
                  }

                if (test_get (input, test_types) != 0)
                  {
                    return 1;
                  }
              }
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Basic_Types");
      return 1;
    }

  return 0;
}
