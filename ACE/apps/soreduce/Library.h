#ifndef _LIBRARY_H_
#define _LIBRARY_H_

// File: Library.h

// Author: Phil Mesnier

// A Library is a collection of Obj_Modules that define a single shared
// library. It is used to manipulate the list of unresolved references by
// removing those that are resolved and adding those brought in by new modules
// that are required to resolve references.  The Library is responsible
// for outputting a specialized mpc file to build the reduce footprint library.

#include "Obj_Module.h"

// FUZZ: disable check_for_streams_include
#include "ace/streams.h"

/**
 * @brief Generates MPC files for subset libraries.
 *
 * The base class generates a project for libACE_subset.so.
 */
class MPC_Generator
{
public:
  MPC_Generator (ACE_CString const& libname);
  virtual ~MPC_Generator();
  MPC_Generator (MPC_Generator const &) = delete;
  MPC_Generator (MPC_Generator &&) = delete;
  MPC_Generator &operator= (MPC_Generator const &) = delete;
  MPC_Generator &operator= (MPC_Generator &&) = delete;

  void write_prolog (ACE_CString const &);
  void write_file (ACE_CString const &);
  void write_epilog ();

protected:
  virtual void write_baseprojects ();
  virtual void write_projectinfo ();

  ofstream mpcfile_;
  ACE_CString libname_;
  ACE_CString mpcfilename_;
};

/// Generates MPC files for libraries that depend on ACE but not TAO.
class MPC_ACE_Dep_Lib : public MPC_Generator
{
public:
  MPC_ACE_Dep_Lib (ACE_CString const& libname);
  MPC_ACE_Dep_Lib (MPC_ACE_Dep_Lib const &) = delete;
  MPC_ACE_Dep_Lib (MPC_ACE_Dep_Lib &&) = delete;
  MPC_ACE_Dep_Lib &operator= (MPC_ACE_Dep_Lib const &) = delete;
  MPC_ACE_Dep_Lib &operator= (MPC_ACE_Dep_Lib &&) = delete;

protected:
  void write_baseprojects () override;
  void write_projectinfo () override;
};

/// Generates MPC files for libTAO_subset.so.
class MPC_TAO_Lib : public MPC_ACE_Dep_Lib
{
public:
  MPC_TAO_Lib (ACE_CString const& libname);
  MPC_TAO_Lib (MPC_TAO_Lib const &) = delete;
  MPC_TAO_Lib (MPC_TAO_Lib &&) = delete;
  MPC_TAO_Lib &operator= (MPC_TAO_Lib const &) = delete;
  MPC_TAO_Lib &operator= (MPC_TAO_Lib &&) = delete;

protected:
  void write_baseprojects () override;
  void write_projectinfo () override;
};

/**
 * @brief Generates MPC files for libraries that depend on TAO.
 *
 * The generated projects need special handling for libraries in the orbsvcs
 * tree.
 */
class MPC_TAO_Dep_Lib : public MPC_TAO_Lib
{
public:
  MPC_TAO_Dep_Lib (ACE_CString const& );
  MPC_TAO_Dep_Lib (MPC_TAO_Dep_Lib const &) = delete;
  MPC_TAO_Dep_Lib (MPC_TAO_Dep_Lib &&) = delete;
  MPC_TAO_Dep_Lib &operator= (MPC_TAO_Dep_Lib const &) = delete;
  MPC_TAO_Dep_Lib &operator= (MPC_TAO_Dep_Lib &&) = delete;

protected:
  void write_baseprojects () override;
  void write_projectinfo () override;
};

/**
 * @brief Models a shared library and the object modules it contains.
 *
 * It resolves undefined references by loading required modules and generates
 * an MPC project to build a reduced library.
 */
class Library
{
public:
  Library (const ACE_TCHAR *name = nullptr );
  /// Constructor is responsible for loading all of the modules related to the
  /// library
  ~Library ();
  Library (Library const &) = delete;
  Library (Library &&) = delete;
  Library &operator= (Library const &) = delete;
  Library &operator= (Library &&) = delete;

  // Resolve interates over the supplied list of undefined signatures to locate
  // modules that contain definitions. Any symbol defined in a module marked as
  // exported is simply removed from the undef list. Any symbol defined in a
  // module not yet exported removed from the undef list, the module is marked
  // as exported, and its unresolved symbols are added to the undef list.
  void resolve (Sig_List &undefs);

  // Outputs a list of files suitable for inclusion in an mpc file to produce
  // a subsetted library. If the argument is non-zero, reference countes for
  // each module are also listed.
  void write_export_list ( int );

  // set the path to find the .so files
  void set_path (const ACE_TCHAR *p );

  /// Loads the object modules from the library path.
  void load_modules();

  /// Returns the library name.
  ACE_CString const &name () const;

  // returns non-zero if the module count is > 0.
  int has_modules () const;

private:
  ACE_CString name_;
  ACE_CString path_;

  int num_modules_;
  int num_exports_;
  int num_extrefs_;

  Obj_Module **modules_;
  Sig_List exported_;
  MPC_Generator *mpcfile_;
};

#endif /* _LIBRARY_H_ */
