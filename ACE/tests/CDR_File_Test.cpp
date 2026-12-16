/**
 *  @file CDR_File_Test.cpp
 *
 *  @brief Checks the functionality of the ACE CDR streams used for file
 *  I/O.
 *
 *  @author Giga Giguashvili <gregoryg@ParadigmGeo.com> and Douglas C. Schmidt <d.schmidt@vanderbilt.edu>
 */

#include "test_config.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_sys_uio.h"
#include "ace/OS_NS_string.h"
#include "ace/CDR_Stream.h"
#include "ace/FILE_Connector.h"
#if defined (ACE_HAS_ALLOC_HOOKS) && (defined (ACE_LACKS_READV) || defined (ACE_LACKS_WRITEV))
# include "ace/Malloc_Allocator.h"
#endif
#include <cstdint>
#include <limits>
#include <memory>
#include "ace/Get_Opt.h"
#include "ace/ACE.h"
#include "ace/Truncate.h"

// FUZZ: disable check_for_streams_include
#include "ace/streams.h"

#if !defined (ACE_LACKS_IOSTREAM_TOTALLY)

/**
 * @class CDR_Test
 *
 * @brief Simple class that's used to read and write CDR streams.
 */
class CDR_Test
{
  /// Output the state of a @c CDR_Test object to the @c ostream.
  friend ostream& operator << (ostream &os, CDR_Test const &t);

  /// Convert the state of this object into an @c ACE_OutputCDR.
  friend void operator << (ACE_OutputCDR &os, CDR_Test const &t);

  /// Convert the @c ACE_InputCDR into the state of this object.
  friend void operator >> (ACE_InputCDR &is, CDR_Test &);

public:
  CDR_Test ();

  CDR_Test (ACE_CDR::Char o,
            ACE_CDR::Short s,
            ACE_CDR::Long w,
            ACE_CDR::ULongLong lw,
            ACE_CDR::Float f,
            ACE_CDR::Double d);

  /// Compare @a rhs for equality with @c this.
  bool operator == (CDR_Test const &rhs) const;

private:
  ACE_CDR::Char char_;
  ACE_CDR::Short word2_;
  ACE_CDR::Long word4_;
  ACE_CDR::ULongLong word8_;
  ACE_CDR::Float fpoint_;
  ACE_CDR::Double dprec_;
};

ostream &
operator << (ostream &os,
             CDR_Test const &t)
{
  os << "Char:              " << t.char_ << endl
     << "Short:             " << t.word2_ << endl
     << "Long:              " << t.word4_ << endl;

  ACE_CDR::ULongLong const hi = (t.word8_ >> 32);
  ACE_CDR::ULongLong const lo = (t.word8_ & 0xffffffff);

  os << "ULongLong 1st half: "
     << hex
     << ACE_Utils::truncate_cast<ACE_UINT32> (hi)
     << dec << endl
     << "ULongLong 2nd half: "
     << hex
     << ACE_Utils::truncate_cast<ACE_UINT32> (lo)
     << dec << endl
     << "Float:             " << t.fpoint_ << endl
     << "Double:            " << t.dprec_ << endl;
  return os;
}

CDR_Test::CDR_Test ()
  : char_ (0),
    word2_ (0),
    word4_ (0),
    word8_ (0),
    fpoint_ (0.0),
    dprec_ (0.0)
{
}

CDR_Test::CDR_Test (ACE_CDR::Char o,
                    ACE_CDR::Short s,
                    ACE_CDR::Long w,
                    ACE_CDR::ULongLong lw,
                    ACE_CDR::Float f,
                    ACE_CDR::Double d)
  : char_ (o),
    word2_ (s),
    word4_ (w),
    word8_ (lw),
    fpoint_ (f),
    dprec_ (d)
{
}

void
operator << (ACE_OutputCDR &os, CDR_Test const &t)
{
  os << t.char_;
  os << t.word2_;
  os << t.word4_;
  os << t.word8_;
  os << t.fpoint_;
  os << t.dprec_;
}

void
operator >> (ACE_InputCDR &is, CDR_Test &t)
{
  is >> t.char_;
  is >> t.word2_;
  is >> t.word4_;
  is >> t.word8_;
  is >> t.fpoint_;
  is >> t.dprec_;
}

bool
CDR_Test::operator == (CDR_Test const &rhs) const
{
  // @@ Workaround bug in egcs-1.1.1 using a single && expression
  // results in UMR errors in purify.
  if (this->char_ != rhs.char_)
  {
    return false;
  }
  if (this->word2_ != rhs.word2_)
  {
    return false;
  }
  if (this->word4_ != rhs.word4_)
  {
    return false;
  }
  if (this->word8_ != rhs.word8_)
  {
    return false;
  }
  if (!ACE::is_equal (this->fpoint_, rhs.fpoint_))
  {
    return false;
  }
  if (!ACE::is_equal (this->dprec_, rhs.dprec_))
  {
    return false;
  }
  return true;
}

