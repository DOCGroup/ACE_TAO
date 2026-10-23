/**
 *  @file valuetype_init_ci.h
 *  @brief Visitor for valuetype factories in client inline files.
 *  @author Boris Kolpackov <bosk@ipmce.ru>
 */

#ifndef _BE_VALUETYPE_VALUETYPE_INIT_CI_H_
#define _BE_VALUETYPE_VALUETYPE_INIT_CI_H_

/**
 * @class be_visitor_valuetype_init_ci
 *
 * @brief Visitor for valuetype factories in client inline files.
 */
class be_visitor_valuetype_init_ci : public be_visitor_valuetype_init
{
public:
  explicit be_visitor_valuetype_init_ci (be_visitor_context *ctx);

  /// destructor
  ~be_visitor_valuetype_init_ci () override;
};

#endif /* _BE_VALUETYPE_VALUETYPE_INIT_CI_H_ */
