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

#ifndef _IDL_IDL_GLOBAL_HH
#define _IDL_IDL_GLOBAL_HH

// May of them could be forward declared..
#include "ace/Functor_String.h"
#include "ace/Synch_Traits.h"

#include "ast_expression.h"
#include "ast_predefined_type.h"
#include "utl_identifier.h"
#include "utl_strlist.h"
#include "utl_stack.h"
#include "fe_utils.h"
#include "idl_version.h"

#include <cstddef>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class AST_Root;
class AST_Module;
class AST_Interface;
class AST_ValueType;
class AST_Component;
class AST_Uses;
class AST_Generator;
class UTL_Error;
class UTL_Indenter;

/**
 * @brief Defines a class containing all front end global data.
 *
 * Corresponding source file is util/utl_global.cpp.
 */

class TAO_IDL_FE_Export IDL_GlobalData
{
public:
  // Types

  /// Encodes the Yacc parser state for error messages and backend operations
  /// that require context-sensitive behavior.
  enum ParseState {
      PS_NoState                // No state
    , PS_TypeDeclSeen           // Seen complete type declaration
    , PS_TypeIdDeclSeen         // Seen complete typeId declaration
    , PS_TypePrefixDeclSeen     // Seen complete type_prefix declaration
    , PS_ConstDeclSeen          // Seen complete const declaration
    , PS_ExceptDeclSeen         // Seen complete exception declaration
    , PS_InterfaceDeclSeen      // Seen complete interface declaration
    , PS_ModuleDeclSeen         // Seen complete module declaration
    , PS_ValueTypeDeclSeen      // Seen complete valuetype declaration
    , PS_ComponentDeclSeen      // Seen complete component declaration
    , PS_HomeDeclSeen           // Seen complete home declaration
    , PS_EventDeclSeen          // Seen complete eventtype declartion
    , PS_PorttypeDeclSeen       // Seen complete porttype declaration
    , PS_ConnectorDeclSeen      // Seen complete connector declaration
    , PS_AttrDeclSeen           // Seen complete attribute declaration
    , PS_OpDeclSeen             // Seen complete operation declaration
    , PS_ProvidesDeclSeen       // Seen complete privides declaration
    , PS_ExtProvidesDeclSeen    // Seen complete extended provides declaration
    , PS_UsesDeclSeen           // Seen complete uses declaration
    , PS_ExtUsesDeclSeen        // Seen complete extended uses declaration
    , PS_EmitsDeclSeen          // Seen complete emits declaration
    , PS_PublishesDeclSeen      // Seen complete publishes declaration
    , PS_FactoryDeclSeen        // Seen complete factory declaration
    , PS_FinderDeclSeen         // Seen complete finder declaration
    , PS_ConsumesDeclSeen       // Seen complete subscribes declaration
    , PS_ExtendedPortDeclSeen   // Seen extended port
    , PS_MirrorPortDeclSeen     // Seen mirror port
    , PS_ModuleSeen             // Seen a MODULE keyword
    , PS_ModuleIDSeen           // Seen the module ID
    , PS_ModuleSqSeen           // '{' seen for module
    , PS_ModuleQsSeen           // '}' seen for module
    , PS_ModuleBodySeen         // Seen complete module body
    , PS_InheritColonSeen       // Seen ':' in inheritance list
    , PS_InheritSpecSeen        // Seen a complete inheritance spec
    , PS_SupportSpecSeen        // Seen a complete supports spec
    , PS_ManagesSeen            // Seen a MANAGES keyword
    , PS_ManagesIDSeen          // Seen the scoped name referred to by MANAGES
    , PS_PrimaryKeySpecSeen     // Seen a complete primary key spec
    , PS_InterfaceSeen          // Seen an INTERFACE keyword
    , PS_InterfaceIDSeen        // Seen the interface ID
    , PS_InterfaceForwardSeen   // Forward interface decl seen
    , PS_InterfaceSqSeen        // '{' seen for interface
    , PS_InterfaceQsSeen        // '}' seen for interface
    , PS_InterfaceBodySeen      // Seen an interface body
    , PS_TmplModuleIDSeen       // Seen the template module ID
    , PS_TmplModuleParamsSeen   // Seen template module params
    , PS_TmplModuleSqSeen       // '{' seen for template module
    , PS_TmplModuleQsSeen       // '}' seen for template module
    , PS_TmplModuleBodySeen     // Seen a template module body
    , PS_InstModuleSeen         // Seen MODULE keyword + reference
    , PS_InstModuleArgsSeen     // Seen template args
    , PS_InstModuleIDSeen       // Seen instantiated module ID
    , PS_ModuleRefSeen          // Seen ALIAS keyword + reference
    , PS_ModuleRefParamsSeen    // Seen the subset of params used
    , PS_ModuleRefIDSeen        // Seen referenced module ID
    , PS_ValueTypeSeen          // Seen a VALUETYPE keyword
    , PS_ValueTypeForwardSeen   // Forward valuetype decl seen
    , PS_ValueTypeIDSeen        // Seen the valuetype ID
    , PS_ValueTypeSqSeen        // '{' seen for value type
    , PS_ValueTypeQsSeen        // '}' seen for value type
    , PS_ValueTypeBodySeen      // Seen a value type body
    , PS_EventTypeSeen          // Seen a EVENTTYPE keyword
    , PS_EventTypeForwardSeen   // Forward eventtype decl seen
    , PS_EventTypeIDSeen        // Seen the eventtype ID
    , PS_EventTypeSqSeen        // '{' seen for event type
    , PS_EventTypeQsSeen        // '}' seen for event type
    , PS_EventTypeBodySeen      // Seen a event type body
    , PS_ComponentSeen          // Seen a component declaration
    , PS_ComponentIDSeen        // Seen the component ID
    , PS_ComponentForwardSeen   // Seen a forward declaration of a component
    , PS_ComponentSqSeen        // '{' seen for component
    , PS_ComponentQsSeen        // '}' seen for component
    , PS_ComponentBodySeen      // Seen a component body
    , PS_HomeSeen               // Seen a home declaration
    , PS_HomeIDSeen             // Seen the home ID
    , PS_HomeSqSeen             // '{' seen for home
    , PS_HomeQsSeen             // '}' seen for home
    , PS_HomeBodySeen           // Seen a home body
    , PS_ConnectorSeen          // Seen an CONNECTOR keyword
    , PS_ConnectorIDSeen        // Seen the connector ID
    , PS_ConnectorSqSeen        // '{' seen for connector
    , PS_ConnectorQsSeen        // '}' seen for connector
    , PS_ConnectorBodySeen      // Seen a connector body
    , PS_SNListCommaSeen        // Seen ',' in list of scoped names
    , PS_ScopedNameSeen         // Seen a complete scoped name
    , PS_SN_IDSeen              // Seen an identifier as part of a scoped name
    , PS_ScopeDelimSeen         // Seen a scope delim as party of a scoped name
    , PS_ConstSeen              // Seen a CONST keyword
    , PS_ConstTypeSeen          // Parsed the type of a constant
    , PS_ConstIDSeen            // Seen the constant ID
    , PS_ConstAssignSeen        // Seen the '='
    , PS_ConstExprSeen          // Seen the constant value expression
    , PS_TypedefSeen            // Seen a TYPEDEF keyword
    , PS_TypeSpecSeen           // Seen a complete type specification
    , PS_DeclaratorsSeen        // Seen a complete list of declarators
    , PS_StructSeen             // Seen a STRUCT keyword
    , PS_StructIDSeen           // Seen the struct ID
    , PS_StructSqSeen           // '{' seen for struct
    , PS_StructQsSeen           // '}' seen for struct
    , PS_StructBodySeen         // Seen complete body of struct decl
    , PS_StructForwardSeen      // Forward struct decl seen
    , PS_MemberTypeSeen         // Seen type of struct or except member
    , PS_MemberDeclsSeen        // Seen decls of struct or except members
    , PS_MemberDeclsCompleted   // Completed one struct or except member to ';'
    , PS_UnionSeen              // Seen a UNION keyword
    , PS_UnionIDSeen            // Seen the union ID
    , PS_UnionForwardSeen       // Forward union decl seen
    , PS_SwitchSeen             // Seen the SWITCH keyword
    , PS_SwitchOpenParSeen      // Seen the switch open par.
    , PS_SwitchTypeSeen         // Seen the switch type spec
    , PS_SwitchCloseParSeen     // Seen the switch close par.
    , PS_UnionSqSeen            // '{' seen for union
    , PS_UnionQsSeen            // '}' seen for union
    , PS_DefaultSeen            // Seen DEFAULT keyword
    , PS_UnionLabelSeen         // Seen label of union element
    , PS_LabelColonSeen         // Seen ':' of union branch label
    , PS_LabelExprSeen          // Seen expression of union branch label
    , PS_UnionElemSeen          // Seen a union element
    , PS_UnionElemCompleted     // Completed one union member up to ';'
    , PS_CaseSeen               // Seen a CASE keyword
    , PS_UnionElemTypeSeen      // Seen type spec for union element
    , PS_UnionElemDeclSeen      // Seen declarator for union element
    , PS_UnionBodySeen          // Seen completed union body
    , PS_EnumSeen               // Seen an ENUM keyword
    , PS_EnumIDSeen             // Seen the enum ID
    , PS_EnumSqSeen             // Seen '{' for enum
    , PS_EnumQsSeen             // Seen '}' for enum
    , PS_EnumBodySeen           // Seen complete enum body
    , PS_EnumCommaSeen          // Seen ',' in list of enumerators
    , PS_MapSeen                // Seen a MAP keyword
    , PS_MapSqSeen              // Seen a '<' for map
    , PS_MapQsSeen              // Seen a '>' for map
    , PS_MapKeyTypeSeen         // Seen a key type decl for map
    , PS_MapValueTypeSeen       // Seen a value type decl for map
    , PS_MapCommaSeen           // Seen comma for map
    , PS_MapExprSeen            // Seen a size expression for map
    , PS_SequenceSeen           // Seen a SEQUENCE keyword
    , PS_SequenceSqSeen         // Seen '<' for sequence
    , PS_SequenceQsSeen         // Seen '>' for sequence
    , PS_SequenceTypeSeen       // Seen type decl for sequence
    , PS_SequenceCommaSeen      // Seen comma for sequence
    , PS_SequenceExprSeen       // Seen size expression for sequence
    , PS_StringSeen             // Seen a STRING keyword
    , PS_StringSqSeen           // Seen '<' for string
    , PS_StringQsSeen           // Seen '>' for string
    , PS_StringExprSeen         // Seen size expression for string
    , PS_StringCompleted        // Seen a string decl without size spec
    , PS_ArrayIDSeen            // Seen array ID
    , PS_ArrayCompleted         // Seen completed array declaration
    , PS_DimSqSeen              // Seen '[' for array dimension
    , PS_DimQsSeen              // Seen ']' for array dimension
    , PS_DimExprSeen            // Seen size expression for array dimension
    , PS_AttrROSeen             // Seen READONLY keyword
    , PS_AttrSeen               // Seen ATTRIBUTE keyword
    , PS_AttrTypeSeen           // Seen type decl for attribute
    , PS_AttrDeclsSeen          // Seen declarators for attribute
    , PS_AttrCompleted          // Seen complete attribute declaration
    , PS_ExceptSeen             // Seen EXCEPTION keyword
    , PS_ExceptIDSeen           // Seen exception identifier
    , PS_ExceptSqSeen           // Seen '{' for exception
    , PS_ExceptQsSeen           // Seen '}' for exception
    , PS_ExceptBodySeen         // Seen complete exception body
    , PS_OpAttrSeen             // Seen operation attribute
    , PS_OpTypeSeen             // Seen operation return type
    , PS_OpIDSeen               // Seen operation ID
    , PS_OpParsCompleted        // Completed operation param list
    , PS_OpRaiseCompleted       // Completed operation except list
    , PS_OpGetRaiseCompleted    // Completed attribute get except list
    , PS_OpSetRaiseCompleted    // Completed attribute set except list
    , PS_OpContextCompleted     // Completed operation context spec
    , PS_OpCompleted            // Completed operation statement
    , PS_OpSqSeen               // Seen '(' for operation
    , PS_OpQsSeen               // Seen ')' for operation
    , PS_OpParCommaSeen         // Seen ',' in list of op params
    , PS_OpParDirSeen           // Seen parameter direction
    , PS_OpParTypeSeen          // Seen parameter type
    , PS_OpParDeclSeen          // Seen parameter declaration
    , PS_OpRaiseSeen            // Seen RAISES keyword
    , PS_OpRaiseSqSeen          // Seen '(' for RAISES
    , PS_OpRaiseQsSeen          // Seen ')' for RAISES
    , PS_OpGetRaiseSeen         // Seen GETRAISES keyword
    , PS_OpGetRaiseSqSeen       // Seen '(' for GETRAISES
    , PS_OpGetRaiseQsSeen       // Seen ')' for GETRAISES
    , PS_OpSetRaiseSeen         // Seen SETRAISES keyword
    , PS_OpSetRaiseSqSeen       // Seen '(' for SETRAISES
    , PS_OpSetRaiseQsSeen       // Seen ')' for SETRAISES
    , PS_OpContextSeen          // Seen CONTEXT keyword
    , PS_OpContextSqSeen        // Seen '(' for CONTEXT
    , PS_OpContextQsSeen        // Seen ')' for CONTEXT
    , PS_OpContextCommaSeen     // Seen ',' for CONTEXT
    , PS_DeclsCommaSeen         // Seen ',' in declarators list
    , PS_DeclsDeclSeen          // Seen complete decl in decls list
    , PS_NativeSeen             // Seen a native declaration
    , PS_PragmaPrefixSyntax     // Could not parse the #pragma prefix
    , PS_ValueBoxDeclSeen       // Seen complete valuebox declaration
    , PS_PorttypeSeen           // Seen PORTTYPE keyword
    , PS_PorttypeIDSeen         // Seen porttype indentifier
    , PS_PorttypeSqSeen         // Seen '{' for porttype
    , PS_PorttypeQsSeen         // Seen '}' for porttype
    , PS_PorttypeBodySeen       // Seen complete porttype body
    , PS_AnnotationDeclSeen
  };

