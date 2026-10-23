/*

COPYRIGHT

Copyright 1992, 1993, 1994 Sun Microsystems, Inc.  Printed in the United
States of America.  All Rights Reserved.

This product is protected by copyright and distributed under the following
license restricting its use.

The Interface Definition Language Compiler Front End (CFE) is made
available for your use provided that you include this license and copyright
notice on all media and documentation and the software program in which
this product is incorporated in whole or part. You may copy and extend
functionality (but may not remove functionality) of the Interface
Definition Language CFE without charge, but you are not authorized to
license or distribute it to anyone else except as part of a product or
program developed by you or with the express written consent of Sun
Microsystems, Inc. ("Sun").

The names of Sun Microsystems, Inc. and any of its subsidiaries or
affiliates may not be used in advertising or publicity pertaining to
distribution of Interface Definition Language CFE as permitted herein.

This license is effective until terminated by Sun for failure to comply
with this license.  Upon termination, you shall destroy or return all code
and documentation for the Interface Definition Language CFE.

INTERFACE DEFINITION LANGUAGE CFE IS PROVIDED AS IS WITH NO WARRANTIES OF
ANY KIND INCLUDING THE WARRANTIES OF DESIGN, MERCHANTIBILITY AND FITNESS
FOR A PARTICULAR PURPOSE, NONINFRINGEMENT, OR ARISING FROM A COURSE OF
DEALING, USAGE OR TRADE PRACTICE.

INTERFACE DEFINITION LANGUAGE CFE IS PROVIDED WITH NO SUPPORT AND WITHOUT
ANY OBLIGATION ON THE PART OF Sun OR ANY OF ITS SUBSIDIARIES OR AFFILIATES
TO ASSIST IN ITS USE, CORRECTION, MODIFICATION OR ENHANCEMENT.

SUN OR ANY OF ITS SUBSIDIARIES OR AFFILIATES SHALL HAVE NO LIABILITY WITH
RESPECT TO THE INFRINGEMENT OF COPYRIGHTS, TRADE SECRETS OR ANY PATENTS BY
INTERFACE DEFINITION LANGUAGE CFE OR ANY PART THEREOF.

IN NO EVENT WILL SUN OR ANY OF ITS SUBSIDIARIES OR AFFILIATES BE LIABLE FOR
ANY LOST REVENUE OR PROFITS OR OTHER SPECIAL, INDIRECT AND CONSEQUENTIAL
DAMAGES, EVEN IF SUN HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

Use, duplication, or disclosure by the government is subject to
restrictions as set forth in subparagraph (c)(1)(ii) of the Rights in
Technical Data and Computer Software clause at DFARS 252.227-7013 and FAR
52.227-19.

Sun, Sun Microsystems and the Sun logo are trademarks or registered
trademarks of Sun Microsystems, Inc.

SunSoft, Inc.
2550 Garcia Avenue
Mountain View, California  94043

NOTE:

SunOS, SunSoft, Sun, Solaris, Sun Microsystems or the Sun logo are
trademarks or registered trademarks of Sun Microsystems, Inc.

*/

#ifndef _AST_TYPE_AST_TYPE_HH
#define _AST_TYPE_AST_TYPE_HH

#include "ast_decl.h"

#include <string>
#include <vector>

// Class for all IDL types
//
// This is useful wherever any IDL type defining construct can appear
// such as the base type for a typedef or array.
class TAO_IDL_FE_Export AST_Type : public virtual AST_Decl
{
public:
  AST_Type () = delete;
  AST_Type (AST_Type const &) = delete;
  AST_Type (AST_Type &&) = delete;
  AST_Type &operator= (AST_Type const &) = delete;
  AST_Type &operator= (AST_Type &&) = delete;
  /// Indicates if we are fixed size or variable. Most useful for structs,
  /// unions, and arrays.
  enum SIZE_TYPE
  {
    SIZE_UNKNOWN,
    FIXED,
    VARIABLE
  };

  AST_Type (AST_Decl::NodeType nt,
            UTL_ScopedName *n);
  ~AST_Type () override;

  /// Determine if we are involved in some kind of limited recursion.
  /// Most types cannot be involved except structs and unions.
  /// The head element of the list the possibly recursed type we are checking for.
  /// If the list is empty, we are trying to determine this for ourselves.
  virtual bool in_recursion (std::vector<AST_Type *> &list);

  /// Set the size type.
  virtual void size_type (SIZE_TYPE);

  /// Return our size type.
  virtual SIZE_TYPE size_type ();

  // Accessors/mutators for the private members.

  // Accessor for protected member.
  bool has_constructor () const;

  // Mutator for protected member.
  void has_constructor (bool value);

  bool ifr_added () const;
  void ifr_added (bool val);

  bool ifr_fwd_added () const;
  void ifr_fwd_added (bool val);

  // Type name of a node used when generating declarations.
  std::string nested_type_name (AST_Decl *d,
                                std::string const& suffix = {},
                                std::string const& prefix = {}) const;

  // Utility function to make sure we are using the unaliased type.
  AST_Type *unaliased_type ();
  AST_Type const *unaliased_type () const;

  // Recursively called on valuetype to check for legal use as
  // a primary key. Overridden for valuetype, struct, sequence,
  // union, array, typedef, and interface.
  virtual bool legal_for_primary_key () const;

  int ast_accept (ast_visitor *visitor) override;

  void destroy () override;

protected:
  enum class Recursion_State
  {
    unknown,
    not_recursive,
    recursive
  };

  /// Determine our size type and set it if it is unknown.
  virtual int compute_size_type ();

  // Type name of a node used when generating declarations.
  std::string nested_name (std::string const& local_name,
                           std::string const& full_name,
                           AST_Decl *use_scope,
                           std::string const& suffix,
                           std::string const& prefix) const;

  bool match_names (AST_Type *t,
                    std::vector<AST_Type *> const &list) const;

protected:
  // Has the full definition been added to the Interface Repository?
  // Used for types which can have members and can be forward declared.
  bool ifr_added_ {};

  // Has this node been forward declared in this IDL file?
  bool ifr_fwd_added_ {};

  // Whether we are fixed or variable size (by default fixed).
  SIZE_TYPE size_type_ {SIZE_UNKNOWN};

  // Attribute that helps a union determine whether a member
  // should be included by value or by reference.
  bool has_constructor_ {};

  // For the corresponding method.
  char *nested_type_name_ {};

  // Storage once the value has been computed.
  long in_recursion_ {-1};

  // Node-specific flag to abort recursion in legal_for_primary_key().
  mutable bool recursing_in_legal_pk_ {};
};

#endif           // _AST_TYPE_AST_TYPE_HH
