/**
 * @file Storable_FlatFileStream.cpp
 * @author Marina Spivak <marina@cs.wustl.edu>
 * @author Byron Harris <harrisb@ociweb.com>
 */

#include "tao/Storable_FlatFileStream.h"

#include "ace/OS_NS_unistd.h"
#include "ace/OS_Errno.h"
#include "ace/OS_NS_fcntl.h"
#include "ace/OS_NS_sys_stat.h"
#include "ace/OS_NS_strings.h"
#include <limits>
#include "ace/Truncate.h"
#include "tao/debug.h"

#if defined (ACE_HAS_MNTENT)
#include <mntent.h>
#endif /* ACE_HAS_MNTENT */

#include <cstdio>
#include <cstring>
#include <memory>

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

namespace
{
  /// Avoids using fscanf to read an integer as any
  /// whitespace following the newline will be
  /// consumed. This could create problems if
  /// the data that follows the newline is binary.
  template<typename T>
  void read_integer(char const *format, T & i, TAO::Storable_Base::Storable_State & state, FILE * fl)
  {
    char buf[BUFSIZ];
    char * result = ACE_OS::fgets (buf, BUFSIZ, fl);

    if (result == nullptr)
      {
        if (feof (fl))
          {
            state = TAO::Storable_Base::eofbit;
            return;
          }
        state = TAO::Storable_Base::badbit;
        return;
      }

    /// Consume any starting newline, as fscanf would
    /// do.
    if (buf[0] == '\n')
      {
        result = ACE_OS::fgets (buf, BUFSIZ, fl);
      }

    if (result == nullptr)
      {
        if (feof (fl))
          {
            state = TAO::Storable_Base::eofbit;
            return;
          }
        state = TAO::Storable_Base::badbit;
        return;
      }

    switch (std::sscanf (buf, format, std::addressof (i)))
      {
      case 0:
        state = TAO::Storable_Base::badbit;
        return;
      case EOF:
        state = TAO::Storable_Base::eofbit;
        return;
      }
  }

  int file_copy (FILE *f1, FILE *f2)
  {
    char buffer[BUFSIZ];
    size_t n_read;

    while (!feof (f1))
      {
        n_read =
          ACE_OS::fread(buffer, 1, sizeof(buffer), f1);
        if (n_read > 0)
          {
            if (ACE_OS::fwrite(buffer, 1, n_read, f2) != n_read)
              {
                if (TAO_debug_level > 0)
                  {
                    TAOLIB_ERROR ((LM_ERROR,
                                   ACE_TEXT ("(%P|%t) TAO::Storable_FlatFileStream, file_copy, f2 handle = %H, %p\n"),
                                   ACE_OS::fileno(f2), ACE_TEXT ("ACE_OS::fwrite")));
                  }
                return -1;
              }
          }
        else
          {
            errno = 0;
            if (!feof (f1))
              {
                if (TAO_debug_level > 0)
                  {
                    TAOLIB_ERROR ((LM_ERROR,
                                   ACE_TEXT ("(%P|%t) TAO::Storable_FlatFileStream, file_copy, f1 handle = %H, %p\n"),
                                   ACE_OS::fileno(f1), ACE_TEXT ("ACE_OS::fread")));
                  }
                return -1;
              }
          }
      }
    return 0;
  }
}

TAO::Storable_FlatFileStream::Storable_FlatFileStream (std::string const &file,
                                                       char const *mode,
                                                       bool use_backup,
                                                       bool retry_on_ebadf)
  : Storable_Base(use_backup, retry_on_ebadf)
  , filelock_ ()
  , file_(file)
  , mode_(mode)
{
  // filelock_ will be completely initialized in call to init ().
  filelock_.handle_ = ACE_INVALID_HANDLE;
  filelock_.lockname_ = nullptr;
}

TAO::Storable_FlatFileStream::~Storable_FlatFileStream ()
{
  if ( fl_ != nullptr )
    {
      this->close();
    }
}

void
TAO::Storable_FlatFileStream::do_remove ()
{
  ACE_OS::unlink(file_.c_str());
}

int
TAO::Storable_FlatFileStream::exists ()
{
  // We could check the mode for this file, but for now just check exists
  return ! ACE_OS::access(file_.c_str(), F_OK);
}