  /**
   * Choices for how to react to unkown annotations
   */
  enum Unknown_Annotations {
    UNKNOWN_ANNOTATIONS_WARN_ONCE,
    UNKNOWN_ANNOTATIONS_WARN_ALL,
    UNKNOWN_ANNOTATIONS_ERROR,
    UNKNOWN_ANNOTATIONS_IGNORE
  };

  IDL_GlobalData ();
  ~IDL_GlobalData ();
  IDL_GlobalData (IDL_GlobalData const&) = delete;
  IDL_GlobalData (IDL_GlobalData&&) = delete;
  IDL_GlobalData& operator= (IDL_GlobalData const&) = delete;
  IDL_GlobalData& operator= (IDL_GlobalData&&) = delete;

  // Operations
  /// Scope stack.
  UTL_ScopeStack   &scopes ();              // Scopes stack

  /// @name AST root accessors
  /// @{
  AST_Root         *root () const;          // Root of AST
  void             set_root (std::unique_ptr<AST_Root>);
  /// @}

  /// @name Generator accessors
  /// @{
  AST_Generator    *gen () const;           // Generator
  void             set_gen (std::unique_ptr<AST_Generator>);
  /// @}

  /// @name PrimaryKeyBase accessors
  /// @{
  AST_ValueType    *primary_key_base () const; // PrimaryKeyBase
  void             primary_key_base (AST_ValueType *);   // Set it
  /// @}

