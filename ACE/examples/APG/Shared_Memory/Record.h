/**
 * Sample code from The ACE Programmer's Guide,
 * copyright 2003 Addison-Wesley. All Rights Reserved.
 */

#ifndef __RECORD_H_
#define __RECORD_H_

#include "ace/OS_NS_string.h"
#include <cstring>
#include <memory>
#include <limits>
#include "ace/Based_Pointer_T.h"

// Listing 11 code/ch17
class Record
{
public:
  static constexpr size_t end_id = (std::numeric_limits<size_t>::max) ();
  Record () = default;
  ~Record () = default;

  Record (Record const &rec)
    : id1_(rec.id1_), id2_(rec.id2_)
  {
    std::strcpy (recName_, rec.name_);
    this->name_ = recName_;
  }
  Record &operator= (Record const &rec)
  {
    if (this != std::addressof (rec))
      {
        this->id1_ = rec.id1_;
        this->id2_ = rec.id2_;
        std::strcpy (this->recName_, rec.name_);
        this->name_ = this->recName_;
      }
    return *this;
  }
  Record (size_t id1, size_t id2, char *name)
    : id1_(id1), id2_(id2)
  {
    std::strcpy (recName_, name);
    this->name_ = recName_;
  }
  char *name () { return recName_; }
  size_t id1 () const { return id1_; }
  size_t id2 () const { return id2_; }

private:
  size_t id1_ {};
  size_t id2_ {};
  char recName_[128] {};
  ACE_Based_Pointer_Basic<char> name_;
};
// Listing 11

#endif /* __RECORD_H_ */