static int
run_test (int write_file,
          ACE_FILE_IO &file,
          ACE_TCHAR const *filename,
          CDR_Test &cdr_test)
{
  if (write_file)
    {
      // Start small so writing this record exercises continuation blocks.
      ACE_OutputCDR output_cdr (8, ACE_CDR_BYTE_ORDER);
      output_cdr << cdr_test;
      if (!output_cdr.good_bit ())
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot marshal the CDR record\n")), -1);
        }
      ACE_TEST_ASSERT (output_cdr.begin ()->cont () != nullptr);

      *ace_file_stream::instance ()->output_file () << cdr_test;

      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Writing file %s in %s endian format...\n"),
                  filename,
                  ACE_CDR_BYTE_ORDER ? ACE_TEXT("little") : ACE_TEXT("big")));

      char const byte_order = ACE_CDR_BYTE_ORDER;
      if (file.send_n (&byte_order, 1) != 1
          || file.send_n (output_cdr.begin ()) != static_cast<ssize_t> (output_cdr.total_length ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("send failed on %p\n"),
                             filename),
                            -1);
        }
    }
  else // We're reading from the file.
    {
      ACE_FILE_Info info;
      if (file.get_info (info) == -1)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("get_info failed on %p\n"),
                             filename),
                            -1);
        }

      if (info.size_ <= 1 || static_cast<std::uintmax_t> (info.size_ - 1) >
          static_cast<std::uintmax_t> ((std::numeric_limits<ssize_t>::max) ()))
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Invalid CDR file size for %s\n"), filename), -1);
        }
      size_t const msgsize = static_cast<size_t> (info.size_ - 1);

      // Move the file pointer back to the beginning of the file.
      if (file.seek (0,
                     SEEK_SET) == -1)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("%p\n"),
                             filename),
                            -1);
        }

      char byte_order;
      ssize_t size = file.recv (&byte_order, 1);
      if (size != 1)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("Read %b bytes, rather than expected ")
                             ACE_TEXT ("1 bytes\n"),
                             size),
                            -1);
        }

      ACE_Message_Block mb (ACE_CDR::MAX_ALIGNMENT + msgsize);
      if (mb.data_block () == nullptr || mb.base () == nullptr)
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Cannot allocate CDR input buffer\n")), -1);
        }
      ACE_CDR::mb_align (std::addressof (mb));
      size = file.recv_n (mb.wr_ptr (), msgsize);
      if (size != static_cast<ssize_t> (msgsize))
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Read %b bytes, expected %B\n"), size, msgsize), -1);
        }
      mb.wr_ptr (msgsize);

      ACE_InputCDR input_cdr (std::addressof (mb));
      input_cdr.reset_byte_order ((int) byte_order);

      ACE_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("Reading file %s in %s endian format...\n"),
                  filename,
                  ACE_CDR_BYTE_ORDER ? ACE_TEXT("little") : ACE_TEXT("big")));

      CDR_Test temp;

      // Demarshal the data from the input CDR stream into the
      // <CDR_Test> object.
      input_cdr >> temp;

      if (!input_cdr.good_bit ())
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Incomplete CDR record in %s\n"), filename), -1);
        }
      *ace_file_stream::instance ()->output_file () << temp;

      if (!(temp == cdr_test))
        {
          ACE_ERROR_RETURN ((LM_ERROR, ACE_TEXT ("Data mismatch across file\n")), -1);
        }
    }

  return 0;
}

#if defined (ACE_HAS_ALLOC_HOOKS) && (defined (ACE_LACKS_READV) || defined (ACE_LACKS_WRITEV))
class File_Test_Allocator : public ACE_New_Allocator
{
public:
  void free (void *ptr) override
  {
    ACE_New_Allocator::free (ptr);
    errno = 0;
  }
};

static void
test_vector_io_errors ()
{
  char byte {};
  iovec buffers[2] {};
  buffers[1].iov_base = &byte;
  buffers[1].iov_len = 1;
  File_Test_Allocator allocator;
  ACE_Allocator *const previous = ACE_Allocator::instance (&allocator);
# if defined (ACE_LACKS_READV)
  ACE_TEST_ASSERT (ACE_OS::readv (ACE_INVALID_HANDLE, buffers, 2) == -1 && errno != 0);
# endif
# if defined (ACE_LACKS_WRITEV)
  ACE_TEST_ASSERT (ACE_OS::writev (ACE_INVALID_HANDLE, buffers, 2) == -1 && errno != 0);
# endif
  ACE_Allocator::instance (previous);
}
#endif

