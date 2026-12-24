/**
 *  @file Registry.h
 *  @author Irfan Pyarali (irfan@cs.wustl.edu)
 */

#ifndef ACE_REGISTRY_H
#define ACE_REGISTRY_H
#include /**/ "ace/pre.h"

#include /**/ "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#if defined (ACE_WIN32)

#include "ace/Containers.h"
#include "ace/SString.h"
#include <memory>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

/**
 * @class ACE_Registry
 *
 * @brief A Name Server implementation
 *
 * The registry interface is inspired by the interface
 * specified in the CORBA Naming Service Specification.
 * The implementation is done through Win32 <Reg*> functions.
 * Other than providing an OO wrapper for the Win32 <Reg*>
 * functions, ACE_Registry provides an abstraction for iteration
 * over the elements of the Registry.
 */
class ACE_Export ACE_Registry
{
public:
  /// International string
  struct ACE_Export Name_Component
  {
    ACE_TString id_;
    /// The id_ field is used, but the kind_ field is currently ignored.
    ACE_TString kind_;

    /// Comparison operators.
    bool operator== (const Name_Component &rhs) const;
    bool operator!= (const Name_Component &rhs) const;
  };

  /// A Name is an ordered collections of components (ids)
  using Name = ACE_Unbounded_Set<Name_Component>;

  /// Separator for components in a name
  static ACE_TCHAR const STRING_SEPARATOR[];

  /// Convert a @a name to a @c string
  static ACE_TString make_string (const Name &name);

  /// Convert a @a string to a @c name
  static Name make_name (ACE_TString const &string);

  /// There are two types of bindings
  enum Binding_Type {INVALID, OBJECT, CONTEXT};

  struct ACE_Export Binding
  {
    /// Create an invalid binding.
    Binding ();

    /// (Name version)
    Binding (const Name &binding_name,
             Binding_Type binding_type);

    /// (String version)
    Binding (ACE_TString const &binding_name,
             Binding_Type binding_type);

    /// Comparison operators.
    bool operator== (const Binding &rhs) const;
    bool operator!= (const Binding &rhs) const;

    /// Name accessor
    /// (Name version)
    void name (Name &name);

    /// Set Name (String version)
    void name (ACE_TString &name);

    /// Get Name (String version)
    ACE_TString name ();

    /// Type accessor
    Binding_Type type ();

  private:
    /// A binding has a name
    ACE_TString name_;

    /// .... and a type
    Binding_Type type_ {INVALID};
  };

  /// A list of bindings
  using Binding_List = ACE_Unbounded_Set<Binding>;

  // Forward declaration of iterator
  class Binding_Iterator;

  /**
   * @class Object
   *
   * @brief An object representation
   *
   * In CORBA, all objects inherit from (CORBA::Object).
   * For the registry, this is used as a wrapper for an
   * instance of a built-in data type.
   * Think about an object as being similar to a file
   * in a file system.
   */
  class ACE_Export Object
  {
  public:
    Object (void *data = nullptr,
            u_long size = 0,
            u_long type = REG_NONE);

    /// Set data
    void data (void *data);

    /// Get data
    void *data () const;

    /// Set size
    void size (u_long size);

    /// Get size
    u_long size () const;

    /// Set type
    void type (u_long type);

    /// Get type
    u_long type () const;

  private:
    /// Pointer to data
    void *data_;

    /// Size of the data
    u_long size_;

    /// Type of data
    u_long type_;
  };

  /**
   * @class Naming_Context
   *
   * @brief An context representation
   *
   * Think about a context as being similar to a directory
   * in a file system.
   */
  class ACE_Export Naming_Context
  {
  public:
    /// Friend factory
    friend class ACE_Predefined_Naming_Contexts;

    /// Max sizes of names
    /// (Not too sure about this value)
    static constexpr int MAX_OBJECT_NAME_SIZE = BUFSIZ;

    /// Max size of context name
    static constexpr int MAX_CONTEXT_NAME_SIZE = MAXPATHLEN + 1;

    /// Start with null registry keys.
    Naming_Context ();
    Naming_Context (Naming_Context const &) = delete;
    Naming_Context &operator= (Naming_Context const &) = delete;
    Naming_Context (Naming_Context &&) = delete;
    Naming_Context &operator= (Naming_Context &&) = delete;

    /// Constructor: key_ will be set to @a key
    explicit Naming_Context (HKEY const &key);

    /// Destructor will call @c Naming_Context::close.
    ~Naming_Context ();

    /// @name Object operations
    /// @{

    /**
     * Insert @a object with @a name into @c this context.
     * This will fail if @a name already exists
     * (Name version)
     */
    int bind_new (const Name &name,
                  const Object &object);

