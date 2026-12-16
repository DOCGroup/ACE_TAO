// File: SO_Group.h

// Author: Phil Mesnier

#ifndef _SO_GROUP_H_
#define _SO_GROUP_H_

#include "Library.h"

/**
 * @brief Holds information used to reduce libraries shared by applications.
 */
class SO_Group
{
public:
  SO_Group ();
  ~SO_Group ();

  SO_Group (SO_Group const &) = delete;
  SO_Group (SO_Group &&) = delete;
  SO_Group &operator= (SO_Group const &) = delete;
  SO_Group &operator= (SO_Group &&) = delete;

  // For each executable named, run ldd to get the dependances list, For each
  // library listed, see if there is a path to .shobj and add to the list of
  // libraries if found. Finally, add the undefined symbols from the executable
  // to the undefs collection.
  void add_executable(char const * );

  /// Resolves references across the executable's libraries.
  void analize ();

  /// Writes the reduced library project files.
  void write_results ();

  /// Loads object modules for the group's libraries.
  void load_modules ();

  void list_libs();

private:
  Obj_Module undef_wrapper_;
  Sig_List &undefs_;
  Library **libs_;
  int max_libs_;
  int num_libs_;
};

#endif //_SO_GROUP_H_
