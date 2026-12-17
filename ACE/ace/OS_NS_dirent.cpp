#include "ace/OS_NS_dirent.h"

#if !defined (ACE_HAS_INLINED_OSCALLS)
# include "ace/OS_NS_dirent.inl"
#endif /* ACE_HAS_INLINED_OSCALLS */

#include "ace/OS_NS_errno.h"
#include "ace/OS_NS_string.h"
#include "ace/Log_Category.h"
#include "ace/OS_NS_stdlib.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <memory>

#if defined (ACE_HAS_ALLOC_HOOKS)
# include "ace/Malloc_Base.h"
#endif /* ACE_HAS_ALLOC_HOOKS */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

#if defined (ACE_LACKS_CLOSEDIR)
void
ACE_OS::closedir_emulation (ACE_DIR *d)
{
#if defined (ACE_WIN32)
  if (d->current_handle_ != INVALID_HANDLE_VALUE)
    {
      ::FindClose (d->current_handle_);
      d->current_handle_ = INVALID_HANDLE_VALUE;
    }

  d->started_reading_ = 0;
  if (d->dirent_ != 0)
    {
      ACE_OS::free (d->dirent_->d_name);
      ACE_OS::free (d->dirent_);
    }
#else /* ACE_WIN32 */
  ACE_UNUSED_ARG (d);
#endif /* ACE_WIN32 */
}
#endif /* ACE_LACKS_CLOSEDIR */

#if defined (ACE_LACKS_OPENDIR)
ACE_DIR *
ACE_OS::opendir_emulation (ACE_TCHAR const *filename)
{
#if defined (ACE_WIN32)
#  if !defined (INVALID_FILE_ATTRIBUTES)
#    define INVALID_FILE_ATTRIBUTES 0xFFFFFFFF
#  endif

  ACE_DIR *dir {};
  ACE_TCHAR extra[3] = {0,0,0};

   // Check if filename is a directory.
   DWORD fileAttribute = ACE_TEXT_GetFileAttributes (filename);
   if (fileAttribute == INVALID_FILE_ATTRIBUTES
       || !(fileAttribute & FILE_ATTRIBUTE_DIRECTORY))
     return nullptr;

/*
  Note: the semantics of the win32 function FindFirstFile take the
  basename(filename) as a pattern to be matched within the dirname(filename).
  This is contrary to the behavior of the posix function readdir which treats
  basename(filename) as a directory to be opened and read.

  For this reason, we append a slash-star or backslash-star to the supplied
  filename so the result is that FindFirstFile will do what we need.

  According to the documentation for FindFirstFile, either a '/' or a '\' may
  be used as a directory name separator.

  Of course, it is necessary to ensure that this is only done if the trailing
  filespec is not already there.

  Phil Mesnier
*/

  size_t const lastchar = ACE_OS::strlen (filename);
  if (lastchar > 0)
    {
      if (filename[lastchar-1] != '*')
        {
          if (filename[lastchar-1] != '/' && filename[lastchar-1] != '\\')
            {
              ACE_OS::strcpy (extra, ACE_TEXT ("/*"));
            }
          else
            {
              ACE_OS::strcpy (extra, ACE_TEXT ("*"));
            }
        }
    }

  ACE_NEW_RETURN (dir, ACE_DIR, nullptr);
  std::unique_ptr<ACE_DIR> dir_owner (dir);
  ACE_NEW_RETURN (dir->directory_name_,
                  ACE_TCHAR[lastchar + ACE_OS::strlen (extra) + 1],
                  nullptr);
  ACE_OS::strcpy (dir->directory_name_, filename);
  if (extra[0])
    {
      ACE_OS::strcat (dir->directory_name_, extra);
    }
  dir->current_handle_ = INVALID_HANDLE_VALUE;
  dir->started_reading_ = 0;
  dir->dirent_ = nullptr;
  return dir_owner.release ();
#else /* WIN32 */
  ACE_UNUSED_ARG (filename);
  ACE_NOTSUP_RETURN (nullptr);
#endif /* WIN32 */
}
#endif /* ACE_LACKS_CLOSEDIR */

