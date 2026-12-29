#ifndef NAME_BINDING_H
#define NAME_BINDING_H

#include "ace/OS_NS_stdlib.h"
#include "ace/OS_NS_string.h"
#include "ace/Name_Space.h"
#include <memory>

// Listing 1 code/ch21
class Name_Binding
{
public:
  Name_Binding (Name_Binding const &) = delete;
  Name_Binding (Name_Binding &&) = delete;
  Name_Binding &operator= (Name_Binding const &) = delete;
  Name_Binding &operator= (Name_Binding &&) = delete;
  Name_Binding (ACE_Name_Binding *entry)
  {
    this->name_ = entry->name_.char_rep ();
    this->value_ = entry->value_.char_rep ();
    this->type_ = ACE_OS::strdup (entry->type_);
  }

  Name_Binding (ACE_NS_WString const &n,
                ACE_NS_WString const &v,
                char const *t)
  {
    this->name_ = n.char_rep ();
    this->value_ = v.char_rep ();
    this->type_ = ACE_OS::strdup (t);
  }

  ~Name_Binding ()
  {
    delete[] this->name_;
    delete[] this->value_;
    ACE_OS::free (const_cast<char*> (this->type_));
    this->type_ = 0;
  }

  char *name ()
  { return this->name_; }

  char *value ()
  { return this->value_; }

  char const *type ()
  { return this->type_; }

  int int_value ()
  { return ACE_OS::atoi (this->value ()); }

private:
  char *name_;
  char *value_;
  char *type_;
};

using Name_Binding_Ptr = std::unique_ptr<Name_Binding>;
// Listing 1

#endif /* NAME_BINDING_H */
