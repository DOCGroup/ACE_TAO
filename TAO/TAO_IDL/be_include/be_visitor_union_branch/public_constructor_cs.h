
//=============================================================================
/**
 *  @file public_constructor_cs.h
 *  @brief Generates branch initialization for the default constructor in the client stub.
 *  @author Johnny Willemsen
 */

#ifndef _BE_VISITOR_UNION_BRANCH_PUBLIC_CONSTRUCTOR_CS_H_
#define _BE_VISITOR_UNION_BRANCH_PUBLIC_CONSTRUCTOR_CS_H_

/**
 * @class be_visitor_union_branch_public_constructor_cs
 * @brief Generates branch initialization for the default constructor in the client stub.
 */
class be_visitor_union_branch_public_constructor_cs : public be_visitor_decl
{
public:
  explicit be_visitor_union_branch_public_constructor_cs (be_visitor_context *ctx);
  ~be_visitor_union_branch_public_constructor_cs () override;

  be_visitor_union_branch_public_constructor_cs (
    be_visitor_union_branch_public_constructor_cs const &) = delete;
  be_visitor_union_branch_public_constructor_cs (
    be_visitor_union_branch_public_constructor_cs &&) = delete;
  be_visitor_union_branch_public_constructor_cs &operator= (
    be_visitor_union_branch_public_constructor_cs const &) = delete;
  be_visitor_union_branch_public_constructor_cs &operator= (
    be_visitor_union_branch_public_constructor_cs &&) = delete;

  /// Emit the code that initializes @a node.
  int visit_union_branch (be_union_branch *node) override;

  int visit_array (be_array *node) override;
  int visit_enum (be_enum *node) override;
  int visit_interface (be_interface *node) override;
  int visit_interface_fwd (be_interface_fwd *node) override;
  int visit_predefined_type (be_predefined_type *node) override;
  int visit_sequence (be_sequence *node) override;
  int visit_map (be_map *node) override;
  int visit_string (be_string *node) override;
  int visit_structure (be_structure *node) override;
  int visit_structure_fwd (be_structure_fwd *node) override;
  int visit_typedef (be_typedef *node) override;
  int visit_union (be_union *node) override;
  int visit_union_fwd (be_union_fwd *node) override;
  int visit_valuebox (be_valuebox *node) override;
  int visit_valuetype (be_valuetype *node) override;
  int visit_valuetype_fwd (be_valuetype_fwd *node) override;

private:
  int value_initialize ();
};

#endif /* _BE_VISITOR_UNION_BRANCH_PUBLIC_CONSTRUCTOR_CS_H_ */