#if defined (ACE_LACKS_READDIR)
struct ACE_DIRENT *
ACE_OS::readdir_emulation (ACE_DIR *d)
{
#if defined (ACE_WIN32)
  if (d->dirent_ != 0)
    {
      ACE_OS::free (d->dirent_->d_name);
      ACE_OS::free (d->dirent_);
      d->dirent_ = 0;
    }

  if (!d->started_reading_)
    {
      d->current_handle_ = ACE_TEXT_FindFirstFile (d->directory_name_,
                                                   &d->fdata_);
      d->started_reading_ = 1;
    }
  else
    {
      int const retval = ACE_TEXT_FindNextFile (d->current_handle_, &d->fdata_);
      if (retval == 0)
        {
          // Make sure to close the handle explicitly to avoid a leak!
          ::FindClose (d->current_handle_);
          d->current_handle_ = INVALID_HANDLE_VALUE;
        }
    }

  if (d->current_handle_ != INVALID_HANDLE_VALUE)
    {
      d->dirent_ = (ACE_DIRENT *)
        ACE_OS::malloc (sizeof (ACE_DIRENT));

      if (d->dirent_ != 0)
        {
          d->dirent_->d_name = (ACE_TCHAR*)
            ACE_OS::malloc ((ACE_OS::strlen (d->fdata_.cFileName) + 1)
                            * sizeof (ACE_TCHAR));
          if (d->dirent_->d_name == nullptr)
            {
              ACE_OS::free (d->dirent_);
              d->dirent_ = nullptr;
              return nullptr;
            }
          ACE_OS::strcpy (d->dirent_->d_name, d->fdata_.cFileName);
          d->dirent_->d_reclen = sizeof (ACE_DIRENT);
        }

      return d->dirent_;
    }
  else
    {
      return 0;
    }
#else /* ACE_WIN32 */
  ACE_UNUSED_ARG (d);
  ACE_NOTSUP_RETURN (0);
#endif /* ACE_WIN32 */
}
#endif /* ACE_LACKS_READDIR */

#if !defined (ACE_HAS_SCANDIR)
namespace
{
  struct Dirent_Less
  {
    ACE_SCANDIR_COMPARATOR compare;

    bool operator() (ACE_DIRENT const *left, ACE_DIRENT const *right) const
    {
      return this->compare (&left, &right) < 0;
    }
  };
}

