//=============================================================================
/**
 *  @file valuetype_init_cs.h
 *  @brief Generates valuetype factory definitions in client stubs.
 *  @author Boris Kolpackov <bosk@ipmce.ru>
 */
//=============================================================================

#ifndef _BE_VALUETYPE_VALUETYPE_INIT_CS_H_
#define _BE_VALUETYPE_VALUETYPE_INIT_CS_H_

/**
 * @class be_visitor_valuetype_init_cs
 *
 * @brief Generates valuetype factory definitions in the client stub.
 */
class be_visitor_valuetype_init_cs : public be_visitor_valuetype_init
{
public:
  explicit be_visitor_valuetype_init_cs (be_visitor_context *ctx);

  ~be_visitor_valuetype_init_cs () override;
  be_visitor_valuetype_init_cs (be_visitor_valuetype_init_cs const &) = delete;
  be_visitor_valuetype_init_cs (be_visitor_valuetype_init_cs &&) = delete;
  be_visitor_valuetype_init_cs &operator= (be_visitor_valuetype_init_cs const &) = delete;
  be_visitor_valuetype_init_cs &operator= (be_visitor_valuetype_init_cs &&) = delete;

  int visit_valuetype (be_valuetype *node) override;
  int visit_eventtype (be_eventtype *node) override;
};

#endif /* _BE_VALUETYPE_VALUETYPE_INIT_CS_H_ */
