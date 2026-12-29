#ifndef __KEYTYPE_H_
#define __KEYTYPE_H_

// Listing 1 code/ch05
class KeyType
{
public:
  friend bool operator== (KeyType const &, KeyType const &);

  KeyType () = default;
  KeyType (int i) : val_(i) {}
  KeyType (KeyType const&) = default;
  KeyType (KeyType&&) = default;
  KeyType& operator= (KeyType const&) = default;
  KeyType& operator= (KeyType&&) = default;
  operator int() const { return val_; };

private:
  int val_ {};
};

bool operator == (KeyType const& a, KeyType const& b)
{
  return (a.val_ == b.val_);
}
// Listing 1

#endif /* __KEYTYPE_H_ */
