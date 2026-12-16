#include "ace/Pipe.h"
#include "ace/SOCK_Acceptor.h"
#include "ace/SOCK_Connector.h"
#include "ace/Log_Category.h"
#include "ace/OS_NS_stdio.h"
#include "ace/OS_NS_sys_socket.h"
#include "ace/Malloc_Base.h"
#include "ace/OS_Errno.h"
#include <memory>
#include <limits>

#if defined (ACE_HAS_STREAM_PIPES) || defined (__QNX__)
#  include "ace/OS_NS_unistd.h"
#endif  // ACE_HAS_STREAM_PIPES || __QNX__

#if defined (ACE_LACKS_LISTEN) && defined (ACE_LACKS_SOCKETPAIR) \
  && !defined (ACE_HAS_STREAM_PIPES)
#  include "ace/OS_NS_time.h"
#  include "ace/os_include/sys/os_un.h"
#endif

#include "ace/os_include/netinet/os_tcp.h"

#if !defined (__ACE_INLINE__)
#include "ace/Pipe.inl"
#endif /* __ACE_INLINE__ */

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

void
ACE_Pipe::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Pipe::dump");
  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("handles_[0] = %H"),
                 this->handles_[0]));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("\nhandles_[1] = %H\n"),
                 this->handles_[1]));
  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

int
ACE_Pipe::open (int buffer_size)
{
  ACE_TRACE ("ACE_Pipe::open");

#if defined (ACE_LACKS_LISTEN) && defined (ACE_LACKS_SOCKETPAIR) \
  && !defined (ACE_HAS_STREAM_PIPES)
  ACE_UNUSED_ARG (buffer_size);

  this->handles_[0] = ACE_OS::socket (AF_LOCAL, SOCK_DGRAM, 0);
  if (this->handles_[0] == -1)
    {
      return -1;
    }

  sockaddr_un addr = {
#if defined(ACE_VXWORKS) || defined(__APPLE__)
    sizeof (sockaddr_un),
#endif
    AF_LOCAL, {}};
  unsigned seed = static_cast<unsigned> (ACE_OS::time ());
  ACE_OS::snprintf (addr.sun_path, sizeof addr.sun_path, "/tmp/ACE-Pipe-%d-%p",
                    ACE_OS::rand_r (&seed), this);

  if (ACE_OS::bind (this->handles_[0],
                    reinterpret_cast<sockaddr *> (&addr),
                    sizeof addr) == -1)
    {
      this->close ();
      return -1;
    }

  this->handles_[1] = ACE_OS::socket (AF_LOCAL, SOCK_DGRAM, 0);
  if (this->handles_[1] == -1 ||
      ACE_OS::connect (this->handles_[1],
                       reinterpret_cast<sockaddr *> (&addr),
                       sizeof addr) == -1)
    {
      ACE_OS::unlink (addr.sun_path);
      this->close ();
      return -1;
    }

  ACE_OS::unlink (addr.sun_path);

#elif defined (ACE_LACKS_SOCKETPAIR)
  ACE_INET_Addr my_addr;
  ACE_SOCK_Acceptor acceptor;
  ACE_SOCK_Connector connector;
  ACE_SOCK_Stream reader;
  ACE_SOCK_Stream writer;
  int result = 0;
# if defined (ACE_WIN32)
  ACE_INET_Addr local_any  (static_cast<u_short> (0), ACE_LOCALHOST);
# else
  ACE_Addr local_any = ACE_Addr::sap_any;
# endif /* ACE_WIN32 */

  // Bind listener to any port and then find out what the port was.
  if (acceptor.open (local_any) == -1 || acceptor.get_local_addr (my_addr) == -1)
    {
      result = -1;
    }
  else
    {
      ACE_INET_Addr sv_addr;
      if (sv_addr.set (my_addr.get_port_number (), ACE_LOCALHOST) == -1)
        {
          result = -1;
        }
      // Establish a connection within the same process.
      else if (connector.connect (writer, sv_addr) == -1)
        {
          result = -1;
        }
      else if (acceptor.accept (reader) == -1)
        {
          writer.close ();
          result = -1;
        }
    }

  // Close down the acceptor endpoint since we don't need it anymore.
  acceptor.close ();
  if (result == -1)
    {
      return -1;
    }

  this->handles_[0] = reader.get_handle ();
  this->handles_[1] = writer.get_handle ();

# if !defined (ACE_LACKS_TCP_NODELAY)
  int one = 1;

  // Make sure that the TCP stack doesn't try to buffer small writes.
  // Since this communication is purely local to the host it doesn't
  // affect network performance.

  if (writer.set_option (ACE_IPPROTO_TCP,
                         TCP_NODELAY,
                         &one,
                         sizeof one) == -1)
    {
      this->close ();
      return -1;
    }
# endif /* ! ACE_LACKS_TCP_NODELAY */

# if defined (ACE_LACKS_SO_RCVBUF) && defined (ACE_LACKS_SO_SNDBUF)
    ACE_UNUSED_ARG (buffer_size);
# endif
# if !defined (ACE_LACKS_SO_RCVBUF)
  if (reader.set_option (SOL_SOCKET,
                         SO_RCVBUF,
                         reinterpret_cast <void *> (&buffer_size),
                         sizeof (buffer_size)) == -1
      && errno != ENOTSUP)
    {
      this->close ();
      return -1;
    }
# endif /* !ACE_LACKS_SO_RCVBUF */
# if !defined (ACE_LACKS_SO_SNDBUF)
  if (writer.set_option (SOL_SOCKET,
                         SO_SNDBUF,
                         reinterpret_cast <void *> (&buffer_size),
                         sizeof (buffer_size)) == -1
           && errno != ENOTSUP)
    {
      this->close ();
      return -1;
    }
# endif /* !ACE_LACKS_SO_SNDBUF */

#elif defined (ACE_HAS_STREAM_PIPES) || defined (__QNX__)
  ACE_UNUSED_ARG (buffer_size);
  if (ACE_OS::pipe (this->handles_) == -1)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                            ACE_TEXT ("%p\n"),
                            ACE_TEXT ("pipe")),
                           -1);
    }