  /// @name Error reporter accessors
  /// @{
  UTL_Error        *err () const;           // Error reporter
  void             set_err (std::unique_ptr<UTL_Error>);
  /// @}

  /// @name Error count accessors
  /// @{
  int              err_count () const;      // How many errors?
  void             set_err_count (int);         // Set it
  /// @}

  /// @name Current line number accessors
  /// @{
  long             lineno () const;         // Where in file?
  void             set_lineno (long);           // Set it
  /// @}

  /// @name Current filename accessors
  /// @{
  std::string const& filename () const;
  void set_filename (std::string const& filename);
  /// @}

  /// @name Main filename accessors
  /// @{
  std::string const& main_filename () const;
  void set_main_filename (std::string const& filename);
  /// @}

  /// @name Real filename accessors
  /// @{
  std::string const& real_filename () const;
  void set_real_filename (std::string const& filename);
  /// @}

  /// @name Stripped filename accessors
  /// @{
  std::string const& stripped_filename () const;
  void set_stripped_filename (std::string const& filename);
  /// @}

  /// Whether the current file is imported.
  bool             imported () const;       // Are we imported?
  /// @name Import flag accessors
  /// @{
  bool             import () const;         // Is import on?
  void             set_import (bool);           // Set it
  /// @}

  /// @name Main-file flag accessors
  /// @{
  bool             in_main_file () const;   // Are we?
  void             set_in_main_file (bool);     // Set it
  /// @}

