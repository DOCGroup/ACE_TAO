#include "tao/ORB.h"
#include "tao/Object.h"
#include "tao/SystemException.h"
#include "tao/params.h"
#include "tao/ORB_Core.h"
#include <cstring>
#include <string>

#include "ace/Log_Msg.h"

// Valid test IOR.
// Do not attempt to narrow the object represented by this IOR, nor
// should you modify the IOR unless you replace it with another
// valid one!
static constexpr char IOR[] =
"IOR:010000001600000049444c3a43756269745f466163746f72793a312e30000000010000000000000090000000010102cd14000000616e647572696c2e6563652e7563692e6564750057fecdcd2d00000014010f004e5550000000130000000001000000006368696c645f706f61000000000001000000666163746f7279cdcdcd03000000000000000800000001cdcdcd004f4154010000001400000001cdcdcd01000100000000000901010000000000004f41540400000001cd0000";

namespace
{
  bool test_nullable_names ()
  {
    TAO_ORB_Parameters parameters;
    struct Parameter_Name
    {
      void (TAO_ORB_Parameters::*set) (char const *);
      char const *(TAO_ORB_Parameters::*get) () const;
    };
    Parameter_Name const parameter_names[] = {
      {&TAO_ORB_Parameters::collocation_resolver_name, &TAO_ORB_Parameters::collocation_resolver_name},
      {&TAO_ORB_Parameters::protocols_hooks_name, &TAO_ORB_Parameters::protocols_hooks_name},
      {&TAO_ORB_Parameters::thread_lane_resources_manager_factory_name,
       &TAO_ORB_Parameters::thread_lane_resources_manager_factory_name},
      {&TAO_ORB_Parameters::dynamic_thread_pool_config_name, &TAO_ORB_Parameters::dynamic_thread_pool_config_name},
      {&TAO_ORB_Parameters::stub_factory_name, &TAO_ORB_Parameters::stub_factory_name},
      {&TAO_ORB_Parameters::poa_factory_name, &TAO_ORB_Parameters::poa_factory_name},
      {&TAO_ORB_Parameters::endpoint_selector_factory_name, &TAO_ORB_Parameters::endpoint_selector_factory_name}
    };
    for (Parameter_Name const &entry : parameter_names)
      {
        (parameters.*entry.set) ("configured");
        if (std::strcmp ((parameters.*entry.get) (), "configured") != 0)
          {
            return false;
          }
        (parameters.*entry.set) (nullptr);
        if (*(parameters.*entry.get) () != '\0')
          {
            return false;
          }
      }
    parameters.default_init_ref (nullptr);
    CORBA::String_var const initial_reference = parameters.default_init_ref ();
    if (*initial_reference.in () != '\0')
      {
        return false;
      }

    struct Adapter_Name
    {
      void (*set) (char const *);
      char const *(*get) ();
    };
    Adapter_Name const adapter_names[] = {
      {&TAO_ORB_Core::dynamic_adapter_name, &TAO_ORB_Core::dynamic_adapter_name},
      {&TAO_ORB_Core::ifr_client_adapter_name, &TAO_ORB_Core::ifr_client_adapter_name},
      {&TAO_ORB_Core::typecodefactory_adapter_name, &TAO_ORB_Core::typecodefactory_adapter_name},
      {&TAO_ORB_Core::iorinterceptor_adapter_factory_name, &TAO_ORB_Core::iorinterceptor_adapter_factory_name},
      {&TAO_ORB_Core::valuetype_adapter_factory_name, &TAO_ORB_Core::valuetype_adapter_factory_name}
    };
    for (Adapter_Name const &entry : adapter_names)
      {
        std::string const original_name (entry.get ());
        entry.set (nullptr);
        bool const cleared = *entry.get () == '\0';
        entry.set (original_name.c_str ());
        if (!cleared)
          {
            return false;
          }
      }
    return true;
  }
}

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  CORBA::ORB_var orb;

  try
    {
      if (!test_nullable_names ())
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Nullable string setter test failed\n")), 1);
        }

      constexpr char orbid[] = "mighty_orb";

      CORBA::ORB_ptr my_orb {};

      {
        CORBA::ORB_var const initial_orb = CORBA::ORB_init (argc, argv, orbid);

        my_orb = initial_orb.in ();

        // Once we leave this scope, the ORB is released but it should
        // be possible to obtain the same ORB with another call to
        // CORBA::ORB_init() by using the same ORBid argument that was
        // assigned to this ORB.
      }

      // Verify that the same ORB is returned from a second call to
      // CORBA::ORB_init() in a different scope when the same ORBid is
      // used in that scope.

      orb = CORBA::ORB_init (argc, argv, orbid);

      // This isn't portable, but TAO implements an ORB_ptr as a
      // pointer so we're okay.
      //
      // Check if the ORB returned from the ORB_init() call is the
      // same.
      if (my_orb == orb.in ())
        {
          ACE_DEBUG ((LM_INFO,
                      "\n"
                      "The ORB <%C> was successfully returned from a second\n"
                      "call to CORBA::ORB_init() after it was released in\n"
                      "a previous scope.\n"
                        "\n",
                      orbid));
        }
      else
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             "\n"
                             "ORB <%C> was not successfully returned from a\n"
                             "second call to CORBA::ORB_init() despite the\n"
                             "fact it wasn't explicitly destroyed.\n"
                             "\n",
                             orbid),
                            1);
        }

      // Now explicitly destroy the ORB with the given ORBid and
      // attempt to initialize a new ORB with the same ORBid.

      orb->destroy ();

      orb = CORBA::ORB_init (argc, argv, orbid);

      // This isn't portable, but TAO implements an ORB_ptr as a
      // pointer so we're okay.
      //
      // Check if the ORB returned from the ORB_init() call is the
      // same.
      if (my_orb != orb.in ())
        {
          ACE_DEBUG ((LM_INFO,
                      "\n"
                      "A new ORB with ORBid <%C> was successfully returned\n"
                      "from a second call to CORBA::ORB_init() after the\n"
                      "first ORB with the same ORBid was destroyed.\n"
                      "\n",
                      orbid));
        }
      else
        {
          ACE_ERROR ((LM_ERROR,
                      "\n"
                      "ORB <%C> was not successfully destroyed.\n"
                      "\n",
                      orbid));

          throw CORBA::INTERNAL ();
        }

      // Create an object (but don't narrow() it) so that we can test
      // that some of the TAO_Stub internals are functioning properly
      // (leaks, etc).

      CORBA::Object_var const object = orb->string_to_object (IOR);

      // Initialize another two ORBs but don't explicitly destroy them
      // to allow testing of TAO's internal ORB table resource
      // clean-up.
      CORBA::ORB_var const orb2 = CORBA::ORB_init (argc, argv, "ORB number 2");

      CORBA::ORB_var const orb3 = CORBA::ORB_init (argc, argv, "ORB number 3");

      // Now try to perform an operation using the destroyed ORB
      // pseudo object.  A CORBA::OBJECT_NOT_EXIST() exception should
      // be thrown.  This also tests whether or not exceptions or the
      // ORB itself break when the last ORB is released.

      orb->destroy ();

      CORBA::Object_var const obj = orb->resolve_initial_references ("RootPOA");

      // If we get here, then something went wrong.  A
      // CORBA::OBJECT_NOT_EXIST() exception should have been thrown!.
      ACE_ERROR ((LM_ERROR,
                  "\n"
                  "CORBA::OBJECT_NOT_EXIST() exception was not thrown\n"
                  "during attempt to perform an ORB operation using\n"
                  "destroyed ORB <%C>\n"
                  "The CORBA::OBJECT_NOT_EXIST() exception should have\n"
                  "been thrown!\n"
                  "\n",
                  orbid));

      throw CORBA::INTERNAL ();
    }
  catch (CORBA::OBJECT_NOT_EXIST const &exc)
    {
      // Do something with the exception to make sure it actually
      // exists.  If it doesn't exist then there is something wrong
      // with exception lifetime.
      ACE_DEBUG ((LM_INFO,
                  "\n"
                  "Successfully caught CORBA system exception after the\n"
                  "last ORB was released with the following repository ID:\n"
                  "  %C\n"
                  "This exception was expected.  It is safe to ignore it.\n",
                  exc._rep_id ()));
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Caught unexpected exception:");

      ACE_DEBUG ((LM_ERROR,
                  "\n"
                  "ORB_init test failed.\n"));

      return 1;
    }

  ACE_DEBUG ((LM_INFO,
              "\n"
              "ORB_init test completed successfully.\n"));

  return 0;
}
