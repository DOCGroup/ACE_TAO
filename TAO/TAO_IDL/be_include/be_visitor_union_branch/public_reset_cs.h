
//=============================================================================
/**
 *  @file public_reset_cs.h
 *  @brief Emits a case in the client stub that releases the active union branch during @c _reset().
 *  @author Aniruddha Gokhale
 */

#ifndef _BE_VISITOR_UNION_BRANCH_PUBLIC_RESET_CS_H_
#define _BE_VISITOR_UNION_BRANCH_PUBLIC_RESET_CS_H_

/**
 * @class be_visitor_union_branch_public_reset_cs
 * @brief Emits a case in the client stub that releases the active union branch during @c _reset().
 */
class be_visitor_union_branch_public_reset_cs : public be_visitor_decl
{
public:
  explicit be_visitor_union_branch_public_reset_cs (be_visitor_context *ctx);
  ~be_visitor_union_branch_public_reset_cs () override;

  be_visitor_union_branch_public_reset_cs (be_visitor_union_branch_public_reset_cs const &) = delete;
  be_visitor_union_branch_public_reset_cs (be_visitor_union_branch_public_reset_cs &&) = delete;
  be_visitor_union_branch_public_reset_cs &operator= (
    be_visitor_union_branch_public_reset_cs const &) = delete;
  be_visitor_union_branch_public_reset_cs &operator= (
    be_visitor_union_branch_public_reset_cs &&) = delete;

  /// Emit the reset switch case for @a node.
  int visit_union_branch (be_union_branch *node) override;

  /// @return true if the branch type requires cleanup when the union is reset.
  static bool requires_reset (be_type *node);

  int visit_array (be_array *node) override;
  int visit_enum (be_enum *node) override;
  int visit_interface (be_interface *node) override;
  int visit_interface_fwd (be_interface_fwd *node) override;
  int visit_valuebox (be_valuebox *node) override;
  int visit_valuetype (be_valuetype *node) override;
  int visit_valuetype_fwd (be_valuetype_fwd *node) override;
  int visit_predefined_type (be_predefined_type *node) override;
  int visit_sequence (be_sequence *node) override;
  int visit_map (be_map *node) override;
  int visit_string (be_string *node) override;
  int visit_structure (be_structure *node) override;
  int visit_structure_fwd (be_structure_fwd *node) override;
  int visit_typedef (be_typedef *node) override;
  int visit_union (be_union *node) override;
  int visit_union_fwd (be_union_fwd *node) override;

private:
  int visit_seq_map_common ();
};

#endif /* _BE_VISITOR_UNION_BRANCH_PUBLIC_RESET_CS_H_ */