  std::string const& prog_name () const;
  void set_prog_name (std::string const& name);
  void clear_prog_name ();

  std::string const& cpp_location () const;
  void set_cpp_location (std::string const& location);

  /// @name Compiler flag accessors
  /// @{
  long             compile_flags () const;  // What flags are on?
  void             set_compile_flags (long);    // Turn some on or off
  /// @}

  std::string const& local_escapes () const;
  void             append_local_escape (std::string const& escape);
  void             set_local_escapes (std::string const& escapes);

  /// @name Indenter accessors
  /// @{
  UTL_Indenter     *indent () const;        // Get indenter
  void             set_indent (std::unique_ptr<UTL_Indenter>);
  /// @}

  void store_include_file_name (std::string const& filename);

  std::vector<std::string> const& include_file_names () const;

  size_t n_include_file_names () const;

  void             reset_flag_seen ();

  /// @name DDS DCPS pragma support
  /// Sequence definitions, data types, keys, and zero-copy read settings.
  /// @{

  using DCPS_Key_List = std::vector<std::string>;

  struct DCPS_Data_Type_Info
  {
    DCPS_Data_Type_Info () = default;
    DCPS_Data_Type_Info (DCPS_Data_Type_Info const&) = delete;
    DCPS_Data_Type_Info (DCPS_Data_Type_Info&&) = delete;
    DCPS_Data_Type_Info& operator= (DCPS_Data_Type_Info const&) = delete;
    DCPS_Data_Type_Info& operator= (DCPS_Data_Type_Info&&) = delete;

    std::unique_ptr<UTL_ScopedName> name_;
    DCPS_Key_List   key_list_;
  };

  using DCPS_Type_Info_Map =
    std::unordered_map<std::string, std::unique_ptr<DCPS_Data_Type_Info>>;

  /// Record a type when processing \#pragma DCPS_DATA_TYPE.
  void add_dcps_data_type (std::string const& id);

  /// Record a key when processing \#pragma DCPS_DATA_KEY.
  bool add_dcps_data_key (std::string const& id, std::string const& key);

  /// Return the matching type information, or null if there is no match.
  DCPS_Data_Type_Info* is_dcps_type (UTL_ScopedName* target);

  /// Set zero-copy read support when processing \#pragma DCPS_SUPPORT_ZERO_COPY_READ.
  void dcps_support_zero_copy_read (bool value);

  /// Return whether zero-copy read support is enabled.
  bool dcps_support_zero_copy_read () const;

  /// Set the sequence type when processing \#pragma DCPS_DATA_SEQUENCE_TYPE.
  void set_dcps_sequence_type (std::string const& seq_type);

  /// Return whether the pragma for this sequence type has been set.
  bool dcps_sequence_type_defined (std::string const& seq_type) const;

  /// Set generated zero-copy read support when processing \#pragma DCPS_GEN_ZERO_COPY_READ.
  void dcps_gen_zero_copy_read (bool value);

  /// Return whether zero-copy read generation is enabled.
  bool dcps_gen_zero_copy_read () const;

  /// @}

  /// @name Included IDL files
  /// These are the original include strings, before C preprocessing.
  /// @{

  /// Add an IDL file included in the main IDL file.
  void add_to_included_idl_files (std::string const& file_name);

  /// Return all included IDL file names.
  std::vector<std::string> & included_idl_files ();

  /// Return the number of included IDL files.
  size_t n_included_idl_files ();

  /// @}

