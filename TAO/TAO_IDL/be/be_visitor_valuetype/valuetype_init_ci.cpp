/**
 *  @file valuetype_init_ci.cpp
 *  @brief Visitor for valuetype factories in client inline files.
 *  @author Boris Kolpackov <bosk@ipmce.ru>
 */

#include "valuetype.h"

be_visitor_valuetype_init_ci::be_visitor_valuetype_init_ci (
    be_visitor_context *ctx
  )
  : be_visitor_valuetype_init (ctx)
{
}

be_visitor_valuetype_init_ci::~be_visitor_valuetype_init_ci () = default;

