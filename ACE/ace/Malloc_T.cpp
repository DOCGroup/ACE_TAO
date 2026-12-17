#ifndef ACE_MALLOC_T_CPP
#define ACE_MALLOC_T_CPP

#include "ace/Malloc_T.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if !defined (__ACE_INLINE__)
#include "ace/Malloc_T.inl"
#endif /* __ACE_INLINE__ */

#include "ace/ACE.h"
#include "ace/OS_NS_string.h"
#include <cstring>
#include <memory>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

template <class T, class ACE_LOCK>
ACE_Cached_Allocator<T, ACE_LOCK>::ACE_Cached_Allocator (size_t n_chunks)
  : pool_ (nullptr),
    free_list_ (ACE_PURE_FREE_LIST)
{
  // To maintain alignment requirements, make sure that each element
  // inserted into the free list is aligned properly for the platform.
  // Since the memory is allocated as a char[], the compiler won't help.
  // To make sure enough room is allocated, round up the size so that
  // each element starts aligned.
  //
  // NOTE - this would probably be easier by defining pool_ as a pointer
  // to T and allocating an array of them (the compiler would probably
  // take care of the alignment for us), but then the ACE_NEW below would
  // require a default constructor on T - a requirement that is not in
  // previous versions of ACE
  size_t chunk_size = sizeof (T);
  chunk_size = ACE_MALLOC_ROUNDUP (chunk_size, ACE_MALLOC_ALIGN);
#if defined (ACE_HAS_ALLOC_HOOKS)
  ACE_ALLOCATOR (this->pool_,
                 static_cast<char*>(ACE_Allocator::instance()->malloc(sizeof(char) * n_chunks * chunk_size)));
#else
  ACE_NEW (this->pool_,
           char[n_chunks * chunk_size]);
#endif /* ACE_HAS_ALLOC_HOOKS */

  for (size_t c = 0;
       c < n_chunks;
       c++)
    {
      void* placement = this->pool_ + c * chunk_size;
      this->free_list_.add (new (placement) ACE_Cached_Mem_Pool_Node<T>);
    }
  // Put into free list using placement constructor, no real memory
  // allocation in the above <new>.
}

template <class T, class ACE_LOCK>
ACE_Cached_Allocator<T, ACE_LOCK>::~ACE_Cached_Allocator ()
{
#if defined (ACE_HAS_ALLOC_HOOKS)
  ACE_Allocator::instance()->free (this->pool_);
#else
  delete [] this->pool_;
#endif /* ACE_HAS_ALLOC_HOOKS */
}

ACE_ALLOC_HOOK_DEFINE_Tcc(ACE_Cached_Allocator)

template <class T, class ACE_LOCK> void *
ACE_Cached_Allocator<T, ACE_LOCK>::malloc (size_t nbytes)
{
  // Check if size requested fits within pre-determined size.
  if (nbytes > sizeof (T))
    {
      return nullptr;
    }

  ACE_Cached_Mem_Pool_Node<T> *allocated = this->free_list_.remove ();
  return allocated == nullptr ? nullptr : allocated->addr();
}

template <class T, class ACE_LOCK> void *
ACE_Cached_Allocator<T, ACE_LOCK>::calloc (size_t nbytes,
                                           char initial_value)
{
  // Check if size requested fits within pre-determined size.
  if (nbytes > sizeof (T))
    {
      return nullptr;
    }

  ACE_Cached_Mem_Pool_Node<T> *allocated = this->free_list_.remove ();
  void *ptr = allocated == nullptr ? nullptr : allocated->addr();
  if (ptr != nullptr)
    {
      ACE_OS::memset (ptr, initial_value, sizeof (T));
    }
  return ptr;
}

template <class T, class ACE_LOCK> void *
ACE_Cached_Allocator<T, ACE_LOCK>::calloc (size_t,
                                           size_t,
                                           char)
{
  ACE_NOTSUP_RETURN (nullptr);
}

template <class T, class ACE_LOCK> void
ACE_Cached_Allocator<T, ACE_LOCK>::free (void * ptr)
{
  if (ptr != nullptr)
    {
      this->free_list_.add (static_cast<ACE_Cached_Mem_Pool_Node<T> *> (ptr)) ;
    }
}

template <class ACE_LOCK>
ACE_Dynamic_Cached_Allocator<ACE_LOCK>::ACE_Dynamic_Cached_Allocator
  (size_t n_chunks, size_t chunk_size)
    : pool_ (nullptr),
      free_list_ (ACE_PURE_FREE_LIST),
      chunk_size_ (chunk_size)
{
  ACE_ASSERT (chunk_size > 0);
  chunk_size = ACE_MALLOC_ROUNDUP (chunk_size, ACE_MALLOC_ALIGN);
  ACE_NEW (this->pool_, char[n_chunks * chunk_size]);

  for (size_t c = 0;
       c < n_chunks;
       c++)
    {
      void *placement = this->pool_ + c * chunk_size;

      this->free_list_.add (new (placement) ACE_Cached_Mem_Pool_Node<char>);
    }
  // Put into free list using placement constructor, no real memory
  // allocation in the above <new>.
}

template <class ACE_LOCK>
ACE_Dynamic_Cached_Allocator<ACE_LOCK>::~ACE_Dynamic_Cached_Allocator ()
{
  delete [] this->pool_;
  this->pool_ = nullptr;
  chunk_size_ = 0;
}

template <class ACE_LOCK> void *
ACE_Dynamic_Cached_Allocator<ACE_LOCK>::malloc (size_t nbytes)
{
  // Check if size requested fits within pre-determined size.
  if (nbytes > chunk_size_)
    {
      return nullptr;
    }

  ACE_Cached_Mem_Pool_Node<char> *allocated = this->free_list_.remove ();
  return allocated == nullptr ? nullptr : allocated->addr();
}

