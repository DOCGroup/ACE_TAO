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
  // -- Ctor/Dtor --
  RT_Properties ();
  ~RT_Properties () = default;

  static RT_Properties * read_from (ACE_TCHAR const *file_name);

  // -- Accessor Methods --
  void priority (RTCORBA::Priority priority);
  RTCORBA::Priority priority () const;

  void priority_bands (RTCORBA::PriorityBands const &priority_bands);
  RTCORBA::PriorityBands const &priority_bands () const;

  void ior_source (ACE_TCHAR const *s);
  ACE_TCHAR const* ior_source () const;

private:
  RTCORBA::Priority priority_;
  RTCORBA::PriorityBands priority_bands_;
  ACE_TString ior_source_;
};

#endif /* RT_PROPERTIES_H_ */
