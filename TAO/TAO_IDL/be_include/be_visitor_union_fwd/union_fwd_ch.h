//=============================================================================
/**
 *  @file union_fwd_ch.h
 *  @brief Concrete visitor for the be_union_fwd node.
 *  @author Jeff Parsons
 */
//=============================================================================

#ifndef _BE_INTERFACE_UNION_FWD_CH_H_
#define _BE_INTERFACE_UNION_FWD_CH_H_

/**
 * @class be_visitor_union_fwd_ch
 *
 * @brief This is the visitor for be_union_fwd for the header file
 */
class be_visitor_union_fwd_ch : public be_visitor_decl
{
public:
  explicit be_visitor_union_fwd_ch (be_visitor_context *ctx);

  ~be_visitor_union_fwd_ch () override  = default;

  be_visitor_union_fwd_ch (be_visitor_union_fwd_ch const &) = delete;
  be_visitor_union_fwd_ch (be_visitor_union_fwd_ch &&) = delete;
  be_visitor_union_fwd_ch &operator= (be_visitor_union_fwd_ch const &) = delete;
  be_visitor_union_fwd_ch &operator= (be_visitor_union_fwd_ch &&) = delete;

  /// Generate the client header for the union forward declaration.
  int visit_union_fwd (be_union_fwd *node) override;
};

#endif /* _BE_INTERFACE_UNION_FWD_CH_H_ */