    /**
     * Insert @a object with @a name into @c this context
     * This will fail if @a name already exists
     * (String version)
     */
    int bind_new (ACE_TString const &name,
                  const Object &object);

    /**
     * Insert or update @a object with @a name into @c this context
     * This will not fail if @a name already exists
     * (Name version)
     */
    int bind (const Name &name,
              const Object &object);

    /**
     * Insert or update @c object with @a name into @c this context
     * This will not fail if @a name already exists
     * (String version)
     */
    int bind (ACE_TString const &name,
              const Object &object);

    /// Update @c object with @a name in @c this context
    /// (Name version)
    int rebind (const Name &name,
                const Object &object);

    /// Update @c object with @a name in @c this context
    int rebind (ACE_TString const &name,
                const Object &object);

    /// Find @c object with @a name in @c this context
    /// (Name version)
    int resolve (const Name &name,
                 Object &object);

    /// Find @c object with @a name in @c this context
    int resolve (ACE_TString const &name,
                 Object &object);

    /// Delete object with @a name in @c this context
    /// (Name version)
    int unbind (const Name &name);

    /// Delete object with @a name in @c this context
    int unbind (ACE_TString const &name);

    /// @}
    /// @name Naming context operations
    /// @{

    /// Create new @c naming_context
    int new_context (Naming_Context &naming_context);

    /**
     * Insert @c naming_context with @a name relative to @c this context
     * This will fail if @a name already exists
     * (Name version)
     */
    int bind_new_context (const Name &name,
                          Naming_Context &naming_context,
                          u_long persistence = REG_OPTION_NON_VOLATILE,
                          u_long security_access = KEY_ALL_ACCESS,
                          LPSECURITY_ATTRIBUTES security_attributes = {});

    /// Insert @c naming_context with @a name relative to @c this context
    /// This will fail if @a name already exists
    int bind_new_context (ACE_TString const &name,
                          Naming_Context &naming_context,
                          u_long persistence = REG_OPTION_NON_VOLATILE,
                          u_long security_access = KEY_ALL_ACCESS,
                          LPSECURITY_ATTRIBUTES security_attributes = {});

    /**
     * Insert or update @c naming_context with @a name relative to @c this context
     * This will not fail if @a name already exists
     * (Name version)
     */
    int bind_context (const Name &name,
                      /* const */ Naming_Context &naming_context,
                      u_long persistence = REG_OPTION_NON_VOLATILE,
                      u_long security_access = KEY_ALL_ACCESS,
                      LPSECURITY_ATTRIBUTES security_attributes = {});

    /// Insert or update @c naming_context with @a name relative to @c this context
    /// This will not fail if @a name already exists
    int bind_context (ACE_TString const &name,
                      /* const */ Naming_Context &naming_context,
                      u_long persistence = REG_OPTION_NON_VOLATILE,
                      u_long security_access = KEY_ALL_ACCESS,
                      LPSECURITY_ATTRIBUTES security_attributes = {});

    /// Rename @c naming_context to @a name
    /// (Name version)
    int rebind_context (const Name &name,
                        /* const */ Naming_Context &naming_context);

    /// Rename @c naming_context to @a name
    int rebind_context (ACE_TString const &name,
                        /* const */ Naming_Context &naming_context);

    /// Find @c naming_context with @a name in @c this context
    /// (Name version)
    int resolve_context (const Name &name,
                         Naming_Context &naming_context,
                         u_long security_access = KEY_ALL_ACCESS);

    /// Find @c naming_context with @a name in @c this context
    int resolve_context (ACE_TString const &name,
                         Naming_Context &naming_context,
                         u_long security_access = KEY_ALL_ACCESS);

    /// Remove naming_context with @a name from @c this context
    /// (Name version)
    int unbind_context (const Name &name);

    /// Remove naming_context with @a name from @c this context
    int unbind_context (ACE_TString const &name);

    /// Same as @c unbind_context with @c this as naming_context
    int destroy ();

    /**
     * listing function: iterator creator
     * This is useful when there are many objects and contexts
     * in @c this context and you only want to look at a few entries
     * at a time
     */
    int list (u_long how_many,
              Binding_List &list,
              Binding_Iterator &iterator);

    /// listing function: iterator creator
    /// This gives back a listing of all entries in @c this context.
    int list (Binding_List &list);

    /// @}
    /// @name Context management
    /// @{

    /// Sync content of context to disk
    int flush ();

    /// Close the handle of the context
    /// @note @c close does not call @c flush
    int close ();
    /// @}

    /// @name Accessors
    /// @{