# if !defined(__QNX__)
  int arg = RMSGN;

  // Enable "msg no discard" mode, which ensures that record
  // boundaries are maintained when messages are sent and received.
  if (ACE_OS::ioctl (this->handles_[0],
                     I_SRDOPT,
                     (void *) arg) == -1
      || ACE_OS::ioctl (this->handles_[1],
                        I_SRDOPT,
                        (void *) arg) == -1)
    {
      this->close ();
      ACELIB_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("%p\n"),
                         ACE_TEXT ("ioctl")), -1);
    }
# endif /* __QNX__ */

#else  /* ! ACE_LACKS_SOCKETPAIR && ! ACE_HAS_STREAM_PIPES */
  if (ACE_OS::socketpair (AF_UNIX,
                          SOCK_STREAM,
                          0,
                          this->handles_) == -1)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                           ACE_TEXT ("%p\n"),
                           ACE_TEXT ("socketpair")),
                          -1);
    }
# if defined (ACE_LACKS_SO_SNDBUF) && defined (ACE_LACKS_SO_RCVBUF)
  ACE_UNUSED_ARG (buffer_size);
# endif
# if !defined (ACE_LACKS_SO_RCVBUF)
  if (ACE_OS::setsockopt (this->handles_[0],
                          SOL_SOCKET,
                          SO_RCVBUF,
                          reinterpret_cast <char const *> (&buffer_size),
                          sizeof (buffer_size)) == -1
      && errno != ENOTSUP)
    {
      this->close ();
      return -1;
    }
# endif
# if !defined (ACE_LACKS_SO_SNDBUF)
  if (ACE_OS::setsockopt (this->handles_[1],
                          SOL_SOCKET,
                          SO_SNDBUF,
                          reinterpret_cast <char const *> (&buffer_size),
                          sizeof (buffer_size)) == -1
      && errno != ENOTSUP)
    {
      this->close ();
      return -1;
    }
# endif /* ! ACE_LACKS_SO_SNDBUF */
#endif  /* ! ACE_LACKS_SOCKETPAIR && ! ACE_HAS_STREAM_PIPES */
  // Point both the read and write HANDLES to the appropriate socket
  // HANDLEs.

  return 0;
}

