
/**
 *  @file Bindings_Iterator_T.h
 *  @author Marina Spivak <marina@cs.wustl.edu>
 */

#ifndef TAO_BINDINGS_ITERATOR_T_H
#define TAO_BINDINGS_ITERATOR_T_H
#include /**/ "ace/pre.h"

#include "orbsvcs/Naming/Hash_Naming_Context.h"

TAO_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class TAO_Bindings_Iterator
 *
 * @brief This class implements the @c BindingIterator interface that is
 * part of the @c CosNaming idl module.   This class works with Hash_Map-based
 * implementations of CosNaming::NamingContext.
 *
 * This class is templatized by the types of the underlying
 * hash table iterator and hash table entry, so that it can be
 * used for both TAO_Transient_Naming_Context and
 * TAO_Persistent_Naming_Context (and any other classes with
 * underlying data structures supporting
 * ACE_Hash_Map_Manager/Iterator - like interfaces).
 *
 * Instances of @c TAO_Bindings_Iterators affect reference counts
 * of corresponding Naming Contexts. Reference count on a
 * Naming Context is incremented by one for a lifetime of each
 * instance of @c TAO_Bindings_Iterator created for that
 * context, i.e., a Naming Context cannot
 * be cleaned up (but, of course, it can be invalidated) before
 * all of its iterators have been cleaned up.  When @c destroy
 * method is invoked on a Naming Context, all of its iterators are
 * destroyed in a "lazy evaluation" fashion, i.e., whenever a next
 * operation is invoked on an iterator, and it can detect that
 * the corresponding Naming Context has been invalidated, the
 * iterator is destroyed.
 */
template <class ITERATOR, class TABLE_ENTRY>
class TAO_Bindings_Iterator : public virtual POA_CosNaming::BindingIterator
{
public:
  /// @name Initialization and termination methods
  /// @{
  /**
   * Constructor takes ownership of a dynamically allocated hash map iterator.
   */
  TAO_Bindings_Iterator (TAO_Hash_Naming_Context *context,
                         std::unique_ptr<ITERATOR> hash_iter,
                         PortableServer::POA_ptr poa);

  ~TAO_Bindings_Iterator () override;

  TAO_Bindings_Iterator (TAO_Bindings_Iterator const &) = delete;
  TAO_Bindings_Iterator (TAO_Bindings_Iterator &&) = delete;
  TAO_Bindings_Iterator &operator= (TAO_Bindings_Iterator const &) = delete;
  TAO_Bindings_Iterator &operator= (TAO_Bindings_Iterator &&) = delete;
  /// @name Initialization and termination methods
  /// @{
  /**
   * Constructor expects a pointer to a
   * dynamically allocated hash map iterator (destructor
   * deallocates hash map iterator).
   */
  TAO_Bindings_Iterator (TAO_Hash_Naming_Context *context,
                         ITERATOR *hash_iter,
                         PortableServer::POA_ptr poa);
  ~TAO_Bindings_Iterator () override;

  /// Returns the Default POA of this Servant object
  PortableServer::POA_ptr _default_POA () override;

  /// @}
  /// @name Idl methods
  /// @{

  /// This operation passes back the next unseen binding.  True is
  /// returned if a binding is passed back, and false is returned otherwise.
  CORBA::Boolean next_one (CosNaming::Binding_out b) override;

  /**
   * This operation passes back at most @c how_many unseen bindings.
   * True is returned if bindings were passed back, and false is
   * returned if no bindings were passed back.
   */
  CORBA::Boolean next_n (CORBA::ULong how_many,
                         CosNaming::BindingList_out bl) override;

  /// This operation destroys the iterator.
  void destroy () override;

  /// @}
  /// @name Helper method
  /// @{

  /**
   * Helper function used by TAO_*_Naming_Context and
   * TAO_BindingIterator: populate a binding @c b with info contained
   * in @c hash_entry.  Return 1 if everything went smoothly, 0 if an
   * allocation failed.
   */
  static int populate_binding (TABLE_ENTRY *hash_entry, CosNaming::Binding &b);

  /// @}
private:
  /**
   * Flag indicating whether this iterator is still valid.  (The
   * iterator becomes invalid when @c destroy method has been invoked
   * on it, or when @c destroy method has been invoked on the
   * corresponding Naming Context.) This flag is necessary
   * because immediate destruction of this servant might not be possible
   * due to pending requests in the POA.
   */
  bool destroyed_;

  /**
   * Pointer to the Naming Context we are iterating over.  We need
   * this pointer to make sure the context is still valid before
   * each iteration, and to decrement its reference count once we are @c destroyed.
   */
  TAO_Hash_Naming_Context *context_;

  /// A pointer to the hash map iterator.
  ITERATOR *hash_iter_;

  /// Implement a different _default_POA().
  PortableServer::POA_var poa_;
};

TAO_END_VERSIONED_NAMESPACE_DECL

#include "orbsvcs/Naming/Bindings_Iterator_T.cpp"

#include /**/ "ace/post.h"
#endif /* TAO_BINDINGS_ITERATOR_T_H */
