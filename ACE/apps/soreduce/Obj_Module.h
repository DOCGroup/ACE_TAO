// File: Obj_Module.h

// Author: Phil Mesnier

#ifndef _OBJ_MODULE_H_
#define _OBJ_MODULE_H_

#include "Sig_List.h"

ACE_BEGIN_VERSIONED_NAMESPACE_DECL
class ACE_Message_Block;
ACE_END_VERSIONED_NAMESPACE_DECL

/**
 * @brief Stores the symbols imported and exported by one object module.
 *
 * Modules with external references are included in the reduced library.
 */
class Obj_Module {
public:
  Obj_Module &operator= (Obj_Module const &) = delete;
  Obj_Module &operator= (Obj_Module &&) = delete;
  Obj_Module ( ACE_CString const &, int = 500);

  /// Returns the signatures defined in this module.
  Sig_List & exports();

  /// Returns the signatures used by this module but not defined within it.
  Sig_List & imports();

  // Returns the name of the object module.
  ACE_CString const &name () const;

  // Add_source invokes GNU nm on the supplied file and parses the output to
  // build the list of imported and exported signatures.  When replacing GNU
  // nm to use a different tool, this method must be modified.  In the future
  // this could be a virtual to allow for specialization based on toolset.
  void add_source (char const *, bool = false);

  // Get the number of external references to this object module. At the end
  // of processing, if the number of external references is 0, the module is
  // not included in the final library.
  int extref () const;

  /// Adds an external reference to this module.
  void add_extref ();

  // remove an exterenal reference. Currently, this function is not used.
  void remove_extref();

private:
  void populate_sig_list (Sig_List &, int ,  ACE_Message_Block *);
  int read_line (ACE_HANDLE src, ACE_Message_Block **buf);

  ACE_CString name_;
  Sig_List imports_;
  Sig_List exports_;
  int extrefs_;
};

#endif /* _OBJ_MODULE_H_ */