int
TAO::Storable_FlatFileStream::reopen ()
{
  if (TAO_debug_level > 0)
    {
      TAOLIB_DEBUG ((LM_DEBUG,
                     ACE_TEXT ("TAO (%P|%t) Storable_FlatFileStream::reopen, ")
                     ACE_TEXT (" handle = %H\n"),
                     filelock_.handle_));
    }
  this->close();
  return this->open();
}

int
TAO::Storable_FlatFileStream::open()
{
  // For now, three flags exist "r", "w",  and "c"
  int flags {};
  char const *fdmode {};
  if (std::strchr (mode_.c_str (), 'r'))
    {
      if (std::strchr (mode_.c_str (), 'w'))
        {
          flags = O_RDWR, fdmode = "w+";
        }
      else
        {
          flags = O_RDONLY, fdmode = "r";
        }
    }
  else
    {
      flags = O_WRONLY, fdmode = "w";
    }
  if (std::strchr (mode_.c_str (), 'c'))
    {
      flags |= O_CREAT;
    }

#ifndef ACE_WIN32
  if (ACE_OS::flock_init (std::addressof (filelock_), flags,
                          ACE_TEXT_CHAR_TO_TCHAR (file_.c_str ()), 0666) != 0)
    {
      TAOLIB_ERROR_RETURN ((LM_ERROR,
                            ACE_TEXT ("(%P|%t) Storable_FFS::open ")
                            ACE_TEXT ("Cannot open file %C for mode %C: %p\n"),
                            file_.c_str (), mode_.c_str (), ACE_TEXT ("ACE_OS::flock_init")),
                           -1);
    }
#else
  filelock_.handle_ = ACE_OS::open (file_.c_str (), flags, 0);
  if (filelock_.handle_ == ACE_INVALID_HANDLE)
    {
      TAOLIB_ERROR_RETURN ((LM_ERROR,
                            ACE_TEXT ("(%P|%t) Storable_FFS::open ")
                            ACE_TEXT ("Cannot open file %C for mode %C: %p\n"),
                            file_.c_str (), mode_.c_str (), ACE_TEXT ("ACE_OS::open")),
                           -1);
    }
#endif

  this->fl_ = nullptr;
  for (int attempts = this->retry_on_ebadf_ ? 2 : 1;
       attempts > 0 && this->fl_ == nullptr;
       --attempts)
    {
#if !defined (ACE_WIN32) && !defined (ACE_LACKS_DUP)
      ACE_HANDLE const stream_handle = ACE_OS::dup (filelock_.handle_);
      if (stream_handle == ACE_INVALID_HANDLE)
        {
          break;
        }
      this->fl_ = ACE_OS::fdopen (stream_handle, ACE_TEXT_CHAR_TO_TCHAR (fdmode));
      if (this->fl_ == nullptr)
        {
          int const saved_errno = errno;
          ACE_OS::close (stream_handle);
          errno = saved_errno;
        }
#else
      this->fl_ = ACE_OS::fdopen (filelock_.handle_, ACE_TEXT_CHAR_TO_TCHAR (fdmode));
#endif

      if (this->fl_ == nullptr)
        {
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR,
                             ACE_TEXT ("(%P|%t) Storable_FFS::open ")
                             ACE_TEXT ("Cannot open file %C for mode %C: %p\n"),
                             file_.c_str(), mode_.c_str(), ACE_TEXT ("ACE_OS::fdopen")));
            }
          if (errno != EBADF)
            {
              break;
            }
        }
    }
#ifndef ACE_WIN32
  if (this->fl_ == nullptr)
    {
      int const saved_errno = errno;
      ACE_OS::flock_destroy (std::addressof (filelock_), 0);
      errno = saved_errno;
    }
#endif
  return this->fl_ == nullptr ? -1 : 0;
}

int
TAO::Storable_FlatFileStream::close()
{
  ACE_OS::fflush(fl_);
#ifndef ACE_WIN32
# if defined (ACE_LACKS_DUP)
  // The stream owns the lock's handle when it cannot be duplicated.
  ACE_OS::flock_unlock (std::addressof (filelock_));
  filelock_.handle_ = ACE_INVALID_HANDLE;
# endif
  ACE_OS::flock_destroy (std::addressof (filelock_), 0);
#endif
  ACE_OS::fclose (fl_);
                         // we still need to destroy the FILE*

  fl_ = nullptr;
  return 0;
}

