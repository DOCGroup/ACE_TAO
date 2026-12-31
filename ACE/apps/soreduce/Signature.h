// File: Signature.h

// Author: Phil Mesnier

#ifndef _SIGNATURE_H_
#define _SIGNATURE_H_

#include <ace/SString.h>

/**
 * @brief Encapsulates one symbol reported by nm.
 *
 * Shared signatures avoid duplicating symbol strings across lists.
 */
class Signature {
public:
  enum Kind {
    text_,
    undef_
  };

  Signature (ACE_CString const &);
  Signature (Signature const &) = delete;
  Signature (Signature &&) = delete;
  Signature &operator= (Signature const &) = delete;
  Signature &operator= (Signature &&) = delete;
  void used ();
  size_t used_count () const;

  ACE_CString const &name() const;

  Signature *dup();
  void release();

private:
  ACE_CString name_;
  int ref_count_;
  int used_;
  Signature * owner_;
  Kind kind_;
};

#endif