  /// Return the current parse state.
  ParseState parse_state ();
  /// Set the current parse state.
  void set_parse_state (ParseState s);

  /// Return the IDL source file being compiled.
  std::string const& idl_src_file () const;

  /// Set the source IDL file that is being parsed.
  void idl_src_file (std::string const& filename);

  /// Set the directory for temporary files. By default, the IDL compiler
  /// uses the TEMP environment variable or "/tmp/" if it is not set.
  void temp_dir (std::string const& s);

  /// Return the directory for temporary files. By default, the IDL compiler
  /// uses the TEMP environment variable or "/tmp/" if it is not set.
  std::string const& temp_dir () const;

  /// Set the path of TAO_ROOT.
  void tao_root (std::string const& s);

  /// Return the path of TAO_ROOT.
  std::string const& tao_root () const;

  /// Set the path for the perfect hashing program (GPERF).
  void gperf_path (std::string const& s);

  /// Return the path for the perfect hashing program (GPERF).
  std::string const& gperf_path () const;

  /// Set the value of the \#ident string.
  void ident_string (std::string const& s);

  /// Return the value of the \#ident string.
  std::string const& ident_string () const;

  /// Report an error when true, or a warning when false, for identifiers
  /// in the same scope that differ only by case.
  void case_diff_error (bool);

  /// Return whether case-only differences are errors.
  bool case_diff_error ();

  /// Set whether we are using the NEST ORB.
  void nest_orb (bool);

  /// Return whether we are being used with the NEST ORB.
  bool nest_orb ();

  /// Clean up.
  void destroy ();

  /// Save each flag passed to the IDL compiler.
  void append_idl_flag (std::string const& s);

  /// Return a string representation of the flags passed to the IDL compiler.
  std::string const& idl_flags () const;

  /// Access the IDL keyword container.
  std::unordered_set<std::string> &
  idl_keywords ();

  /// Access the pragma prefix container.
  std::vector<std::string> &pragma_prefixes ();

  /// Update repository ID prefix bookkeeping when the file changes.
  void update_prefix (std::string const& filename);

  /// Return whether this include has been seen before.
  long seen_include_file_before (std::string const& filename);

  /// @name Accessors for the last-seen include index
  /// @{
  long last_seen_index () const;
  void last_seen_index (long val);
  /// @}

  /// Return whether IDL names that are C++ keywords retain their names
  /// instead of receiving an _cxx_ prefix. This should be true for the IFR service.
  bool preserve_cpp_keywords ();

  /// Set whether IDL names that are C++ keywords retain their names.
  /// This is set by the IFR service.
  void preserve_cpp_keywords (bool);

  /// Add an include path. @a is_system is true for TAO/CIAO paths and
  /// false for paths provided by the user.
  void add_include_path (std::string const& path, bool is_system);

  /// @name Relative include paths
  /// @{
  void add_rel_include_path (std::string const& path);
  std::vector<std::string> const & rel_include_paths () const;
  /// @}

  /// @name CIAO LEM file names
  /// @{
  void add_ciao_lem_file_names (std::string const& s);
  std::vector<std::string> const & ciao_lem_file_names () const;
  /// @}

  /// @name CIAO RTI type support file names
  /// @{
  void add_ciao_rti_ts_file_names (std::string const& s);
  std::vector<std::string> const & ciao_rti_ts_file_names () const;
  /// @}

  /// @name CIAO OpenSplice type support file names
  /// @{
  void add_ciao_spl_ts_file_names (std::string const& s);
  std::vector<std::string> const & ciao_spl_ts_file_names () const;
  /// @}

  /// @name CIAO OpenDDS type support file names
  /// @{
  void add_ciao_oci_ts_file_names (std::string const& s);
  std::vector<std::string> const & ciao_oci_ts_file_names () const;
  /// @}

  /// @name CIAO CoreDX type support file names
  /// @{
  void add_ciao_coredx_ts_file_names (std::string const& s);
  std::vector<std::string> const & ciao_coredx_ts_file_names () const;
  /// @}

  /// @name CIAO AMI interface names
  /// @{
  void add_ciao_ami_iface_names (std::string const& s);
  std::vector<std::string> const & ciao_ami_iface_names () const;
  /// @}

  /// @name CIAO AMI receptacle names
  /// @{
  void add_ciao_ami_recep_names (std::string const& s);
  std::vector<std::string> const & ciao_ami_recep_names () const;
  /// @}

  /// @name Included AMI receptacle names
  /// @{
  void add_included_ami_recep_names (std::string const& s);
  std::vector<std::string> const & included_ami_recep_names () const;
  /// @}

  bool included_ami_receps_done () const;
  void included_ami_receps_done (bool val);

  /// @name CIAO AMI IDL file names
  /// @{
  void add_ciao_ami_idl_fnames (std::string const& s);
  std::vector<std::string> const & ciao_ami_idl_fnames () const;
  /// @}

  /// @name DDS4CCM implementation file names
  /// @{
  void add_dds4ccm_impl_fnames (std::string const& s);
  std::vector<std::string> const & dds4ccm_impl_fnames () const;
  /// @}

  /// Access the interfaces with mixed parentage.
  std::deque<AST_Interface *> & mixed_parentage_interfaces ();