template <class ACE_LOCK> void *
ACE_Dynamic_Cached_Allocator<ACE_LOCK>::calloc (size_t nbytes,
                                                char initial_value)
{
  // Check if size requested fits within pre-determined size.
  if (nbytes > chunk_size_)
    {
      return nullptr;
    }

  ACE_Cached_Mem_Pool_Node<char> *allocated = this->free_list_.remove ();
  void *ptr = allocated == nullptr ? nullptr : allocated->addr();
  if (ptr != nullptr)
    {
      ACE_OS::memset (ptr, initial_value, chunk_size_);
    }
  return ptr;
}

template <class ACE_LOCK> void *
ACE_Dynamic_Cached_Allocator<ACE_LOCK>::calloc (size_t, size_t, char)
{
  ACE_NOTSUP_RETURN (nullptr);
}

template <class ACE_LOCK> void
ACE_Dynamic_Cached_Allocator<ACE_LOCK>::free (void * ptr)
{
  if (ptr != nullptr)
    {
      this->free_list_.add (static_cast<ACE_Cached_Mem_Pool_Node<char> *> (ptr));
    }
}

template <class ACE_LOCK>
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::ACE_Cascaded_Dynamic_Cached_Allocator
  (size_t initial_n_chunks, size_t chunk_size)
    : initial_n_chunks_ (initial_n_chunks),
      chunk_size_ (chunk_size),
      chunk_sum_ (0)
{
  ACE_ASSERT (this->chunk_size_ > 0);

  comb_alloc_ptr tmp;
  // If ACE_NEW fails, the hierarchy_ will be reconstructed when malloc API is called.
  ACE_NEW (tmp, comb_alloc_type (this->initial_n_chunks_, this->chunk_size_));

  // Consider the exception of vector push_back call.
  std::unique_ptr<comb_alloc_type> smart_ptr (tmp);
  // Has strong exception safety guarantee for call of push_back.
  this->hierarchy_.push_back (smart_ptr.get ());

  // Increase the chunk sum if all points having potential risk of exception is passed.
  this->chunk_sum_ += smart_ptr->pool_depth ();

  smart_ptr.release ();
}

template <class ACE_LOCK>
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::~ACE_Cascaded_Dynamic_Cached_Allocator ()
{
  for (size_t h = 0; h < this->hierarchy_.size (); h++)
  {
    delete this->hierarchy_[h];
  }

  this->hierarchy_.clear ();
}

template <class ACE_LOCK> void *
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::malloc (size_t nbytes)
{
  // Check if size requested fits within pre-determined size.
  if (nbytes > this->chunk_size_)
    return nullptr;

  ACE_MT (ACE_GUARD_RETURN (ACE_LOCK, ace_mon, this->mutex_, nullptr));

  size_t const size = this->hierarchy_.size ();
  if (size == 0)
    return nullptr;

  // Only the first and last child allocator maybe has free chunks, the others are empty.
  void* ptr = this->hierarchy_[0]->malloc (nbytes);
  if (ptr != nullptr)
    return ptr;

  // The code will possibly be optimized by compiler when using const var.
  size_t const lastAllocatorPos = size - 1;
  if (lastAllocatorPos > 0)
  {
    ptr = this->hierarchy_[lastAllocatorPos]->malloc (nbytes);
    if (ptr != nullptr)
      return ptr;
  }

  // Need alloc a new child allocator.
  comb_alloc_ptr tmp;
  ACE_NEW_RETURN (tmp, comb_alloc_type (this->initial_n_chunks_ * (1 << size),
                  this->chunk_size_),
                  nullptr);

  // Consider the exception of vector push_back call.
  std::unique_ptr<comb_alloc_type> smart_ptr (tmp);
  // Has strong exception safety guarantee for call of push_back.
  this->hierarchy_.push_back (smart_ptr.get ());

  // Increase the chunk sum if all points having potential risk of exception is passed.
  this->chunk_sum_ += smart_ptr->pool_depth ();
  ptr = smart_ptr->malloc (nbytes);
  smart_ptr.release ();

  return ptr;
}

template <class ACE_LOCK> void *
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::calloc (size_t nbytes,
                                                char initial_value)
{
  // Check if size requested fits within pre-determined size.
  if (nbytes > this->chunk_size_)
    return nullptr;

  // No need any lock.
  void *ptr = malloc(nbytes);
  if (ptr != nullptr)
    ACE_OS::memset (ptr, initial_value, this->chunk_size_);

  return ptr;
}

template <class ACE_LOCK> void *
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::calloc (size_t, size_t, char)
{
  ACE_NOTSUP_RETURN (nullptr);
}

