// The following configuration file is designed to work for VxWorks
// 6.9 platforms using one of these compilers:
// 1) The GNU g++ compiler that is shipped with VxWorks 6.9
// 2) The Diab compiler that is shipped with VxWorks 6.9

#ifndef ACE_CONFIG_VXWORKS_6_9_H
#define ACE_CONFIG_VXWORKS_6_9_H
#include /**/ "ace/pre.h"

#if !defined (ACE_VXWORKS)
# define ACE_VXWORKS 0x690
#endif /* ! ACE_VXWORKS */

#define ACE_HAS_SSIZE_T

#include "ace/config-vxworks6.8.h"

// The 6.9 kernel API now uses the same two-parameter signatures as RTP.
#undef ACE_HAS_SIZET_PTR_ASCTIME_R
#undef ACE_HAS_SIZET_PTR_CTIME_R
#ifndef ACE_HAS_2_PARAM_ASCTIME_R
# define ACE_HAS_2_PARAM_ASCTIME_R 1
#endif
#ifndef ACE_HAS_2_PARAM_CTIME_R
# define ACE_HAS_2_PARAM_CTIME_R 1
#endif

#if defined(__RTP__)
// bzero is in strings.h
# define ACE_HAS_STRINGS 1
# if defined ACE_HAS_PTHREADS
#  define ACE_HAS_RECURSIVE_THR_EXIT_SEMANTICS
# endif
#endif

// As of VxWorks 6.9, the networking APIs have been made conformant with
// the POSIX sockets prototypes. See IEEE Std 1003.1 and Section 6.3.3 Socket
// Functional Interface in the VxWorks reference document -
// wr_net_stack_programmers_guide_vol3_6.9.pdf.
#if defined (ACE_HAS_BROKEN_ACCEPT_ADDR)
#  undef ACE_HAS_BROKEN_ACCEPT_ADDR
#endif

#include /**/ "ace/post.h"
#endif /* ACE_CONFIG_VXWORKS_6_9_H */

