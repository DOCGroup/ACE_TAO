//=============================================================================
/**
 *  @file valuetype_fwd_ch.h
 *
 *  @brief Concrete visitor for the Valuetype Forward node.
 *  This one provides code generation for valuetype forward node.
 *
 *  @author Torsten Kuepper based on code from Aniruddha Gokhale
 */
//=============================================================================

#ifndef _BE_VISITOR_VALUETYPE_FWD_CH_H_
#define _BE_VISITOR_VALUETYPE_FWD_CH_H_

/**
 * @class be_visitor_valuetype_fwd_ch
 *
 * @brief This is the visitor for valuetype_fwd for the header file
 */
class be_visitor_valuetype_fwd_ch : public be_visitor_decl
{
public:
  explicit be_visitor_valuetype_fwd_ch (be_visitor_context *ctx);

  ~be_visitor_valuetype_fwd_ch () override  = default;

  be_visitor_valuetype_fwd_ch (be_visitor_valuetype_fwd_ch const &) = delete;
  be_visitor_valuetype_fwd_ch (be_visitor_valuetype_fwd_ch &&) = delete;
  be_visitor_valuetype_fwd_ch &operator= (be_visitor_valuetype_fwd_ch const &) = delete;
  be_visitor_valuetype_fwd_ch &operator= (be_visitor_valuetype_fwd_ch &&) = delete;

  /// Generate the client header for the valuetype forward declaration.
  int visit_valuetype_fwd (be_valuetype_fwd *node) override;
  int visit_eventtype_fwd (be_eventtype_fwd *node) override;
};

#endif /* _BE_VISITOR_VALUETYPE_FWD_CH_H_ */