template <class ACE_LOCK> void
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::free (void * ptr)
{
  if (ptr == nullptr)
    return;

  ACE_MT (ACE_GUARD (ACE_LOCK, ace_mon, this->mutex_));

  ACE_ASSERT (this->hierarchy_.size () > 0);

  // Use first allocator as a free chunk manager for all allocators when chunk freed.
  if (this->hierarchy_.size () != 0)
    this->hierarchy_[0]->free (ptr);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::remove ()
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::bind (const char *, void *, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::trybind (const char *, void *&)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::find (const char *, void *&)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::find (const char *)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::unbind (const char *)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::unbind (const char *, void *&)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::sync (ssize_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::sync (void *, size_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::protect (ssize_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> int
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::protect (void *, size_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK> size_t
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::pool_depth ()
{
  ACE_MT (ACE_GUARD_RETURN (ACE_LOCK, ace_mon, this->mutex_, 0));

  size_t const size = this->hierarchy_.size ();
  if (size == 0)
    return 0;

  // Only the first and last child allocator maybe has non-zero value, the others have zero value.
  size_t pool_depth = this->hierarchy_[0]->pool_depth ();

  if (size > 1)
    pool_depth += this->hierarchy_[size - 1]->pool_depth ();

  return pool_depth;
}

template <class ACE_LOCK> void
ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Cascaded_Dynamic_Cached_Allocator<ACE_LOCK>::dump");

  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("initial_n_chunks_ = %u\n"), this->initial_n_chunks_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("chunk_size_ = %u\n"), this->chunk_size_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("chunk_sum_ = %u\n"), this->chunk_sum_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("hierarchy_ size = %u\n"), this->hierarchy_.size ()));

  for (size_t h = 0; h < this->hierarchy_.size (); h++)
  {
    this->hierarchy_[h]->dump ();
    ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("\n")));
  }

  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

template <class ACE_LOCK>
ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::ACE_Cascaded_Multi_Size_Based_Allocator
(size_t initial_n_chunks, size_t initial_chunk_size, size_t min_initial_n_chunks)
  : initial_n_chunks_ (initial_n_chunks),
    min_initial_n_chunks_ (min_initial_n_chunks),
    initial_chunk_size_ (initial_chunk_size)
{
  ACE_ASSERT (this->initial_chunk_size_ > 0);

  comb_alloc_ptr tmp;
  // If ACE_NEW fails, the hierarchy_ will be reconstructed when malloc API is called.
  // Notice: need one octet to record hierarchy pos.
  ACE_NEW (tmp, comb_alloc_type (this->initial_n_chunks_,
                                 this->initial_chunk_size_ + sizeof(comb_chunk_header_type))
          );

  // Consider the exception of vector push_back call.
  std::unique_ptr<comb_alloc_type> smart_ptr (tmp);
  this->hierarchy_.push_back (smart_ptr.get ());

  smart_ptr.release ();
}

template <class ACE_LOCK>
ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::~ACE_Cascaded_Multi_Size_Based_Allocator ()
{
  for (size_t h = 0; h < this->hierarchy_.size (); h++)
  {
    if (this->hierarchy_[h] != nullptr)
      delete this->hierarchy_[h];
  }

  this->hierarchy_.clear ();
}

template <class ACE_LOCK>
void* ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::malloc (size_t nbytes)
{
  // Will be assigned by lately Binary Search process.
  size_t chunk_size;

  // Use Binary Search to find minimal pos that value is bigger than nbytes.
  size_t m = 0;
  size_t l = 0;
  size_t h = this->hierarchy_.size ();

  while (l <= h)
  {
    m = (l + h) / 2;
    chunk_size = this->initial_chunk_size_ << m;

    if (chunk_size >= nbytes)
    {
      // End loop.
      if (m == 0)
        break;

      h = m - 1;
    }
    else
    {
      l = m + 1;
    }
  }

  // Not in hierarchy or less than nbytes when Binary Search.
  while (chunk_size < nbytes)
  {
    // Equal to this->initial_chunk_size_ << (m + 1).
    chunk_size <<= 1;
    ++m;
  }

  if (m > ACE_OCTET_MAX)
    return nullptr;

  ACE_MT (ACE_GUARD_RETURN (ACE_LOCK, ace_mon, this->mutex_, nullptr));

  if (m < this->hierarchy_.size () && this->hierarchy_[m] != nullptr)
  {
    void *ptr = this->hierarchy_[m]->malloc(nbytes);
    if (ptr == nullptr)
      return nullptr;

    *static_cast<comb_chunk_header_type*> (ptr) = static_cast<comb_chunk_header_type> (m);
    return static_cast<comb_chunk_header_type*> (ptr) + 1;
  }

  // The found pos maybe nullptr or beyond the current hierarchy_ size.
  if (m >= this->hierarchy_.size ())
  {
    // Has strong exception safety guarantee for call of resize, maybe throw.
    this->hierarchy_.resize (m + 1, nullptr);
  }

  size_t const reinitial_n_chunks = this->initial_n_chunks_ >> m;
  comb_alloc_ptr newly_alloc;
  // Notice: need one octet to record hierarchy pos.
  ACE_NEW_RETURN (newly_alloc,
                  comb_alloc_type (reinitial_n_chunks > this->min_initial_n_chunks_ ? reinitial_n_chunks : this->min_initial_n_chunks_,
                                   chunk_size + sizeof(comb_chunk_header_type)),
                  nullptr);

  this->hierarchy_[m] = newly_alloc;
  void *ptr = newly_alloc->malloc (nbytes);
  if (ptr == nullptr)
    return nullptr;

  *static_cast<comb_chunk_header_type*> (ptr) = static_cast<comb_chunk_header_type> (m);
  return static_cast<comb_chunk_header_type*> (ptr) + 1;
}

template <class ACE_LOCK>
void* ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::calloc (size_t nbytes, char initial_value)
{
  // No need any lock.
  void *ptr = malloc (nbytes);
  if (ptr != nullptr)
    ACE_OS::memset (ptr, initial_value, nbytes);

  return ptr;
}

template <class ACE_LOCK>
void* ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::calloc (size_t, size_t, char)
{
  ACE_NOTSUP_RETURN (nullptr);
}

template <class ACE_LOCK>
void ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::free (void* ptr)
{
  if (ptr == nullptr)
    return;

  ACE_MT (ACE_GUARD (ACE_LOCK, ace_mon, this->mutex_));

  ACE_ASSERT (this->hierarchy_.size () > 0);

  void* const hdr_ptr = static_cast<comb_chunk_header_type*> (ptr) - 1;
  size_t const h      = *static_cast<comb_chunk_header_type*> (hdr_ptr);

  if (h < this->hierarchy_.size () && this->hierarchy_[h] != nullptr)
    this->hierarchy_[h]->free (hdr_ptr);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::remove ()
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::bind (const char*, void*, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::trybind (const char*, void*&)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::find (const char*, void*&)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::find (const char*)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::unbind (const char*)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::unbind (const char*, void*&)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::sync (ssize_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::sync (void*, size_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::protect (ssize_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
int ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::protect (void*, size_t, int)
{
  ACE_NOTSUP_RETURN (-1);
}

template <class ACE_LOCK>
size_t ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::pool_depth ()
{
  ACE_MT (ACE_GUARD_RETURN (ACE_LOCK, ace_mon, this->mutex_, 0));

  size_t pool_depth = 0;

  for (size_t h = 0; h < this->hierarchy_.size (); h++)
  {
    if (this->hierarchy_[h] != nullptr)
      pool_depth += this->hierarchy_[h]->pool_depth ();
  }

  return pool_depth;
}

template <class ACE_LOCK>
size_t ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::pool_sum ()
{
  ACE_MT (ACE_GUARD_RETURN (ACE_LOCK, ace_mon, this->mutex_, 0));

  size_t pool_sum = 0;

  for (size_t h = 0; h < this->hierarchy_.size (); h++)
  {
    if (this->hierarchy_[h] != nullptr)
      pool_sum += this->hierarchy_[h]->pool_sum ();
  }

  return pool_sum;
}

template <class ACE_LOCK>
void ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::dump () const
{
#if defined(ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Cascaded_Multi_Size_Based_Allocator<ACE_LOCK>::dump");

  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("initial_n_chunks_ = %u\n"), this->initial_n_chunks_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("min_initial_n_chunks_ = %u\n"), this->min_initial_n_chunks_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("chunk_size_ = %u\n"), this->initial_chunk_size_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("hierarchy_ size = %u\n"), this->hierarchy_.size ()));

  for (size_t h = 0; h < this->hierarchy_.size (); h++)
  {
    if (this->hierarchy_[h] != nullptr)
    {
      this->hierarchy_[h]->dump ();
      ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("\n")));
    }
  }

  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

ACE_ALLOC_HOOK_DEFINE_Tmcc (ACE_Malloc_T)

template <class MALLOC> void *
ACE_Allocator_Adapter<MALLOC>::malloc (size_t nbytes)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::malloc");
  return this->allocator_.malloc (nbytes);
}

template <class MALLOC> void *
ACE_Allocator_Adapter<MALLOC>::calloc (size_t nbytes,
                                       char initial_value)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::calloc");
  return this->allocator_.calloc (nbytes, initial_value);
}

template <class MALLOC> void *
ACE_Allocator_Adapter<MALLOC>::calloc (size_t n_elem,
                                       size_t elem_size,
                                       char initial_value)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::calloc");
  return this->allocator_.calloc (n_elem, elem_size, initial_value);
}

template <class MALLOC> MALLOC &
ACE_Allocator_Adapter<MALLOC>::alloc ()
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::allocator");
  return this->allocator_;
}

