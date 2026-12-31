#ifndef OPTIONS_H
#define OPTIONS_H

#include "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Profile_Timer.h"

/**
 * @class Options
 * @brief Singleton storing Event Server configuration and run statistics.
 */
class Options
{
public:
  Options (Options const &) = delete;
  Options (Options &&) = delete;
  Options &operator= (Options const &) = delete;
  Options &operator= (Options &&) = delete;
  static Options *instance ();
  // Singleton access point.

  /// Parse command-line arguments and set the options.
  void parse_args (int argc, ACE_TCHAR *argv[]);

  // = Timer management.
  void stop_timer ();
  void start_timer ();

  // = Set/get the number of threads.
  void thr_count (size_t count);
  size_t thr_count () const;

  void initial_queue_length (size_t length);
  size_t initial_queue_length () const;

  void high_water_mark (size_t size);
  size_t high_water_mark () const;

  void low_water_mark (size_t size);
  size_t low_water_mark () const;

  void message_size (size_t size);
  size_t message_size () const;

  void iterations (size_t n);
  size_t iterations () const;

  void t_flags (long flag);
  long t_flags () const;

  void supplier_port (u_short port);
  u_short supplier_port () const;

  void consumer_port (u_short port);
  u_short consumer_port () const;

  /// Return true when debugging is enabled.
  bool debug () const;

  /// Return true when verbose output is enabled.
  bool verbose () const;

  /// Print the run results to standard error.
  void print_results ();

private:
  // = Ensure we're a Singleton.
  Options ();
  ~Options () = default;

  /// Time the process.
  ACE_Profile_Timer itimer_;

  size_t thr_count_;
  // Number of threads to spawn.

  /// Flags to @c thr_create.
  long t_flags_ {};

  size_t high_water_mark_;
  // ACE_Task high water mark.

  size_t low_water_mark_;
  // ACE_Task low water mark.

  size_t message_size_;
  // Size of a message.

  /// Initial number of items in the queue.
  size_t initial_queue_length_ {};
  // Initial number of items in the queue.

  size_t iterations_;
  // Number of iterations to run the test program.

  int debugging_;
  // Extra debugging info.

  int verbosity_;
  // Extra verbose messages.

  u_short consumer_port_;
  // Port that the Consumer_Router is using.

  u_short supplier_port_;
  // Port that the Supplier_Router is using.

  static Options *instance_;
  // Static Singleton.
};

#include "Options.inl"
#endif /* OPTIONS_H */