int
ACE_Pipe::open (ACE_HANDLE handles[2])
{
  ACE_TRACE ("ACE_Pipe::open");

  if (this->open () == -1)
    {
      return -1;
    }
  else
    {
      handles[0] = this->handles_[0];
      handles[1] = this->handles_[1];
      return 0;
    }
}

ACE_Pipe::ACE_Pipe ()
{
  ACE_TRACE ("ACE_Pipe::ACE_Pipe");
}

ACE_Pipe::ACE_Pipe (ACE_HANDLE handles[2])
{
  ACE_TRACE ("ACE_Pipe::ACE_Pipe");

  if (this->open (handles) == -1)
    {
      ACELIB_ERROR ((LM_ERROR,
                     ACE_TEXT ("ACE_Pipe::ACE_Pipe")));
    }
}

ACE_Pipe::ACE_Pipe (ACE_HANDLE read,
                    ACE_HANDLE write)
  : handles_ {read, write}
{
  ACE_TRACE ("ACE_Pipe::ACE_Pipe");
}

int
ACE_Pipe::close ()
{
  ACE_TRACE ("ACE_Pipe::close");

  int result = this->close_read ();
  result |= this->close_write ();
  return result;
}

int
ACE_Pipe::close_read ()
{
  return this->close_handle (0);
}

int ACE_Pipe::close_write ()
{
  return this->close_handle (1);
}

#if !defined (ACE_LACKS_VA_FUNCTIONS)
namespace
{
#if defined (ACE_HAS_ALLOC_HOOKS)
  struct Buffer_Deleter
  {
    ACE_Allocator *allocator {};

    void operator() (iovec *p) const
    {
      ACE_Errno_Guard const guard (errno);
      this->allocator->free (p);
    }
  };
#endif

  ssize_t transfer_buffers (ACE_Pipe const &pipe, size_t n, va_list args, bool send)
  {
    size_t const count = n / 2;
    if (count > static_cast<size_t> ((std::numeric_limits<int>::max) ())
        || count > (std::numeric_limits<size_t>::max) () / sizeof (iovec))
      {
        errno = EINVAL;
        return -1;
      }

    // Keep common small transfers on the stack.
    iovec local[16];
    iovec *buffers = local;
#if defined (ACE_HAS_ALLOC_HOOKS)
    std::unique_ptr<iovec[], Buffer_Deleter> storage;
#else
    std::unique_ptr<iovec[]> storage;
#endif
    if (count > sizeof local / sizeof local[0])
      {
#if defined (ACE_HAS_ALLOC_HOOKS)
        ACE_Allocator *const allocator = ACE_Allocator::instance ();
        storage.get_deleter ().allocator = allocator;
        storage.reset (static_cast<iovec *> (allocator->malloc (count * sizeof (iovec))));
#else
        storage.reset (new (std::nothrow) iovec[count]);
#endif
        buffers = storage.get ();
        if (buffers == nullptr)
          {
            errno = ENOMEM;
            return -1;
          }
      }

    for (size_t i = 0; i < count; ++i)
      {
        buffers[i].iov_base = va_arg (args, char *);
        buffers[i].iov_len = va_arg (args, int);
      }

    int const iovcnt = static_cast<int> (count);
    return send ? pipe.sendv (buffers, iovcnt) : pipe.recv (buffers, iovcnt);
  }
}

ssize_t
ACE_Pipe::send (size_t n, ...) const
{
  ACE_TRACE ("ACE_Pipe::send");
  va_list args;
  va_start (args, n);
  ssize_t const result = transfer_buffers (*this, n, args, true);
  va_end (args);
  return result;
}

ssize_t
ACE_Pipe::recv (size_t n, ...) const
{
  ACE_TRACE ("ACE_Pipe::recv");
  va_list args;
  va_start (args, n);
  ssize_t const result = transfer_buffers (*this, n, args, false);
  va_end (args);
  return result;
}
#endif /* !ACE_LACKS_VA_FUNCTIONS */

ACE_END_VERSIONED_NAMESPACE_DECL