template <class MALLOC> void
ACE_Allocator_Adapter<MALLOC>::free (void *ptr)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::free");
  this->allocator_.free (ptr);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::remove ()
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::remove");
  return this->allocator_.remove ();
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::trybind (char const *name,
                                        void *&pointer)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::trybind");
  return this->allocator_.trybind (name, pointer);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::bind (char const *name,
                                     void *pointer,
                                     int duplicates)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::bind");
  return this->allocator_.bind (name, pointer, duplicates);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::find (char const *name,
                                     void *&pointer)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::find");
  return this->allocator_.find (name, pointer);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::find (char const *name)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::find");
  return this->allocator_.find (name);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::unbind (char const *name, void *&pointer)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::unbind");
  return this->allocator_.unbind (name, pointer);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::unbind (char const *name)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::unbind");
  return this->allocator_.unbind (name);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::sync (ssize_t len, int flags)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::sync");
  return this->allocator_.sync (len, flags);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::sync (void *addr, size_t len, int flags)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::sync");
  return this->allocator_.sync (addr, len, flags);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::protect (ssize_t len, int flags)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::protect");
  return this->allocator_.protect (len, flags);
}

template <class MALLOC> int
ACE_Allocator_Adapter<MALLOC>::protect (void *addr, size_t len, int flags)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::protect");
  return this->allocator_.protect (addr, len, flags);
}

template <class MALLOC>
ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter (char const *pool_name)
  : allocator_ (ACE_TEXT_CHAR_TO_TCHAR (pool_name))
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter");
}

template <class MALLOC>
ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter (
  char const *pool_name,
  char const *lock_name,
  MEMORY_POOL_OPTIONS options)
    : allocator_ (ACE_TEXT_CHAR_TO_TCHAR (pool_name),
                  ACE_TEXT_CHAR_TO_TCHAR (lock_name),
                  options)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter");
}

#if defined (ACE_HAS_WCHAR)
template <class MALLOC>
ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter (wchar_t const *pool_name)
  : allocator_ (ACE_TEXT_WCHAR_TO_TCHAR (pool_name))
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter");
}

template <class MALLOC>
ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter (
  wchar_t const *pool_name,
  wchar_t const *lock_name,
  MEMORY_POOL_OPTIONS options)
    : allocator_ (ACE_TEXT_WCHAR_TO_TCHAR (pool_name),
                  ACE_TEXT_WCHAR_TO_TCHAR (lock_name),
                  options)
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::ACE_Allocator_Adapter");
}
#endif /* ACE_HAS_WCHAR */

template <class MALLOC>
ACE_Allocator_Adapter<MALLOC>::~ACE_Allocator_Adapter ()
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::~ACE_Allocator_Adapter");
}

#if defined (ACE_HAS_MALLOC_STATS)
template <class MALLOC> void
ACE_Allocator_Adapter<MALLOC>::print_stats () const
{
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::print_stats");
  this->allocator_.print_stats ();
}
#endif /* ACE_HAS_MALLOC_STATS */

template <class MALLOC> void
ACE_Allocator_Adapter<MALLOC>::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Allocator_Adapter<MALLOC>::dump");
  this->allocator_.dump ();
#endif /* ACE_HAS_DUMP */
}

ACE_ALLOC_HOOK_DEFINE_Tt(ACE_Allocator_Adapter)

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::dump");

  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  this->memory_pool_.dump ();
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("cb_ptr_ = %@\n"), this->cb_ptr_));
  this->cb_ptr_->dump ();
#if defined (ACE_HAS_MALLOC_STATS)
  if (this->cb_ptr_ != nullptr)
    {
      this->cb_ptr_->malloc_stats_.dump ();
    }
#endif /* ACE_HAS_MALLOC_STATS */
  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

