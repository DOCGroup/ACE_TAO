#ifndef JAWS_ASSOC_ARRAY_H
#define JAWS_ASSOC_ARRAY_H

template <class KEY, class DATA> class JAWS_Assoc_Array_Iterator;

template <class KEY, class DATA>
class JAWS_Assoc_Array
{
friend class JAWS_Assoc_Array_Iterator<KEY, DATA>;

public:
  JAWS_Assoc_Array (int maxsize = 1024);
  ~JAWS_Assoc_Array ();
  JAWS_Assoc_Array (JAWS_Assoc_Array const &) = delete;
  JAWS_Assoc_Array (JAWS_Assoc_Array &&) = delete;
  JAWS_Assoc_Array &operator= (JAWS_Assoc_Array const &) = delete;
  JAWS_Assoc_Array &operator= (JAWS_Assoc_Array &&) = delete;

  /// Return the index from @c find_i() for @a k.
  int index (KEY const &k);

  /// Return the data associated with key k, or nullptr if not found.
  DATA * find (KEY const &k);

  /// Return the data at index i, or nullptr if the index is invalid.
  DATA * find_by_index (int i);

  /// Insert copies of the key and data and return the inserted data, or
  /// nullptr on error. If the key already exists, return its existing data.
  DATA * insert (KEY const &k, DATA const &d);

  /// Remove and destroy the item for key k. Return 1 if removed, 0 if not
  /// found, or -1 on error.
  int remove (KEY const &k);

  /// Destroy all keys and associated data.
  void clear ();
  // Destroys all keys and associated data.

protected:
  /// Return the matching index, an available insertion index, or maxsize_ if
  /// the table is full.
  int find_i (KEY const &k);
  // If k points to an associated data item, then this function
  // returns the index into the arrays that hold it.  Otherwise, it
  // returns an index suitable to insert the item.  If the item is not
  // found and the table is full, maxsize_ is returned.

private:
  KEY **k_array_;
  DATA **d_array_;
  int maxsize_;
};

template <class KEY, class DATA>
class JAWS_Assoc_Array_Iterator
{
public:
  JAWS_Assoc_Array_Iterator (const JAWS_Assoc_Array<KEY, DATA> &aa);
  ~JAWS_Assoc_Array_Iterator ();
  JAWS_Assoc_Array_Iterator (JAWS_Assoc_Array_Iterator &&) = delete;
  JAWS_Assoc_Array_Iterator &operator= (JAWS_Assoc_Array_Iterator &&) = delete;

  KEY * key () const;
  DATA * data () const;

  int first ();
  int last ();
  int next ();
  int previous ();
  bool is_done () const;

private:
  // declare private and do not define: explicitly
  // prevent assignment and copy construction of iterators
  JAWS_Assoc_Array_Iterator (JAWS_Assoc_Array_Iterator<KEY, DATA> const &);
  void operator= (JAWS_Assoc_Array_Iterator<KEY, DATA> const &);

private:
  JAWS_Assoc_Array<KEY, DATA> const &aa_;

  /// Index of the current item.
  int i_;

  /// Index of the next item.
  int j_;
};

#include "JAWS/Assoc_Array.cpp"

#endif /* !defined (JAWS_ASSOC_ARRAY_H) */
