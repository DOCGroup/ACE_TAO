// Option manager for Event Server.

#ifndef DEVICE_OPTIONS_H
#define DEVICE_OPTIONS_H

#include "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Profile_Timer.h"

#if defined (ACE_HAS_THREADS)

/// Option manager for the event server.
class Options
{
public:
  Options ();
  ~Options () = default;
  Options (Options const &) = delete;
  Options (Options &&) = delete;
  Options &operator= (Options const &) = delete;
  Options &operator= (Options &&) = delete;
  void parse_args (int argc, ACE_TCHAR *argv[]);

  void   stop_timer ();
  void   start_timer ();

  void   thr_count (size_t count);
  size_t thr_count () const;

  void   initial_queue_length (size_t length);
  size_t initial_queue_length () const;

  void   high_water_mark (size_t size);
  size_t high_water_mark () const;

  void   low_water_mark (size_t size);
  size_t low_water_mark () const;

  void   message_size (size_t size);
  size_t message_size () const;

  void   iterations (size_t n);
  size_t iterations () const;

  void   t_flags (long flag);
  long   t_flags () const;

  void   supplier_port (ACE_TCHAR const *port);
  ACE_TCHAR const  *supplier_port () const;

  void   consumer_port (ACE_TCHAR const *port);
  ACE_TCHAR const  *consumer_port () const;

  void   supplier_file (ACE_TCHAR const *file);
  ACE_TCHAR const  *supplier_file () const;

  void   consumer_file (ACE_TCHAR const *file);
  ACE_TCHAR const  *consumer_file () const;

  bool debug () const;
  bool verbose () const;

  void   print_results ();

private:
  /// Process timer.
  ACE_Profile_Timer itimer_;
  size_t        thr_count_;             // Number of threads to spawn.
  long          t_flags_;               // Flags to thr_create().
  size_t        high_water_mark_;       // ACE_Task high water mark.
  size_t        low_water_mark_;        // ACE_Task low water mark.
  size_t        message_size_;          // Size of a message.
  size_t        initial_queue_length_ {};  // Initial number of items in the queue.
  size_t        iterations_;            // Number of iterations to run the test program.
  int           debugging_;             // Extra debugging info.
  int           verbosity_;             // Extra verbose messages.
  ACE_TCHAR const *consumer_port_;      // Port that the Consumer_Router is using.
  ACE_TCHAR const *supplier_port_;      // Port that the Supplier_Router is using.
  ACE_TCHAR const *consumer_file_;      // file that the Consumer_Router is using.
  ACE_TCHAR const *supplier_file_;      // file that the Supplier_Router is using.
};

extern Options options;

#include "Options.inl"
#endif /* ACE_HAS_THREADS */
#endif /* DEVICE_OPTIONS_H */