int
ACE_OS::scandir_emulation (ACE_TCHAR const *dirname,
                           ACE_DIRENT **namelist[],
                           ACE_SCANDIR_SELECTOR selector,
                           ACE_SCANDIR_COMPARATOR comparator)
{
  if (namelist == nullptr)
    {
      errno = EINVAL;
      return -1;
    }

  ACE_DIR *const dirp = ACE_OS::opendir (dirname);

  if (dirp == nullptr)
    {
      return -1;
    }
  ACE_DIRENT **vector {};
  int arena_size = 0;
  int nfiles = 0;
  bool failed {};

  for (ACE_DIRENT *dp = ACE_OS::readdir (dirp);
       dp != nullptr;
       dp = ACE_OS::readdir (dirp))
    {
      if (selector && (*selector)(dp) == 0)
        {
          continue;
        }

      // If we get here, we have a dirent that the user likes.
      if (nfiles == arena_size)
        {
          ACE_DIRENT **newv {};
          int new_arena_size;
          if (arena_size == 0)
            {
              new_arena_size = 10;
            }
          else
            {
              new_arena_size = arena_size * 2;
            }

#if defined (ACE_HAS_ALLOC_HOOKS)
          newv = static_cast<ACE_DIRENT **> (
            ACE_Allocator::instance ()->malloc (
              new_arena_size * sizeof (ACE_DIRENT *)));
          if (newv && vector)
            {
              std::copy_n (vector, arena_size, newv);
              ACE_Allocator::instance ()->free (vector);
            }
#else
          newv = static_cast<ACE_DIRENT **> (
            ACE_OS::realloc (vector, new_arena_size * sizeof (ACE_DIRENT *)));
#endif /* ACE_HAS_ALLOC_HOOKS */

          arena_size = new_arena_size;

          if (newv == nullptr)
            {
              failed = true;
              break;
            }
          vector = newv;
        }

      size_t const name_size = (ACE_OS::strlen (dp->d_name) + 1) * sizeof (dp->d_name[0]);
#if defined (ACE_LACKS_STRUCT_DIR)
      size_t const dsize = sizeof (ACE_DIRENT);
#else
      size_t const copy_size = offsetof (ACE_DIRENT, d_name) + name_size;
      size_t const dsize = (std::max) (sizeof (ACE_DIRENT), copy_size);
#endif
#if defined (ACE_HAS_ALLOC_HOOKS)
      ACE_DIRENT *const newdp = static_cast<ACE_DIRENT *> (ACE_Allocator::instance ()->malloc (dsize));
#else
      ACE_DIRENT *const newdp = static_cast<ACE_DIRENT *> (ACE_OS::malloc (dsize));
#endif

      if (newdp == nullptr)
        {
          failed = true;
          break;
        }

#if defined (ACE_LACKS_STRUCT_DIR)
#if defined (ACE_HAS_ALLOC_HOOKS)
      newdp->d_name = static_cast<ACE_TCHAR *> (
        ACE_Allocator::instance ()->malloc (name_size));
#else
      newdp->d_name = static_cast<ACE_TCHAR *> (
        ACE_OS::malloc (name_size));
#endif /* ACE_HAS_ALLOC_HOOKS */

      if (newdp->d_name == nullptr)
        {
          failed = true;
#if defined (ACE_HAS_ALLOC_HOOKS)
          ACE_Allocator::instance()->free (newdp);
#else
          ACE_OS::free (newdp);
#endif /* ACE_HAS_ALLOC_HOOKS */
          break;
        }

      // This layout stores the name separately from the directory entry.
      newdp->d_ino = dp->d_ino;
      newdp->d_off = dp->d_off;
      newdp->d_reclen = dp->d_reclen;
      std::memcpy (newdp->d_name, dp->d_name, name_size);
#else
      std::memcpy (newdp, dp, copy_size);
#endif /* ACE_LACKS_STRUCT_DIR */
      vector[nfiles++] = newdp;
    }

  if (failed)
    {
      ACE_OS::closedir (dirp);
      while (vector && nfiles-- > 0)
        {
#if defined (ACE_LACKS_STRUCT_DIR)
#if defined (ACE_HAS_ALLOC_HOOKS)
          ACE_Allocator::instance()->free (vector[nfiles]->d_name);
#else
          ACE_OS::free (vector[nfiles]->d_name);
#endif /* ACE_HAS_ALLOC_HOOKS */
#endif /* ACE_LACKS_STRUCT_DIR */
#if defined (ACE_HAS_ALLOC_HOOKS)
          ACE_Allocator::instance()->free (vector[nfiles]);
#else
          ACE_OS::free (vector[nfiles]);
#endif /* ACE_HAS_ALLOC_HOOKS */
        }
#if defined (ACE_HAS_ALLOC_HOOKS)
      ACE_Allocator::instance()->free (vector);
#else
      ACE_OS::free (vector);
#endif /* ACE_HAS_ALLOC_HOOKS */
      return -1;
    }

  ACE_OS::closedir (dirp);

  *namelist = vector;

  if (comparator && nfiles > 1)
    {
      std::sort (vector, vector + nfiles, Dirent_Less {comparator});
    }

  return nfiles;
}
#endif /* !ACE_HAS_SCANDIR */

ACE_END_VERSIONED_NAMESPACE_DECL
