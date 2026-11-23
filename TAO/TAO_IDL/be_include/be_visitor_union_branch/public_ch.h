
//=============================================================================
/**
 *  @file public_ch.h
 *  @brief Generates public union branch declarations in the client header.
 *  @author Aniruddha Gokhale
 */
//=============================================================================

#ifndef _BE_VISITOR_UNION_BRANCH_PUBLIC_CH_H_
#define _BE_VISITOR_UNION_BRANCH_PUBLIC_CH_H_

/**
 * @class be_visitor_union_branch_public_ch
 * @brief Generates public union branch declarations in the client header.
 */
class be_visitor_union_branch_public_ch : public be_visitor_decl
{
public:
  explicit be_visitor_union_branch_public_ch (be_visitor_context *ctx);
  ~be_visitor_union_branch_public_ch () override;

  be_visitor_union_branch_public_ch (be_visitor_union_branch_public_ch const &) = delete;
  be_visitor_union_branch_public_ch (be_visitor_union_branch_public_ch &&) = delete;
  be_visitor_union_branch_public_ch &operator= (be_visitor_union_branch_public_ch const &) = delete;
  be_visitor_union_branch_public_ch &operator= (be_visitor_union_branch_public_ch &&) = delete;

  /// Declare the public accessors for @a node.
  int visit_union_branch (be_union_branch *node) override;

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
  int visit_seq_map_common (be_type *node);
};

#endif /* _BE_VISITOR_UNION_BRANCH_PUBLIC_CH_H_ */