    /// Get key
    HKEY key ();

    // void parent (HKEY parent);
    /// Get parent
    HKEY parent ();

    /// Get name
    /// (Name version)
    void name (Name &name);

    /// Set name (String version)
    void name (ACE_TString &name);

    /// Get name (String version)
    ACE_TString name ();
    /// @}

  protected:
    /// Set key
    void key (HKEY key);

    /// Set parent
    void parent (HKEY parent);

    /// Set name
    /// (Name version)
    void name (const Name &name);

    /// Set name
    /// (String version)
    void name (ACE_TString const &name);

  private:
    /// Key for self
    HKEY key_ {};

    /// Key for parent
    HKEY parent_key_ {};

    /// Name of self
    ACE_TString name_;
  };

  /**
   * @class Binding_Iterator
   *
   * @brief An iterator
   *
   * Useful when iteratorating over a few entries at a time
   */
  class ACE_Export Binding_Iterator
  {
  public:
    /// Friend factory
    friend class Naming_Context;

    Binding_Iterator ();
    Binding_Iterator (Binding_Iterator const &) = delete;
    Binding_Iterator &operator= (Binding_Iterator const &) = delete;
    Binding_Iterator (Binding_Iterator &&) = delete;
    Binding_Iterator &operator= (Binding_Iterator &&) = delete;

    /// Next entry
    int next_one (Binding &binding);

    /// Next @c how_many entries
    int next_n (u_long how_many,
                Binding_List &list);

    /// Cleanup
    int destroy ();

    /// Reset the internal state of the iterator
    void reset ();

    /// Get naming_context that the iterator is iterating over
    Naming_Context &naming_context ();

  private:
    /// Set naming_context that the iterator is iterating over
    void naming_context (Naming_Context& naming_context);

    /// Reference to context
    Naming_Context *naming_context_ {};

  public:
    // This should really be private
    // But the compiler is broken

    /**
     * @class Iteration_State
     *
     * Base class for state
     */
    class ACE_Export Iteration_State
      {
      public:
        Iteration_State ();
        virtual ~Iteration_State ();

        /// Set the iterator reference.
        void iterator (Binding_Iterator *iterator);

        /// Next @c how_many entries
        virtual int next_n (u_long how_many,
                            Binding_List &list) = 0;

        /// Reset state
        void reset ();

      protected:
        /// Pointer to parent iterator
        Binding_Iterator *parent_ {};

        u_long index_ {};
      };

  private:
    class ACE_Export Object_Iteration : public Iteration_State
      {
        /// Next @c how_many entries
        int next_n (u_long how_many, Binding_List &list) override;
      };

    class ACE_Export Context_Iteration : public Iteration_State
    {
    public:
      /// Next @a how_many entries
      int next_n (u_long how_many, Binding_List &list) override;
    };

    class ACE_Export Iteration_Complete : public Iteration_State
    {
    public:
      /// Next @a how_many entries
      int next_n (u_long how_many, Binding_List &list) override;
    };

    /// Friend states
    friend class Iteration_State;
    friend class Object_Iteration;
    friend class Context_Iteration;
    friend class Iteration_Complete;

    /// Instances of all states
    Object_Iteration object_iteration_;
    Context_Iteration context_iteration_;
    Iteration_Complete iteration_complete_;

    /// Current state within this iterator.
    Iteration_State *current_enumeration_ {std::addressof (this->iteration_complete_)};

    /// Set current_enumeration
    void current_enumeration (Iteration_State& current_enumeration);

    /// Get current_enumeration
    Iteration_State &current_enumeration ();
  };
};

/**
 * @class ACE_Predefined_Naming_Contexts
 *
 * @brief A factory for predefined registries, which exist by default
 * on Win32 platforms
 *
 * This factory can connect to both local and remote
 * predefined registries.
 */
class ACE_Export ACE_Predefined_Naming_Contexts
{
public:
  /**
   * Factory method for connecting to predefined registries.  This
   * method works for both remote and local machines.  However, for
   * remote machines, HKEY_CLASSES_ROOT and HKEY_CURRENT_USER types
   * are not allowed
   */
  static int connect (ACE_Registry::Naming_Context &naming_context,
                      HKEY predefined = HKEY_LOCAL_MACHINE,
                      ACE_TCHAR const *machine_name = nullptr);

private:
  /// Check if @a machine_name is the local host
  static bool is_local_host (ACE_TCHAR const *machine_name);
};

ACE_END_VERSIONED_NAMESPACE_DECL

#endif /* ACE_WIN32 */
#include /**/ "ace/post.h"
#endif /* ACE_REGISTRY_H */
