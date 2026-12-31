// File: Sig_List.h

// Author: Phil Mesnier

#ifndef _SIG_LIST_H_
#define _SIG_LIST_H_

#include "Signature.h"

class Sig_List {
public:
  Sig_List (int cap = 500);
  ~Sig_List ();
  Sig_List (Sig_List const &) = delete;
  Sig_List (Sig_List &&) = delete;
  Sig_List &operator= (Sig_List const &) = delete;
  Sig_List &operator= (Sig_List &&) = delete;
  void add (ACE_CString const &s);
  void add (Sig_List const &other);
  void remove (Signature const &s);
  void remove_current ();

  int index_of (Signature const *s);
  int index_of (ACE_CString const &s);
  bool hasmore() const;
  Signature const *first();
  Signature const *next();

  bool modified ();
  size_t size() const;

private:
  int size_;
  int capacity_;
  int index_;
  int has_nulls_;
  int modified_;
  Signature ** array_;
};

#endif /* _SIG_LIST_H_ */
