#include "INSC.h"

#include "tao/ObjectIdListC.h"

#include "ace/Log_Msg.h"
#include "ace/OS_NS_string.h"

int
ACE_TMAIN (int argc, ACE_TCHAR *argv[])
{
  int i {};

  try
    {
      // Retrieve a reference to the ORB.
      CORBA::ORB_var const orb = CORBA::ORB_init (argc, argv);

      if (argc < 2)
        {
          ACE_DEBUG ((LM_DEBUG,
                      ACE_TEXT ("No Name specified to be resolved\n")));
          return -1;
        }

      CORBA::Object_var objref;

      for (i = 1; i < argc; ++i)
        {
          if (ACE_OS::strcmp (argv [i], ACE_TEXT ("-l")) == 0)
            {
              // List initial services
              CORBA::ORB::ObjectIdList_var const list = orb->list_initial_services ();

              size_t const length = list->length ();

              if (length > 0)
                {
                  ACE_DEBUG ((LM_INFO,
                              ACE_TEXT ("Listing initial references...\n")));

                  for (CORBA::ULong n {}; n < length; ++n)
                    {
                      ACE_DEBUG ((LM_DEBUG,
                                  ACE_TEXT ("  Reference %u: %C\n"),
                                  n,
                                  static_cast<char const *> (list [n])));
                    }
                }
              else
                {
                  // We should at least get TAO's initial references,
                  // such as "RootPOA", "NameService", etc.
                  ACE_ERROR_RETURN ((LM_ERROR,
                                     "\n"
                                     "No initial references. "
                                     "This condition shouldn't happen.\n"),
                                    -1);
                }
            }
          else
            {
              objref = orb->resolve_initial_references (ACE_TEXT_ALWAYS_CHAR(argv[i]));

              if (CORBA::is_nil (objref.in ()))
                {
                  ACE_ERROR_RETURN ((LM_ERROR,
                                     ACE_TEXT (" (%P|%t) Unable to resolve the given name.\n")),
                                    -1);
                }

              INS_var const server = INS::_narrow (objref.in ());

              CORBA::String_var iorstr =
                orb->object_to_string (server.in ());
              ACE_DEBUG ((LM_DEBUG,
                          ACE_TEXT ("Resolved IOR for %s : %C\n"),
                          argv [i],
                          iorstr.in ()));

              CORBA::String_var test_ins_result =
                server->test_ins ();

              ACE_DEBUG ((LM_DEBUG,
                          ACE_TEXT ("\nResult of Remote Call : %C\n"),
                          test_ins_result.in ()));
            }
        }
    }
  catch (CORBA::ORB::InvalidName const &)
    {
      ACE_DEBUG ((LM_DEBUG, ACE_TEXT ("Cannot resolve <%s>\n"), argv[i]));
    }
  catch (CORBA::Exception const &ex)
    {
      ex._tao_print_exception ("Exception:");
    }

  return 0;
}
