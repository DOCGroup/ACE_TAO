/**
 *  @file RT_Properties.h
 *
 *   @brief Defines a series of "real time" property that an Object
 *   or a POA created on a RT-ORB can have.
 *
 *  @author  Angelo Corsaro <corsaro@cs.wustl.edu>
 */

#ifndef RT_PROPERTIES_H_
#define RT_PROPERTIES_H_

#include "tao/RTCORBA/RTCORBA.h"

class RT_Properties
{
public:
  ~RT_Properties () = default;

  static std::unique_ptr<RT_Properties> create ();
  static std::unique_ptr<RT_Properties> read_from (ACE_TString const &file_name);

  // -- Accessor Methods --
  void priority (RTCORBA::Priority priority);
  RTCORBA::Priority priority ();

  void priority_bands (RTCORBA::PriorityBands const &priority_bands);
  RTCORBA::PriorityBands const& priority_bands ();

  void ior_source (const ACE_TCHAR *s);
  const ACE_TCHAR* ior_source ();

private:
  RTCORBA::Priority priority_;
  RTCORBA::PriorityBands priority_bands_;
  ACE_TString ior_source_;
};

#endif /* RT_PROPERTIES_H_ */