  using File_Prefix_Map = std::unordered_map<std::string, std::string>;

  /// Access the IDL file prefix container.
  File_Prefix_Map &file_prefixes ();

  /// @name ORB IDL processing
  /// @{
  bool pass_orb_idl () const;
  void pass_orb_idl (bool val);
  /// @}

  /// @name IFR backend selection
  /// @{
  bool using_ifr_backend () const;
  void using_ifr_backend (bool val);
  /// @}

  /// @name IDL3 processing
  /// @{
  bool ignore_idl3 () const;
  void ignore_idl3 (bool val);
  /// @}

  /// Currently called only from the IDL backend, but could be useful elsewhere.
  int check_gperf ();

  /// Perform final cleanup before the process exits.
  void fini ();

  /// Access the primary key list.
  std::deque<AST_ValueType *> &primary_keys ();

  /// Check the primary key list after yy_parse() returns, when forward-declared
  /// structs or unions used in a valuetype have been fully defined.
  void check_primary_keys ();

  /// @name Recursion start
  /// @{
  std::optional<std::string> const& recursion_start () const;
  void recursion_start (std::string const& val);
  /// @}

  /// @name Multiple-file input
  /// @{
  bool multi_file_input () const;
  void multi_file_input (bool val);
  /// @}

  /// Return the combined input file name.
  std::string const& big_file_name () const;

  /// @name Current template module parameters
  /// If UTL_Scope::lookup_by_name() finds no match, it checks this list
  /// when processing a referenced parameter of the enclosing template module.
  /// @{
  FE_Utils::T_PARAMLIST_INFO const *current_params () const;
  void current_params (FE_Utils::T_PARAMLIST_INFO *params);
  /// @}

  /// @name Template module reference aliases
  /// When parsing a reference, the referenced template module's scope is
  /// traversed, but parameter holders are created with the alias names.
  /// @{
  std::optional<UTL_StrList> const& alias_params () const;
  void alias_params (std::optional<UTL_StrList> params);
  /// @}

  /// @name Parameter holders for lookup
  /// If a lookup matches current_params(), the created parameter holder
  /// must match the corresponding element of this list when it is present.
  /// @{
  std::optional<UTL_StrList> const& for_new_holder () const;
  void for_new_holder (std::optional<UTL_StrList> params);
  /// @}

  /// @name CORBA module
  /// @{
  AST_Module *corba_module () const;
  void corba_module (AST_Module *m);
  /// @}

  struct Include_Path_Info
  {
    std::string path_;
    bool is_system_ {};
  };

  /// Access the include paths.
  std::vector<Include_Path_Info> const& include_paths () const;

  /// Determines which diagnostic, if any, to emit for an anonymous IDL construct.
  enum class Anon_Type_Diagnostic
  {
    Error,
    Warning,
    Silent
  };

  /// Set the anonymous type diagnostic.
  void anon_type_diagnostic (Anon_Type_Diagnostic val);

  /// Has anon_type_diagnostic () been called?
  bool explicit_anon_type_diagnostic () const;

  /// @name Anonymous type diagnostic checks
  /// @{
  bool anon_error () const;
  bool anon_warning () const;
  bool anon_silent () const;
  /// @}

  /// @name Typedef context
  /// @{
  bool in_typedef () const;
  void in_typedef (bool val);
  /// @}

  /// @name Template module context without an alias
  /// @{
  bool in_tmpl_mod_no_alias () const;
  void in_tmpl_mod_no_alias (bool val);
  /// @}

  /// @name Template module alias context
  /// @{
  bool in_tmpl_mod_alias () const;
  void in_tmpl_mod_alias (bool val);
  /// @}

  /**
   * Convenience function that causes the program to exit with the given return
   * status after returning from parsing arguments.
   */
  void parse_args_exit (int status);

  /**
   * Convenience function that causes the program to print version and exit
   * with an success return code after returning from parsing arguments.
   */
  void print_version ();

  /**
   * Convenience function that causes the program to print help and exit
   * with an success return code after returning from parsing arguments.
   */
  void print_help ();

  /**
   * Returns true if warnings are to be shown
   */
  bool print_warnings ();

  /**
   * Eval string as though it was included in the IDL file. Results are added
   * to the Abstract Syntax Tree. It was added for use in be_post_init. THIS
   * SHOULD NOT BE CALLED WHILE IN THE MIDDLE OF PARSING.
   */
  void eval (char const *string, bool disable_output = false);

  /**
   * Dump AST after parsing files and exit
   */
  void dump_ast ();