#if defined (ACE_HAS_MALLOC_STATS)

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::print_stats () const
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::print_stats");
  ACE_GUARD (ACE_LOCK, ace_mon, *this->lock_);

  if (this->cb_ptr_ == nullptr)
    {
      return;
    }
  this->cb_ptr_->malloc_stats_.dump ();
  ACELIB_DEBUG ((LM_DEBUG,
              ACE_TEXT ("(%P|%t) contents of freelist:\n")));

  for (MALLOC_HEADER *currp = this->cb_ptr_->freep_->next_block_;
       ;
       currp = currp->next_block_)
    {
      ACELIB_DEBUG ((LM_DEBUG,
                  ACE_TEXT ("(%P|%t) ptr = %@, MALLOC_HEADER units = %d, byte units = %d\n"),
                  currp,
                  currp->size_,
                  currp->size_ * sizeof (MALLOC_HEADER)));
      if (currp == this->cb_ptr_->freep_)
        {
          break;
        }
    }
}
#endif /* ACE_HAS_MALLOC_STATS */

// Put <ptr> in the free list (locked version).

template<ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::free (void *ptr)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::free");
  ACE_GUARD (ACE_LOCK, ace_mon, *this->lock_);

  this->shared_free (ptr);
}

// This function is called by the ACE_Malloc_T constructor to initialize
// the memory pool.  The first time in it allocates room for the
// control block (as well as a chunk of memory, depending on
// rounding...).  Depending on the type of <MEM_POOL> (i.e., shared
// vs. local) subsequent calls from other processes will only
// initialize the control block pointer.
template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::open ()
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::open");
  ACE_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  size_t rounded_bytes = 0;
  int first_time = 0;

  this->cb_ptr_ = (ACE_CB *)
    this->memory_pool_.init_acquire (sizeof *this->cb_ptr_,
                                     rounded_bytes,
                                     first_time);
  if (this->cb_ptr_ == nullptr)
    {
      ACELIB_ERROR_RETURN ((LM_ERROR,
                         ACE_TEXT ("(%P|%t) %p\n"),
                         ACE_TEXT ("init_acquire failed")),
                        -1);
    }
  else if (first_time)
    {
      // ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("(%P|%t) first time in, control block = %@\n"), this->cb_ptr_));

      MALLOC_HEADER::init_ptr (&this->cb_ptr_->freep_,
                               &this->cb_ptr_->base_,
                               this->cb_ptr_);

      MALLOC_HEADER::init_ptr (&this->cb_ptr_->freep_->next_block_,
                               this->cb_ptr_->freep_,
                               this->cb_ptr_);

      NAME_NODE::init_ptr (&this->cb_ptr_->name_head_,
                           nullptr,
                           this->cb_ptr_);

      this->cb_ptr_->freep_->size_ = 0;
      this->cb_ptr_->ref_counter_ = 1;

      if (rounded_bytes > (sizeof *this->cb_ptr_ + sizeof (MALLOC_HEADER)))
        {
          // If we've got any extra space at the end of the control
          // block, then skip past the dummy <MALLOC_HEADER> to
          // point at the first free block.
          MALLOC_HEADER *p = ((MALLOC_HEADER *) (this->cb_ptr_->freep_)) + 1;

          MALLOC_HEADER::init_ptr (&p->next_block_,
                                   nullptr,
                                   this->cb_ptr_);

          p->size_ = (rounded_bytes - sizeof *this->cb_ptr_) / sizeof (MALLOC_HEADER);

          ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.nchunks_);
          ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.nblocks_);
          ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.ninuse_);

          // Insert the newly allocated chunk of memory into the free
          // list.  Add "1" to skip over the <MALLOC_HEADER> when
          // freeing the pointer.
          this->shared_free (p + 1);
        }
    }
  else
    {
      ++this->cb_ptr_->ref_counter_;
    }
  return 0;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T (ACE_TCHAR const *pool_name)
  : cb_ptr_ (0),
    memory_pool_ (pool_name),
    bad_flag_ (0)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T");
  this->lock_ = ACE_Malloc_Lock_Adapter_T<ACE_LOCK> ()(pool_name);
  if (this->lock_ != nullptr)
    {
      this->delete_lock_ = true;

      this->bad_flag_ = this->open ();

      if (this->bad_flag_ == -1)
        {
          ACELIB_ERROR ((LM_ERROR,
                      ACE_TEXT ("%p\n"),
                      ACE_TEXT ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T")));
        }
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T (ACE_TCHAR const *pool_name,
                                                              ACE_TCHAR const *lock_name,
                                                              ACE_MEM_POOL_OPTIONS const *options)
  : cb_ptr_ (0),
    memory_pool_ (pool_name, options),
    bad_flag_ (0)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T");
  // Use pool_name for lock_name if lock_name not passed.
  ACE_TCHAR const *name = lock_name ? lock_name : pool_name;
  this->lock_ = ACE_Malloc_Lock_Adapter_T<ACE_LOCK> ()(name);
  if (this->lock_ != nullptr)
    {
      this->delete_lock_ = true;

      this->bad_flag_ = this->open ();
      if (this->bad_flag_ == -1)
        {
          ACELIB_ERROR ((LM_ERROR,
                      ACE_TEXT ("%p\n"),
                      ACE_TEXT ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T")));
        }
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T (ACE_TCHAR const *pool_name,
                                                              ACE_MEM_POOL_OPTIONS const *options,
                                                              ACE_LOCK *lock)
  : cb_ptr_ (0),
    memory_pool_ (pool_name, options),
    lock_ (lock),
    delete_lock_ (false),
    bad_flag_ (0)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T");

  if (lock == nullptr)
    {
      this->bad_flag_ = -1;
      errno = EINVAL;
      return;
    }

  this->bad_flag_ = this->open ();
  if (this->bad_flag_ == -1)
    {
      ACELIB_ERROR ((LM_ERROR,
                  ACE_TEXT ("%p\n"),
                  ACE_TEXT ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_T")));
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::~ACE_Malloc_T ()
{
  ACE_TRACE ("ACE_Malloc_T<MEM_POOL>::~ACE_Malloc_T<MEM_POOL>");
  if (this->delete_lock_)
    {
      delete this->lock_;
      this->lock_ = nullptr;
    }
}

// Clean up the resources allocated by ACE_Malloc_T.
template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::remove ()
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::remove");
  // ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("(%P|%t) destroying ACE_Malloc_T\n")));

#if defined (ACE_HAS_MALLOC_STATS)
  this->print_stats ();
#endif /* ACE_HAS_MALLOC_STATS */

  // Remove the ACE_LOCK.
  if (this->delete_lock_)
    {
      this->lock_->remove ();
    }

  // Give the memory pool a chance to release its resources.
  int const result = this->memory_pool_.release ();

  // Reset this->cb_ptr_ as it is no longer valid.
  // There's also no need to keep the reference counter as the
  // underlying memory pool has been destroyed.
  // Also notice that we are leaving the decision of removing
  // the pool to users so they can map to the same mmap file
  // again.
  this->cb_ptr_ = nullptr;

  return result;
}

// General-purpose memory allocator.  Assumes caller holds the locks.

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void *
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_malloc (size_t nbytes)
{
#if !defined (ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS)
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_malloc");
#endif /* !ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS */

  if (this->cb_ptr_ == nullptr)
    {
      return nullptr;
    }

  // Round up request to a multiple of the MALLOC_HEADER size.
  size_t const nunits =
    (nbytes + sizeof (MALLOC_HEADER) - 1) / sizeof (MALLOC_HEADER)
    + 1; // Add one for the <MALLOC_HEADER> itself.

  MALLOC_HEADER *prevp {};
  MALLOC_HEADER *currp {};

  ACE_SEH_TRY
    {
      // Begin the search starting at the place in the freelist where the
      // last block was found.
      prevp = this->cb_ptr_->freep_;
      currp = prevp->next_block_;
    }
#if defined (ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS)
  ACE_SEH_EXCEPT (this->memory_pool_.seh_selector (GetExceptionInformation ()))
    {
      currp = prevp->next_block_;
    }
#endif /* ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS */

  // Search the freelist to locate a block of the appropriate size.

  while (1)

    // *Warning* Do not use "continue" within this while-loop.

    {
      ACE_SEH_TRY
        {
          if (currp->size_ >= nunits) // Big enough
            {
              ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.ninuse_);
              if (currp->size_ == nunits)
                // Exact size, just update the pointers.
                prevp->next_block_ = currp->next_block_;
              else
                {
                  // Remaining chunk is larger than requested block, so
                  // allocate at tail end.
                  ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.nblocks_);
                  currp->size_ -= nunits;
                  currp += currp->size_;
                  MALLOC_HEADER::init_ptr (&currp->next_block_,
                                           nullptr,
                                           this->cb_ptr_);
                  currp->size_ = nunits;
                }
              this->cb_ptr_->freep_ = prevp;

              // Skip over the MALLOC_HEADER when returning pointer.
              return currp + 1;
            }
          else if (currp == static_cast<MALLOC_HEADER *> (this->cb_ptr_->freep_))
            {
              // We've wrapped around freelist without finding a
              // block.  Therefore, we need to ask the memory pool for
              // a new chunk of bytes.

              size_t chunk_bytes = 0;

              currp = (MALLOC_HEADER *)
                this->memory_pool_.acquire (nunits * sizeof (MALLOC_HEADER),
                                            chunk_bytes);
              void *remap_addr = this->memory_pool_.base_addr ();
              if (remap_addr != nullptr)
                {
                  this->cb_ptr_ = static_cast<ACE_CB *> (remap_addr);
                }

              if (currp != nullptr)
                {
                  ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.nblocks_);
                  ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.nchunks_);
                  ACE_MALLOC_STATS (++this->cb_ptr_->malloc_stats_.ninuse_);

                  MALLOC_HEADER::init_ptr (&currp->next_block_,
                                           nullptr,
                                           this->cb_ptr_);
                  // Compute the chunk size in MALLOC_HEADER units.
                  currp->size_ = chunk_bytes / sizeof (MALLOC_HEADER);

                  // Insert the newly allocated chunk of memory into the
                  // free list.  Add "1" to skip over the
                  // <MALLOC_HEADER> when freeing the pointer since
                  // the first thing <free> does is decrement by this
                  // amount.
                  this->shared_free (currp + 1);
                  currp = this->cb_ptr_->freep_;
                }
              else
                {
                  return nullptr;
                }
                // Shouldn't do this here because of errors with the wchar ver
                // This is because ACELIB_ERROR_RETURN converts the __FILE__ to
                // wchar before printing out.  The compiler will complain
                // about this since a destructor would present in a SEH block
                //ACELIB_ERROR_RETURN ((LM_ERROR,
                //                   ACE_TEXT ("(%P|%t) %p\n"),
                //                   ACE_TEXT ("malloc")),
                //                  0);
            }
          prevp = currp;
          currp = currp->next_block_;
        }
      ACE_SEH_EXCEPT (this->memory_pool_.seh_selector (GetExceptionInformation ()))
        {
        }
    }
  ACE_NOTREACHED (return nullptr;)
}

// General-purpose memory allocator.

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void *
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::malloc (size_t nbytes)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::malloc");
  ACE_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, nullptr);

  return this->shared_malloc (nbytes);
}

// General-purpose memory allocator.

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void *
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::calloc (size_t nbytes,
                                                        char initial_value)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::calloc");
  void *ptr = this->malloc (nbytes);

  if (ptr != nullptr)
    {
      ACE_OS::memset (ptr, initial_value, nbytes);
    }

  return ptr;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void *
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::calloc (size_t n_elem,
                                                        size_t elem_size,
                                                        char initial_value)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::calloc");

  return this->calloc (n_elem * elem_size, initial_value);
}

// Put block AP in the free list (must be called with locks held!)

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_free (void *ap)
{
#if !defined (ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS)
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_free");
#endif /* ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS */

  if (ap == nullptr || this->cb_ptr_ == nullptr)
    {
      return;
    }

  // Adjust AP to point to the block MALLOC_HEADER
  MALLOC_HEADER *blockp = (static_cast<MALLOC_HEADER *> (ap)) - 1;
  MALLOC_HEADER *currp = this->cb_ptr_->freep_;

  // Search until we find the location where the blocks belongs.  Note
  // that addresses are kept in sorted order.
  ACE_SEH_TRY
    {
      for (;
           blockp <= currp
             || blockp >= static_cast<MALLOC_HEADER *> (currp->next_block_);
           currp = currp->next_block_)
        {
          if (currp >= static_cast<MALLOC_HEADER *> (currp->next_block_)
              && (blockp > currp
                  || blockp < static_cast<MALLOC_HEADER *> (currp->next_block_)))
            // Freed block at the start or the end of the memory pool.
            break;
        }

      // Join to upper neighbor.
      if (blockp + blockp->size_ == static_cast<MALLOC_HEADER *> (currp->next_block_))
        {
          ACE_MALLOC_STATS (--this->cb_ptr_->malloc_stats_.nblocks_);
          blockp->size_ += currp->next_block_->size_;
          blockp->next_block_ = currp->next_block_->next_block_;
        }
      else
        {
          blockp->next_block_ = currp->next_block_;
        }

      // Join to lower neighbor.
      if ((currp + currp->size_) == blockp)
        {
          ACE_MALLOC_STATS (--this->cb_ptr_->malloc_stats_.nblocks_);
          currp->size_ += blockp->size_;
          currp->next_block_ = blockp->next_block_;
        }
      else
        {
          currp->next_block_ = blockp;
        }

      ACE_MALLOC_STATS (--this->cb_ptr_->malloc_stats_.ninuse_);
      this->cb_ptr_->freep_ = currp;
    }
  ACE_SEH_EXCEPT (this->memory_pool_.seh_selector (GetExceptionInformation ()))
    {
    }
}

// No locks held here, caller must acquire/release lock.

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void*
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_find (char const *name)
{
#if !defined (ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS)
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_find");
#endif /* !ACE_HAS_WIN32_STRUCTURED_EXCEPTIONS */

  if (!this->cb_ptr_)
    {
      return nullptr;
    }

  ACE_SEH_TRY
    {
      for (NAME_NODE *node = this->cb_ptr_->name_head_;
           node != nullptr;
           node = node->next_)
        if (std::strcmp (node->name (), name) == 0)
        {
          return node;
        }
    }
  ACE_SEH_EXCEPT (this->memory_pool_.seh_selector (GetExceptionInformation ()))
    {
    }
  return nullptr;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::shared_bind (char const *name,
                                                             void *pointer)
{
  if (!this->cb_ptr_)
    {
      return -1;
    }

  // Combine the two allocations into one to avoid overhead...
  NAME_NODE *new_node {};

  ACE_ALLOCATOR_RETURN (new_node,
                        (NAME_NODE *)
                        this->shared_malloc (sizeof (NAME_NODE) +
                                             std::strlen (name) + 1),
                        -1);
  char *name_ptr = (char *) (new_node + 1);

  // Use operator placement new to insert <new_node> at the head of
  // the linked list of <NAME_NODE>s.
  NAME_NODE *result =
    new (new_node) NAME_NODE (name,
                              name_ptr,
                              reinterpret_cast<char *> (pointer),
                              this->cb_ptr_->name_head_);
  this->cb_ptr_->name_head_ = result;
  return 0;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::trybind (char const *name,
                                                         void *&pointer)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::trybind");
  ACE_WRITE_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  NAME_NODE *node = static_cast<NAME_NODE *> (this->shared_find (name));

  if (node == nullptr)
    // Didn't find it, so insert it.
    return this->shared_bind (name, pointer);

  // Found it, so return a copy of the current entry.
  pointer = (char *) node->pointer_;
  return 1;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::bind (char const *name,
                                                      void *pointer,
                                                      int duplicates)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::bind");
  ACE_WRITE_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  if (duplicates == 0 && this->shared_find (name) != nullptr)
    // If we're not allowing duplicates, then if the name is already
    // present, return 1.
    return 1;

  // If we get this far, either we're allowing duplicates or we didn't
  // find the name yet.
  return this->shared_bind (name, pointer);
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::find (char const *name,
                                                    void *&pointer)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::find");

  ACE_READ_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  NAME_NODE *node = static_cast<NAME_NODE *> (this->shared_find (name));

  if (node == nullptr)
    {
      return -1;
    }

  pointer = (char *) node->pointer_;
  return 0;
}

// Returns a count of the number of available chunks that can hold
// <size> byte allocations.  Function can be used to determine if you
// have reached a water mark. This implies a fixed amount of allocated
// memory.
//
// @param size - the chunk size of that you would like a count of
// @return function returns the number of chunks of the given size
//          that would fit in the currently allocated memory

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> ssize_t
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::avail_chunks (size_t size) const
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::avail_chunks");
  ACE_READ_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  if (this->cb_ptr_ == nullptr)
    {
      return -1;
    }

  size_t count = 0;
  // Avoid dividing by 0...
  size = size == 0 ? 1 : size;
  MALLOC_HEADER *currp = this->cb_ptr_->freep_;

  // Calculate how many will fit in this block.
  do {
    size_t avail_size = currp->size_ == 0 ? 0 : currp->size_ - 1;
    if (avail_size * sizeof (MALLOC_HEADER) >= size)
      {
        count += avail_size * sizeof (MALLOC_HEADER) / size;
      }
    currp = currp->next_block_;
  }
  while (currp != this->cb_ptr_->freep_);

  return count;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::find (char const *name)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::find");
  ACE_READ_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  return this->shared_find (name) == nullptr ? -1 : 0;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::unbind (char const *name, void *&pointer)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::unbind");
  ACE_WRITE_GUARD_RETURN (ACE_LOCK, ace_mon, *this->lock_, -1);

  if (this->cb_ptr_ == nullptr)
    {
      return -1;
    }

  NAME_NODE *prev {};

  for (NAME_NODE *curr = this->cb_ptr_->name_head_;
       curr != nullptr;
       curr = curr->next_)
    {
      if (std::strcmp (curr->name (), name) == 0)
        {
          pointer = (char *) curr->pointer_;

          if (prev == nullptr)
            {
              this->cb_ptr_->name_head_ = curr->next_;
            }
          else
            {
              prev->next_ = curr->next_;
            }

          if (curr->next_)
            {
              curr->next_->prev_ = prev;
            }

          // This will free up both the node and the name due to our
          // clever trick in <bind>!
          this->shared_free (curr);
          return 0;
        }
      prev = curr;
    }

  // Didn't find it, so fail.
  return -1;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::unbind (char const *name)
{
  ACE_TRACE ("ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::unbind");
  void *temp {};
  return this->unbind (name, temp);
}

template <class ACE_LOCK> ACE_LOCK *
ACE_Malloc_Lock_Adapter_T<ACE_LOCK>::operator () (ACE_TCHAR const *name)
{
  ACE_LOCK *p {};
  if (name == nullptr)
    {
      ACE_NEW_RETURN (p, ACE_LOCK (name), nullptr);
    }
  else
    {
      ACE_NEW_RETURN (p, ACE_LOCK (ACE::basename (name,
                                                  ACE_DIRECTORY_SEPARATOR_CHAR)),
                      nullptr);
    }
  return p;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::dump");

  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  this->curr_->dump ();
  this->guard_.dump ();
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("name_ = %C\n"), this->name_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_LIFO_Iterator_T (ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB> &malloc,
                                                                                      char const *name)
  : malloc_ (malloc),
    curr_ (0),
    guard_ (*malloc_.lock_),
    name_ (name != nullptr ? ACE_OS::strdup (name) : nullptr)
{
  ACE_TRACE ("ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_LIFO_Iterator_T");
  // Cheap trick to make code simple.
  // @@ Doug, this looks like trouble...
  NAME_NODE temp;
  this->curr_ = std::addressof (temp);
  this->curr_->next_ = malloc_.cb_ptr_->name_head_;

  this->advance ();
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::~ACE_Malloc_LIFO_Iterator_T ()
{
  ACE_OS::free ((void *) this->name_);
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next (void *&next_entry,
                                                                    char const *&name)
{
  ACE_TRACE ("ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next");

  if (this->curr_ != nullptr)
    {
      next_entry = (char *) this->curr_->pointer_;
      name = this->curr_->name ();
      return 1;
    }
  else
    {
      return 0;
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next (void *&next_entry)
{
  ACE_TRACE ("ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next");

  if (this->curr_ != nullptr)
    {
      next_entry = this->curr_->pointer_;
      return 1;
    }
  else
    {
      return 0;
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::done () const
{
  ACE_TRACE ("ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::done");

  return this->curr_ == nullptr;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::advance ()
{
  ACE_TRACE ("ACE_Malloc_LIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::advance");

  this->curr_ = this->curr_->next_;

  if (this->name_ == nullptr)
    {
      return this->curr_ != nullptr;
    }

  while (this->curr_ != nullptr
         && std::strcmp (this->name_, this->curr_->name ()) != 0)
    {
      this->curr_ = this->curr_->next_;
    }

  return this->curr_ != nullptr;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> void
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::dump () const
{
#if defined (ACE_HAS_DUMP)
  ACE_TRACE ("ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::dump");

  ACELIB_DEBUG ((LM_DEBUG, ACE_BEGIN_DUMP, this));
  this->curr_->dump ();
  this->guard_.dump ();
  ACELIB_DEBUG ((LM_DEBUG, ACE_TEXT ("name_ = %s\n"), this->name_));
  ACELIB_DEBUG ((LM_DEBUG, ACE_END_DUMP));
#endif /* ACE_HAS_DUMP */
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_FIFO_Iterator_T (ACE_Malloc_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB> &malloc,
                                                                                      char const *name)
  : malloc_ (malloc),
    curr_ (0),
    guard_ (*malloc_.lock_),
    name_ (name != nullptr ? ACE_OS::strdup (name) : nullptr)
{
  ACE_TRACE ("ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::ACE_Malloc_FIFO_Iterator");
  // Cheap trick to make code simple.
  // @@ Doug, this looks like trouble...
  NAME_NODE temp;
  this->curr_ = std::addressof (temp);
  this->curr_->next_ = malloc_.cb_ptr_->name_head_;
  this->curr_->prev_ = 0;

  // Go to the first element that was inserted.
  this->start ();
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB>
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::~ACE_Malloc_FIFO_Iterator_T ()
{
  ACE_OS::free ((void *) this->name_);
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next (void *&next_entry,
                                                                    char const *&name)
{
  ACE_TRACE ("ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next");

  if (this->curr_ != nullptr)
    {
      next_entry = (char *) this->curr_->pointer_;
      name = this->curr_->name ();
      return 1;
    }
  else
    {
      return 0;
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next (void *&next_entry)
{
  ACE_TRACE ("ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::next");

  if (this->curr_ != nullptr)
    {
      next_entry = this->curr_->pointer_;
      return 1;
    }
  else
    {
      return 0;
    }
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::done () const
{
  ACE_TRACE ("ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::done");

  return this->curr_ == nullptr;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::advance ()
{
  ACE_TRACE ("ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::advance");

  this->curr_ = this->curr_->prev_;

  if (this->name_ == nullptr)
    {
      return this->curr_ != nullptr;
    }

  while (this->curr_ != nullptr
         && std::strcmp (this->name_, this->curr_->name ()) != 0)
    {
      this->curr_ = this->curr_->prev_;
    }

  return this->curr_ != nullptr;
}

template <ACE_MEM_POOL_1, class ACE_LOCK, class ACE_CB> int
ACE_Malloc_FIFO_Iterator_T<ACE_MEM_POOL_2, ACE_LOCK, ACE_CB>::start ()
{
  this->curr_ = this->curr_->next_;
  NAME_NODE *prev {};

  // Locate the element that was inserted first.
  // @@ We could optimize this by making the list a circular list or
  // storing an extra pointer.
  while (this->curr_ != nullptr)
    {
      prev = this->curr_;
      this->curr_ = this->curr_->next_;
    }

  this->curr_ = prev;
  return this->curr_ != nullptr;
}

ACE_END_VERSIONED_NAMESPACE_DECL

#endif /* ACE_MALLOC_T_CPP */