int
TAO::Storable_FlatFileStream::flock (int whence, int start, int len)
{
  int result {};
#if defined (ACE_WIN32)
  ACE_UNUSED_ARG (whence);
  ACE_UNUSED_ARG (start);
  ACE_UNUSED_ARG (len);
#else
  bool const shared = std::strcmp(mode_.c_str(), "r") == 0;
  result = -1;
  bool retry {};
  for (int attempts = this->retry_on_ebadf_ ? 2 : 1;
       attempts > 0 && result != 0;
       --attempts)
    {
      if (retry)
        {
          this->reopen();
        }
      retry = true;
      result = shared ?
        ACE_OS::flock_rdlock(std::addressof (filelock_), whence, start, len) :
        ACE_OS::flock_wrlock(std::addressof (filelock_), whence, start, len);
      if (result != 0)
        {
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR,
                             ACE_TEXT ("TAO (%P|%t) - ")
                             ACE_TEXT ("Storable_FlatFileStream::flock, ")
                             ACE_TEXT ("File %C, %p\n"),
                             file_.c_str (),
                             (shared ? ACE_TEXT("rdlock") : ACE_TEXT("wrlock"))));
            }
          if (errno != EBADF)
            {
              break;
            }
        }
    }

#endif
  return result;
}

int
TAO::Storable_FlatFileStream::funlock (int whence, int start, int len)
{
  int result {};
#if defined (ACE_WIN32)
  ACE_UNUSED_ARG (whence);
  ACE_UNUSED_ARG (start);
  ACE_UNUSED_ARG (len);
#else
  result = -1;
  bool retry {};
  for (int attempts = this->retry_on_ebadf_ ? 2 : 1;
       attempts > 0 && result != 0;
       --attempts)
    {
      if (retry)
        {
          this->reopen();
        }
      retry = true;
      result = ACE_OS::flock_unlock(std::addressof (filelock_), whence, start, len);
      if (result != 0)
        {
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR,
                             ACE_TEXT ("TAO (%P|%t) - ")
                             ACE_TEXT ("Storable_FlatFileStream::flock, ")
                             ACE_TEXT ("File %C, %p\n"),
                             file_.c_str (),
                             ACE_TEXT("unlock")));
            }
          if (errno != EBADF)
            {
              break;
            }
        }
    }

#endif
  return result;
}

time_t
TAO::Storable_FlatFileStream::last_changed ()
{
  time_t mtime {};
  int result = -1;
  if (filelock_.handle_ != ACE_INVALID_HANDLE)
    {
      bool retry {};
      result = -1;
      for (int attempts = this->retry_on_ebadf_ ? 2 : 1;
           attempts > 0 && result != 0;
           --attempts)
        {
          if (retry)
            {
              this->reopen ();
            }
          retry = true;

          ACE_stat st;
          result = ACE_OS::fstat (filelock_.handle_, std::addressof (st));
          if (result == 0)
            {
              mtime = st.st_mtime;
            }
          else
            {
              if (TAO_debug_level > 0)
                {
                  TAOLIB_ERROR ((LM_ERROR,
                                 ACE_TEXT ("TAO (%P|%t) - ")
                                 ACE_TEXT ("Storable_FlatFileStream::last_changed, ")
                                 ACE_TEXT ("File %C, handle %H,  %p\n"),
                                 file_.c_str (), filelock_.handle_, ACE_TEXT ("fstat")));
                }
              if (errno != EBADF)
                {
                  break;
                }
            }
        }
    }
  else
    {
      ACE_stat st;
      result = ACE_OS::stat (file_.c_str (), std::addressof (st));
      if (result == 0)
        {
          mtime = st.st_mtime;
        }
    }
  if (result != 0)
    {
      TAOLIB_ERROR ((LM_ERROR,
                     ACE_TEXT ("TAO (%P|%t) - ")
                     ACE_TEXT ("Storable_FlatFileStream::last_changed, ")
                     ACE_TEXT ("Error getting file information for %C, handle %H, %p\n"),
                     this->file_.c_str (), filelock_.handle_, ACE_TEXT ("fstat")));
      throw Storable_Exception (this->file_);
    }

  return mtime;
}