  /// @name Flags for types of declarations seen while parsing
  /// @{
  bool abstract_iface_seen_ {};
  bool abstractbase_seen_ {};
  bool aggregate_seen_ {};
  bool ambiguous_type_seen_ {};
  bool any_arg_seen_ {};
  bool any_seen_ {};
  bool any_seq_seen_ {};
  bool array_seen_ {};
  bool array_seq_seen_ {};
  bool base_object_seen_ {};
  bool basic_type_seen_ {};
  bool bd_string_seen_ {};
  bool boolean_seq_seen_ {};
  bool char_seq_seen_ {};
  bool component_seen_ {};
  bool connector_seen_ {};
  bool double_seq_seen_ {};
  bool enum_seen_ {};
  bool exception_seen_ {};
  bool fixed_array_decl_seen_ {};
  bool fixed_size_decl_seen_ {};
  bool float_seq_seen_ {};
  bool fwd_iface_seen_ {};
  bool fwd_valuetype_seen_ {};
  bool iface_seq_seen_ {};
  bool interface_seen_ {};
  bool local_iface_seen_ {};
  bool long_seq_seen_ {};
  bool longdouble_seq_seen_ {};
  bool longlong_seq_seen_ {};
  bool non_local_fwd_iface_seen_ {};
  bool non_local_iface_seen_ {};
  bool non_local_op_seen_ {};
  bool object_arg_seen_ {};
  bool octet_seq_seen_ {};
  bool octet_map_seen_ {};
  bool operation_seen_ {};
  bool pseudo_seq_seen_ {};
  bool recursive_type_seen_ {};
  bool map_seen_ {};
  bool seq_seen_ {};
  bool short_seq_seen_ {};
  bool special_basic_decl_seen_ {};
  bool string_seen_ {};
  bool string_member_seen_ {};
  bool string_seq_seen_ {};
  bool typecode_seen_ {};
  bool ub_string_seen_ {};
  bool ulong_seq_seen_ {};
  bool ulonglong_seq_seen_ {};
  bool union_seen_ {};
  bool ushort_seq_seen_ {};
  bool valuebase_seen_ {};
  bool valuefactory_seen_ {};
  bool valuetype_seen_ {};
  bool var_array_decl_seen_ {};
  bool var_size_decl_seen_ {};
  bool vt_seq_seen_ {};
  bool wchar_seq_seen_ {};
  bool wstring_seq_seen_ {};
  bool wstring_seen_ {};
  bool dds_connector_seen_ {};
  bool ami_connector_seen_ {};
  /// @}

  /// flag to force generation of skeleton includes (see bug #2419).
  bool need_skeleton_includes_ {};

  /**
   * Version of IDL to enforce
   */
  IdlVersion idl_version_;

  /**
   * Default version of IDL to enforce. Compilers extending tao_idl coould set
   * idl_version_ directly, but this allows Can be set to allow
   * --default-idl-version to print an accuate default IDL version.
   */
  IdlVersion default_idl_version_;

  /**
   * Perform the compilation process right up until invoking the backend.
   * In other words just check the syntax of the input files, do not create
   * any output.
   */
  bool syntax_only_ {};

  /**
   * Exit when finished processing cli arguments
   * Default is false.
   */
  bool parse_args_exit_ {};

  /**
   * If parse_args_exit_ is true, this is the program status to return from
   * main.
   * Default is 0.
   */
  int parse_args_exit_status_ {};

  /**
   * Print command line argument help message when finished processing
   * cli arguments.
   */
  bool print_help_ {};

  /**
   * Print compiler version when finished processing cli arguments.
   */
  bool print_version_ {};

  /**
   * If true, we are inside the eval() function
   */
  bool in_eval_ {};

  /**
   * Dump constructs defined using eval() if true.
   */
  bool dump_builtins_ {};

  /**
   * If true, Dump only the IDL defined using eval() and exit using
   * ignore_files_
   */
  bool just_dump_builtins_ {};

  /**
   * Exit right before parsing input files.
   */
  bool ignore_files_ {};

  /**
   * If true, silently ignore lookup errors.
   */
  bool ignore_lookup_errors_ {};

  /**
   * Reaction to unknown annotations
   */
  Unknown_Annotations unknown_annotations_ {UNKNOWN_ANNOTATIONS_WARN_ONCE};

  /**
   * Set of the local names of unkown annotations already seen
   */
  std::unordered_set<std::string> unknown_annotations_seen_;

private:
  // Data
  UTL_ScopeStack             pd_scopes;              // Store scopes stack
  std::unique_ptr<AST_Root>      pd_root;              // Store AST root
  std::unique_ptr<AST_Generator> pd_gen;               // Store generator
  AST_ValueType              *pd_primary_key_base {}; // Store PrimaryKeyBase
  std::unique_ptr<UTL_Error>     pd_err;               // Error object
  int                        pd_err_count {};         // Count of errors
  long                       pd_lineno {};            // What line #
  std::string                pd_filename;          // What file
  std::string                pd_main_filename;     // What main filename
  std::string                pd_real_filename;     // What real filename
  std::string                pd_stripped_filename; // Stripped filename
  bool                       pd_import {};             // Is import on?
  bool                       pd_in_main_file {};       // Are we in it?
  std::string pd_prog_name {};
  std::string pd_cpp_location;
  long                       pd_compile_flags {};      // Compile flags
  std::string                 pd_local_escapes {};     // Trapdoor argument
  std::unique_ptr<UTL_Indenter>  pd_indent;            // Indent object
                                                     // as it's being built
  std::vector<std::string> pd_include_file_names_;
  std::vector<long> include_file_seen_count_;

  /// IDL files included with \#include.
  std::vector<std::string> included_idl_files_;

  ParseState                pd_parse_state {PS_NoState}; // Parse state we're in.

  std::string                pd_idl_src_file;    // IDL source file.