static void
test_short_readv (ACE_FILE_IO &file)
{
  ACE_TEST_ASSERT (file.seek (-1, SEEK_END) != -1);
  char tail[2] {'x', 'y'};
  iovec buffers[2] {};
  buffers[1].iov_base = tail;
  buffers[1].iov_len = sizeof tail;
  ACE_TEST_ASSERT (ACE_OS::readv (file.get_handle (), buffers, 2) == 1);
  ACE_TEST_ASSERT (tail[1] == 'y');
#if defined (ACE_LACKS_READV)
  ACE_TEST_ASSERT (ACE_OS::readv (file.get_handle (), buffers, -1) == -1 && errno == EINVAL);
#endif
#if defined (ACE_LACKS_WRITEV)
  ACE_TEST_ASSERT (ACE_OS::writev (file.get_handle (), buffers, -1) == -1 && errno == EINVAL);
#endif
}

static void
usage (ACE_TCHAR const *cmd)
{
  ACE_ERROR ((LM_ERROR,
              ACE_TEXT ("Usage: %s ")
              ACE_TEXT ("[-f filename [-w|-r]]"),
              cmd));
  ACE_OS::exit (1);
}

// Main function

int
run_main (int argc, ACE_TCHAR *argv[])
{
  ACE_START_TEST (ACE_TEXT ("CDR_File_Test"));

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("This is ACE Version %u.%u.%u\n\n"),
              ACE::major_version (),
              ACE::minor_version (),
              ACE::micro_version ()));

  ACE_Get_Opt get_opt (argc, argv, ACE_TEXT ("f:rw"));
  int opt;
  int reading = 1;
  int writing = 1;
  ACE_TCHAR* fn {};
  while ((opt = get_opt ()) != EOF)
    {
      switch (opt)
        {
        case 'f':
          fn = get_opt.opt_arg ();
          break;
        case 'r':
          writing = 0;
          break;
        case 'w':
          reading = 0;
          break;
        case '?':
        default:
          usage (ACE_TEXT("CDR_File_Test"));
        }
    }

  if ((!reading || !writing) && fn == nullptr)
  {
    usage (ACE_TEXT("CDR_File_Test"));
  }

  if (!reading && !writing)
  {
    usage (ACE_TEXT("CDR_File_Test"));
  }

  ACE_FILE_Addr path (ACE_TEXT ("dir/file"));
  ACE_TEST_ASSERT (path.set (path.get_path_name () + 4) == 0);
  ACE_TEST_ASSERT (ACE_OS::strcmp (path.get_path_name (), ACE_TEXT ("file")) == 0);
  ACE_FILE_Addr const copy (path);
  ACE_TEST_ASSERT (copy == path && copy.get_size () == 5);
  ACE_TEST_ASSERT (path.set (nullptr) == 0);
  ACE_TEST_ASSERT (*path.get_path_name () == 0 && path.get_size () == 1);

  ACE_FILE_Addr filename (fn);
  if (fn == nullptr)
    {
      filename.base_set (ACE_Addr::sap_any.get_type (), ACE_Addr::sap_any.get_size ());
    }

  ACE_FILE_Connector connector;
  ACE_FILE_IO file;

  // Open up the file.
  if (connector.connect (file,
                         filename,
                         nullptr,
                         ACE_Addr::sap_any,
                         0,
                         ((writing) ? (O_RDWR | O_CREAT) : O_RDONLY),
                         ACE_DEFAULT_FILE_PERMS) == -1)
    {
      ACE_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("connect failed for %p\n"),
                         filename.get_path_name ()),
                        1);
    }

  ACE_TEST_ASSERT (file.get_local_addr (filename) == 0);
  ACE_TEST_ASSERT (*filename.get_path_name () != 0);

  CDR_Test cdr_test ('a',
                     0x00ff,
                     0xaabbccdd,
                     0x01234567,
                     1.54321f,
                     1.12345);

  int status {};
  if (writing)
    {
      status = run_test (1, file, filename.get_path_name (), cdr_test);
    }
  if (status == 0 && reading)
    {
      status = run_test (0, file, filename.get_path_name (), cdr_test);
    }
  if (status == 0 && reading)
    {
      test_short_readv (file);
#if defined (ACE_HAS_ALLOC_HOOKS) && (defined (ACE_LACKS_READV) || defined (ACE_LACKS_WRITEV))
      test_vector_io_errors ();
#endif
    }
  if (file.close () == -1)
    {
      ACE_ERROR ((LM_ERROR, ACE_TEXT ("close failed for %p\n"), filename.get_path_name ()));
      status = -1;
    }

  if (fn == nullptr)
    {
      if (file.unlink () == -1)
        {
          ACE_ERROR_RETURN ((LM_ERROR,
                             ACE_TEXT ("unlink failed for %p\n"),
                             filename.get_path_name ()),
                            1);
        }
    }

  ACE_END_TEST;
  return status == 0 ? 0 : 1;
}

#else  /* ! ACE_LACKS_IOSTREAM_TOTALLY */

int
run_main (int, ACE_TCHAR *[])
{
  ACE_START_TEST (ACE_TEXT ("CDR_File_Test"));

  ACE_ERROR ((LM_INFO,
              ACE_TEXT ("iostreams not supported on this platform\n")));

  ACE_END_TEST;
  return 0;
}

#endif /* ! ACE_LACKS_IOSTREAM_TOTALLY */
