#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_unistd.h"
#include "ace/OS_Errno.h"
#include <cstdio>
#include <memory>
#include "ace/OS_NS_pwd.h"
#include "ace/OS_NS_string.h"
#include "ace/OS_NS_ctype.h"
#include "File_Manager.h"

File_Manager::File_Manager () = default;

// Either opens the friends file (if FILENAME is not a NULL pointer)
// or opens up the password file.  In either case, the number of
// entries in the file are returned, i.e., number of friends...

int
File_Manager::open_file (char const *filename)
{
  return filename == nullptr
    ? this->open_passwd_file ()
    : this->open_friends_file (filename);
}

// Returns the next LOGIN_NAME and REAL_NAME from the file.

void
File_Manager::get_login_and_real_name (char const *&login_name, char const *&real_name)
{
  char *buf_ptr = this->current_ptr;

  login_name = buf_ptr;

  // Skip to the end of the login name.

  while (ACE_OS::ace_isalnum (*buf_ptr))
    {
      buf_ptr++;
    }

  *buf_ptr++ = '\0';

  // Now skip over white space to *start* of real name!

  while (ACE_OS::ace_isspace (*buf_ptr) || *buf_ptr == '\0')
    {
      buf_ptr++;
    }

  real_name = buf_ptr;

  while (*buf_ptr++ != '\n')
    continue;

  // Clear the trailing blanks and junk.

  for (char *tmp_ptr = buf_ptr - 1;
       ACE_OS::ace_isspace (*tmp_ptr);
       tmp_ptr--)
    *tmp_ptr = '\0';

  // Skip over consecutive blank lines.

  while (*buf_ptr == '\n')
    {
      buf_ptr++;
    }

  this->current_ptr = buf_ptr;
}

// Open up the yp passwd file and slurp all the users in!

int
File_Manager::open_passwd_file ()
{
  char filename[] = "passwd-XXXXXX";
  ACE_HANDLE const handle = ACE_OS::mkstemp (filename);
  if (handle == ACE_INVALID_HANDLE)
    {
      return -1;
    }

  {
    std::unique_ptr<FILE, decltype (&ACE_OS::fclose)> passwd_file (ACE_OS::fdopen (handle, "w"), &ACE_OS::fclose);

    if (!passwd_file)
      {
        ACE_Errno_Guard const guard (errno);
        ACE_OS::close (handle);
        ACE_OS::unlink (filename);
        return -1;
      }

    passwd *pwent;

    for (ACE_OS::setpwent ();
         (pwent = ACE_OS::getpwent ()) != nullptr; )
      if (*pwent->pw_gecos != '\0')
        {
          char *cp = ACE_OS::strchr (pwent->pw_gecos, ',');

          if (cp != nullptr)
          {
            *cp = '\0';
          }

          ACE_OS::fprintf (passwd_file.get (),
                           "%-8.8s %s\n",
                           pwent->pw_name,
                           pwent->pw_gecos);
          this->number_of_friends++;
        }

    ACE_OS::endpwent ();
    bool const write_error = std::ferror (passwd_file.get ()) != 0;
    int const close_result = ACE_OS::fclose (passwd_file.release ());
    if (write_error || close_result != 0)
      {
        ACE_Errno_Guard const guard (errno);
        ACE_OS::unlink (filename);
        return -1;
      }
  }

  int const map_result = this->mmap_.map (filename);
  {
    ACE_Errno_Guard const guard (errno);
    ACE_OS::unlink (filename);
  }
  if (map_result == -1)
    {
      return -1;
    }

  this->buffer_ptr = static_cast<char *> (this->mmap_.addr ());

  this->buffer_size = this->mmap_.size ();
  this->current_ptr = this->buffer_ptr;
  return this->number_of_friends;
}

// This function opens up FILENAME and memory maps it in our address
// space.

int
File_Manager::open_friends_file (char const *filename)
{
  char directory[MAXPATHLEN];
  char const *pathname = directory;

  // See if we've got a filename or a pathname (i.e., directory/filename).

  if (ACE_OS::strrchr (filename, '/') != 0)
    // We've got a complete pathname.
    pathname = filename;
  else
    {
      directory[0] = '\0';

      char const * const home = ACE_OS::getenv ("HOME");
      if (home != nullptr)
        {
          ACE_OS::strcat (directory, home);
          ACE_OS::strcat (directory, "/");
        }
      ACE_OS::strcat (directory, filename);
    }

  // Do the mmap'ing.

  if (this->mmap_.map (pathname) == -1)
  {
    return -1;
  }

  this->buffer_ptr = static_cast<char *> (this->mmap_.addr ());

  this->buffer_size = this->mmap_.size ();
  this->current_ptr = this->buffer_ptr;

  // Determine how many friends there are by counting the newlines.

  for (char *cp = this->buffer_ptr + this->buffer_size;
       cp > this->buffer_ptr
       ;)
    if (*--cp == '\n')
      {
        this->number_of_friends++;

          // Skip consecutive newlines.
        while (cp[-1] == '\n')
          {
            --cp;
          }
      }

  return this->number_of_friends;
}

ACE_SINGLETON_TEMPLATE_INSTANTIATE(ACE_Singleton, File_Manager, ACE_Null_Mutex);