  /// Needed if orb.idl is included.
  std::string tao_root_;
  // Needed if orb.idl is included.

  /// Path to the perfect hash generator. By default this is
  /// $ACE_ROOT/bin/ace_gperf unless ACE_GPERF specifies another name.
  std::string gperf_path_;

  /// Temporary directory selected from TEMP or defaulting to /tmp/.
  std::string temp_dir_;

  /// A string beginning with \#ident, passed from IDL to generated files.
  std::string ident_string_;

  /// Whether case-only identifier differences produce an error, not a warning.
  bool case_diff_error_ {true};

  /// Whether this front end is being used for the NEST ORB.
  bool nest_orb_ {};

  /// Concatenation of all command-line options.
  std::string idl_flags_;

  /// IDL keywords used to check local names.
  std::unordered_set<std::string> idl_keywords_;

  /// Container for all \#pragma prefix declarations.
  std::vector<std::string> pragma_prefixes_;

  /// Whether C++ keywords are retained as IDL identifiers.
  bool preserve_cpp_keywords_ {true};

  /// Include paths passed with -I.
  std::vector<Include_Path_Info> include_paths_;

  /// Include paths used by backends with the -r option.
  std::vector<std::string> rel_include_paths_;

  /// Associates a prefix with a file.
  File_Prefix_Map file_prefixes_;

  /// Treat orb.idl like any other included IDL file.
  bool pass_orb_idl_ {};

  /// Set by the IFR backend itself.
  bool using_ifr_backend_ {};

  /// Avoid generating another event consumer for eventtypes left by idl3_to_idl2.
  bool ignore_idl3_ {};

  /// Map of \#pragma DCPS_DATA_TYPE and DCPS_DATA_KEY information.
  DCPS_Type_Info_Map dcps_type_info_map_;

  std::vector<std::string> dcps_sequence_types_list_ {};

  /// Whether DCPS zero-copy read support is enabled. This avoids generating
  /// incorrect code for DDS versions before 0.12 with a newer TAO_IDL.
  bool dcps_support_zero_copy_read_ {};

  /// Whether to generate support for DCPS zero-copy read sequences.
  bool dcps_gen_zero_copy_read_ {};

  /// Valuetypes used as primary keys.
  std::deque<AST_ValueType *> primary_keys_;

  /// Directory subtree being traversed; not used by all backends.
  std::optional<std::string> recursion_start_;

  /// Whether multiple input files are processed into one output.
  bool multi_file_input_ {};

  /// Parameters of the template module being parsed, or of the referenced
  /// module when traversing an alias; null outside a template module scope.
  FE_Utils::T_PARAMLIST_INFO *current_params_ {};

  /// Alias names for parameter holders when parsing a template module reference.
  std::optional<UTL_StrList> alias_params_;

  /// Enclosing template parameters used to name holders while traversing an alias.
  std::optional<UTL_StrList> for_new_holder_;

  /// Files parsed with the ciao lem pragma.
  std::vector<std::string> ciao_lem_file_names_;

  /// Files parsed with the RTI type support pragma.
  std::vector<std::string> ciao_rti_ts_file_names_;

  /// Files parsed with the OpenSplice type support pragma.
  std::vector<std::string> ciao_spl_ts_file_names_;

  /// Files parsed with the OpenDDS type support pragma.
  std::vector<std::string> ciao_oci_ts_file_names_;

  /// Files parsed with the CoreDX type support pragma.
  std::vector<std::string> ciao_coredx_ts_file_names_;

  /// Interfaces that get a reply handler generated for AMI4CCM.
  std::vector<std::string> ciao_ami_iface_names_;

  /// Receptacles that get a sendc_ version added for AMI4CCM.
  std::vector<std::string> ciao_ami_recep_names_;

  /// Included AMI receptacles that require different handling.
  std::vector<std::string> included_ami_recep_names_;

  /// Whether the included AMI receptacles have been handled.
  bool included_ami_receps_done_ {};

  /// Directives from \#pragma ciao ami4ccm idl or \#pragma ami4ccm idl.
  std::vector<std::string> ciao_ami_idl_fnames_;

  /// Directives from \#pragma dds4ccm impl.
  std::vector<std::string> dds4ccm_impl_fnames_;

  /**
   * Used in the generation of overrides for CORBA::release and
   * CORBA::is_nil, needed when the interface inherits versions from
   * both CORBA::Object and CORBA::AbstractBase.
   */
  std::deque<AST_Interface *> mixed_parentage_interfaces_;

  /// For quick access.
  AST_Module *corba_module_ {};

  Anon_Type_Diagnostic anon_type_diagnostic_ {Anon_Type_Diagnostic::Error};
  bool explicit_anon_type_diagnostic_ {};

  /// Flag set in parser so we can decide whether to emit
  /// an anonymous type diagnostic.
  bool in_typedef_ {};

  /// Used during AST creation, corresponding flag in each
  /// AST_Decl created is set to this flag's value.
  bool in_tmpl_mod_no_alias_ {};

  /// Disables the error check faciliated by the above flag.
  /// No errors are possible because created nodes are all
  /// implied IDL.
  bool in_tmpl_mod_alias_ {};
};

#endif  //_IDL_IDL_GLOBAL_HH