void
TAO::Storable_FlatFileStream::rewind ()
{
  ACE_OS::rewind(this->fl_);
}

bool
TAO::Storable_FlatFileStream::flush ()
{
  return ACE_OS::fflush(this->fl_);
}

int
TAO::Storable_FlatFileStream::sync ()
{
  return ACE_OS::fsync (this->filelock_.handle_);
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator << (std::string const &str)
{
  int const n = ACE_OS::fprintf (this->fl_, ACE_SIZE_T_FORMAT_SPECIFIER_ASCII "\n%s\n", str.length (), str.c_str ());
  if (n < 0)
    {
      this->throw_on_write_error (badbit);
    }

  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator >> (std::string &str)
{
  int bufSize {};
  std::string::size_type const max_buf_len =
    (std::numeric_limits<std::string::size_type>::max) ();
  int const max_int = (std::numeric_limits<int>::max) ();
  switch (std::fscanf (fl_, "%d\n", std::addressof (bufSize)))
    {
    case 0:
      this->throw_on_read_error (badbit);
      break;
    case EOF:
      this->throw_on_read_error (eofbit);
    }

  if (bufSize < 0
      || static_cast<std::string::size_type> (bufSize) >= max_buf_len
      || bufSize == max_int)
    {
      this->throw_on_read_error (badbit);
    }
  {
    int const strSize = bufSize + 1; // Account for newline
    std::unique_ptr<char[]> const str_array = std::make_unique<char[]> (strSize);
    str_array[0] = '\0';
    if (ACE_OS::fgets (str_array.get (),
                    strSize,
                    this->fl_) == nullptr
        && bufSize != 0)
      {
        this->throw_on_read_error (badbit);
      }
    str.assign (str_array.get (), static_cast<std::string::size_type> (bufSize));
  }

  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator << (ACE_UINT32 i)
{
  int const n =
    ACE_OS::fprintf (this->fl_, ACE_UINT32_FORMAT_SPECIFIER_ASCII "\n", i);
  if (n < 0)
    {
      this->throw_on_write_error (badbit);
    }
  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator >> (ACE_UINT32 &i)
{
  Storable_State state = this->rdstate ();
  read_integer (ACE_UINT32_FORMAT_SPECIFIER_ASCII "\n", i, state, fl_);
  this->throw_on_read_error (state);

  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator << (ACE_UINT64 i)
{
  int const n =
    ACE_OS::fprintf (this->fl_, ACE_UINT64_FORMAT_SPECIFIER_ASCII "\n", i);
  if (n < 0)
    {
      this->throw_on_write_error (badbit);
    }
  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator >> (ACE_UINT64 &i)
{
  Storable_State state = this->rdstate ();
  read_integer (ACE_UINT64_FORMAT_SPECIFIER_ASCII "\n", i, state, fl_);
  this->throw_on_read_error (state);

  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator << (ACE_INT32 i)
{
  int const n =
    ACE_OS::fprintf (this->fl_, ACE_INT32_FORMAT_SPECIFIER_ASCII "\n", i);
  if (n < 0)
    {
      this->throw_on_write_error (badbit);
    }
  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator >> (ACE_INT32 &i)
{
  Storable_State state = this->rdstate ();
  read_integer (ACE_INT32_FORMAT_SPECIFIER_ASCII "\n", i, state, fl_);
  this->throw_on_read_error (state);

  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator << (ACE_INT64 i)
{
  int const n =
    ACE_OS::fprintf (this->fl_, ACE_INT64_FORMAT_SPECIFIER_ASCII "\n", i);
  if (n < 0)
    {
      this->throw_on_write_error (badbit);
    }
  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator >> (ACE_INT64 &i)
{
  Storable_State state = this->rdstate ();
  read_integer (ACE_INT64_FORMAT_SPECIFIER_ASCII "\n", i, state, fl_);
  this->throw_on_read_error (state);

  return *this;
}

TAO::Storable_Base &
TAO::Storable_FlatFileStream::operator << (TAO_OutputCDR const &cdr)
{
  unsigned int const length =
    ACE_Utils::truncate_cast<unsigned int> (cdr.total_length ());
  *this << length;
  for (ACE_Message_Block const *i = cdr.begin (); i != nullptr; i = i->cont ())
    {
      char const *bytes = i->rd_ptr ();
      size_t const len = i->length ();
      this->write (len, bytes);
    }
  return *this;
}

size_t
TAO::Storable_FlatFileStream::write (size_t size, char const *bytes)
{
  return ACE_OS::fwrite (bytes, size, 1, fl_);
}

size_t
TAO::Storable_FlatFileStream::read (size_t size, char * bytes)
{
  return ACE_OS::fread (bytes, size, 1, fl_);
}

std::string
TAO::Storable_FlatFileStream::backup_file_name ()
{
  return file_ + ".bak";
}

int
TAO::Storable_FlatFileStream::create_backup ()
{
  if (this->fl_ == nullptr)
    {
      return 0;
    }

  bool retry {};
  int result = -1;
  for (int attempts = this->retry_on_ebadf_ ? 2 : 1;
       attempts > 0 && result < 0;
       --attempts)
    {
      if (retry && this->reopen () != 0)
        {
          return -1;
        }
      retry = true;
      errno = 0;
      this->rewind();
      if (errno != 0)
        {
          if (errno == EBADF)
            {
              continue;
            }
          break;
        }
      std::string const backup_name = this->backup_file_name ();
      std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> backup (
        ACE_OS::fopen (backup_name.c_str (), "w"), &ACE_OS::fclose);
      if (!backup)
        {
          ACE_Errno_Guard const guard (errno);
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR, ACE_TEXT ("TAO: Unable to create backup %C: %p\n"),
                             backup_name.c_str (), ACE_TEXT ("fopen")));
            }
          return -1;
        }
      result = file_copy (this->fl_, backup.get ());
      int const copy_error = errno;
      int const close_result = ACE_OS::fclose (backup.release ());
      if (result != 0)
        {
          errno = copy_error;
        }
      else if (close_result != 0)
        {
          result = -1;
        }
      if (result != 0)
        {
          int const error = errno;
          ACE_Errno_Guard const guard (errno);
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR,
                             ACE_TEXT ("TAO: (%P|%t) Storable_FlatFileStream::")
                             ACE_TEXT ("create_backup Unable to create backup ")
                             ACE_TEXT ("of file %C\n"), file_.c_str ()));
            }
          if (error != EBADF)
            {
              break;
            }
        }
    }
  return result;
}

void
TAO::Storable_FlatFileStream::remove_backup ()
{
  std::string const backup_name = this->backup_file_name ();

  if (ACE_OS::access (backup_name.c_str (), F_OK) == 0)
    {
      ACE_OS::unlink (backup_name.c_str ());
    }
}

int
TAO::Storable_FlatFileStream::restore_backup ()
{
  std::string const backup_name = this->backup_file_name ();

  int result {};
  int error {};
  {
    std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> const backup (
      ACE_OS::fopen (backup_name.c_str (), "r"), &ACE_OS::fclose);
    if (!backup)
      {
        ACE_Errno_Guard const guard (errno);
        if (TAO_debug_level > 0)
          {
            TAOLIB_ERROR ((LM_ERROR, ACE_TEXT ("TAO: Unable to open backup %C: %p\n"),
                           backup_name.c_str (), ACE_TEXT ("fopen")));
          }
        return -1;
      }

    if (std::strchr (this->mode_.c_str (), 'w') == nullptr)
      {
        this->mode_ += 'w';
      }
    if (this->reopen () != 0)
      {
        return -1;
      }
    this->rewind ();
    result = file_copy (backup.get (), this->fl_);
    error = errno;
  }
  if (this->flush () != 0 && result == 0)
    {
      result = -1;
      error = errno;
    }
  this->clear ();
  if (result != 0)
    {
      errno = error;
    }
  return result;
}

void
TAO::Storable_FlatFileStream::throw_on_read_error (Storable_State state)
{
  this->setstate (state);

  if (!this->good ())
    {
      throw Storable_Read_Exception (this->rdstate (), this->file_);
    }
}

void
TAO::Storable_FlatFileStream::throw_on_write_error (Storable_State state)
{
  this->setstate (state);

  if (!this->good ())
    {
      throw Storable_Write_Exception (this->rdstate (), this->file_);
    }
}


TAO::Storable_FlatFileFactory::Storable_FlatFileFactory (std::string const &directory,
                                                        bool use_backup,
                                                        bool retry_on_ebadf)
  : Storable_Factory ()
  , directory_(directory)
  , use_backup_(use_backup)
  , retry_on_ebadf_ (retry_on_ebadf)
{
}

TAO::Storable_FlatFileFactory::Storable_FlatFileFactory (std::string const &directory,
                                                        bool use_backup)
  : Storable_Factory ()
  , directory_(directory)
  , use_backup_(use_backup)
  , retry_on_ebadf_ (Storable_Base::retry_on_ebadf_default)
{
  retry_on_ebadf_ = Storable_FlatFileFactory::is_nfs (directory);
}

bool
TAO::Storable_FlatFileFactory::is_nfs (std::string const &directory)
{
  bool ret {};
#if defined (ACE_HAS_MNTENT)
  char const *dir = directory.c_str();
  char rpath [PATH_MAX];
  if (*dir != '/')
    {
      rpath[0] = 0;
      if (ACE_OS::getcwd (rpath, PATH_MAX) == nullptr)
        {
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR,
                             ACE_TEXT ("TAO (%P|%t) Storable_FFFactory::is_nfs ")
                             ACE_TEXT ("could not get full path, %p\n"),
                             ACE_TEXT ("getcwd")));
            }
          return ret;
        }
      size_t const rootlen = std::strlen(rpath);
      if (rootlen > PATH_MAX - 2 ||
          directory.length() > PATH_MAX - rootlen - 2)
        {
          if (TAO_debug_level > 0)
            {
              TAOLIB_ERROR ((LM_ERROR,
                             ACE_TEXT ("TAO (%P|%t) Storable_FFFactory::is_nfs ")
                             ACE_TEXT ("combined root + supplied paths too long:")
                             ACE_TEXT ("%C + / + %C\n"), rpath, dir));
            }
          return ret;
        }
      char *pos = rpath + rootlen;
      *pos++ = '/';
      std::memcpy (pos, directory.c_str (), directory.length () + 1);
      dir = rpath;
    }
  size_t match {};
  size_t const dirlen = std::strlen(dir);
  char const *fname = "/etc/mtab";
  FILE *mt = ::setmntent(fname,"r");
  if (mt == nullptr)
    {
      if (TAO_debug_level > 0)
        {
          TAOLIB_ERROR ((LM_ERROR,
                         ACE_TEXT ("TAO (%P|%t) Storable_FFFactory::is_nfs ")
                         ACE_TEXT ("could not open %C, %p\n"),
                         fname, ACE_TEXT ("setmntent")));
        }
      return ret;
    }
  for (struct mntent *ent = ::getmntent (mt);
       ent != nullptr;
       ent = ::getmntent (mt))
    {
      size_t const len = std::strlen(ent->mnt_dir);

      if (len > dirlen || len < match)
        {
          continue;
        }
      if (len >= match && std::strstr (dir, ent->mnt_dir) == dir)
        {
          match = len;
          ret = (ACE_OS::strcasecmp (ent->mnt_type, "nfs") == 0);
          if (len == dirlen)
            {
              break; // exact match
            }
        }
    }
  ::endmntent (mt);
#else
  ACE_UNUSED_ARG (directory);
#endif /* ACE_HAS_MNTENT */
  return ret;
}

TAO::Storable_FlatFileFactory::~Storable_FlatFileFactory () = default;

std::string const &
TAO::Storable_FlatFileFactory::get_directory () const
{
  return directory_;
}

TAO::Storable_Base *
TAO::Storable_FlatFileFactory::create_stream (std::string const &file, char const *mode, bool )
{
  TAO::Storable_Base *stream {};
  std::string const path = this->directory_ + "/" + file;
  ACE_NEW_RETURN (stream,
                  TAO::Storable_FlatFileStream(path,
                                               mode,
                                               this->use_backup_,
                                               this->retry_on_ebadf_),
                  nullptr);
  return stream;
}

TAO_END_VERSIONED_NAMESPACE_DECL
