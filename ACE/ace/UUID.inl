//
#include <memory>
#include <cstring>
ACE_BEGIN_VERSIONED_NAMESPACE_DECL

namespace ACE_Utils
{
  ACE_INLINE
  UUID_Node::Node_ID const & UUID_Node::node_ID () const
  {
    return this->node_ID_;
  }

  ACE_INLINE
  UUID_Node::Node_ID & UUID_Node::node_ID ()
  {
    return this->node_ID_;
  }

  ACE_INLINE
  UUID::UUID ()
  {
    this->init ();
  }

  ACE_INLINE
  UUID::UUID (UUID const &right)
    : thr_id_ (right.thr_id_),
      pid_ (right.pid_)
  {
    ACE_OS::memcpy (std::addressof (this->uuid_), std::addressof (right.uuid_), BINARY_SIZE);
  }

  ACE_INLINE void
  UUID::init ()
  {
    ACE_OS::memset (std::addressof (this->uuid_), 0, BINARY_SIZE);
  }

  ACE_INLINE unsigned long
  UUID::hash () const
  {
    return ACE::hash_pjw (reinterpret_cast <char const *> (std::addressof (this->uuid_)),
                          UUID::BINARY_SIZE);
  }

  ACE_INLINE ACE_UINT32
  UUID::time_low () const
  {
    return this->uuid_.time_low_;
  }

  ACE_INLINE void
  UUID::time_low (ACE_UINT32 timelow)
  {
    this->uuid_.time_low_ = timelow;
  }

  ACE_INLINE ACE_UINT16
  UUID::time_mid () const
  {
    return this->uuid_.time_mid_;
  }

  ACE_INLINE void
  UUID::time_mid (ACE_UINT16 time_mid)
  {
    this->uuid_.time_mid_ = time_mid;
  }

  ACE_INLINE ACE_UINT16
  UUID::time_hi_and_version () const
  {
    return this->uuid_.time_hi_and_version_;
  }

  ACE_INLINE void
  UUID::time_hi_and_version (ACE_UINT16 time_hi_and_version)
  {
    this->uuid_.time_hi_and_version_ = time_hi_and_version;
  }

  ACE_INLINE u_char
  UUID::clock_seq_hi_and_reserved () const
  {
    return this->uuid_.clock_seq_hi_and_reserved_;
  }

  ACE_INLINE void
  UUID::clock_seq_hi_and_reserved (u_char clock_seq_hi_and_reserved)
  {
    this->uuid_.clock_seq_hi_and_reserved_ = clock_seq_hi_and_reserved;
  }

  ACE_INLINE u_char
  UUID::clock_seq_low () const
  {
    return this->uuid_.clock_seq_low_;
  }

  ACE_INLINE void
  UUID::clock_seq_low (u_char clock_seq_low)
  {
    this->uuid_.clock_seq_low_ = clock_seq_low;
  }

  ACE_INLINE UUID_Node const &
  UUID::node () const
  {
    return this->uuid_.node_;
  }

  ACE_INLINE UUID_Node &
  UUID::node ()
  {
    return this->uuid_.node_;
  }

  ACE_INLINE void
  UUID::node (UUID_Node const & node)
  {
    ACE_OS::memcpy (std::addressof (this->uuid_.node_),
                    node.node_ID (),
                    UUID_Node::NODE_ID_SIZE);
  }

  ACE_INLINE ACE_CString*
  UUID::thr_id ()
  {
    return std::addressof (this->thr_id_);
  }

  ACE_INLINE void
  UUID::thr_id (char* thr_id)
  {
    this->thr_id_ = thr_id;
  }

  ACE_INLINE ACE_CString*
  UUID::pid ()
  {
    return std::addressof (this->pid_);
  }

  ACE_INLINE void
  UUID::pid (char* pid)
  {
    this->pid_ = pid;
  }

#ifndef ACE_LACKS_SSCANF
  ACE_INLINE void
  UUID::from_string (ACE_CString const& uuidString)
  {
    this->from_string_i (uuidString);
  }
#endif

  ACE_INLINE bool
  UUID::operator == (UUID const &right) const
  {
    return 0 == std::memcmp (std::addressof (this->uuid_), std::addressof (right.uuid_), BINARY_SIZE);
  }

  ACE_INLINE bool
  UUID::operator != (UUID const &right) const
  {
    return 0 != ACE_OS::memcmp (std::addressof (this->uuid_), std::addressof (right.uuid_), BINARY_SIZE);
  }

  ACE_INLINE bool
  UUID_Node::operator == (UUID_Node const& rt) const
  {
    for (size_t i = 0; i < NODE_ID_SIZE; ++i)
      if (node_ID_ [i] != rt.node_ID_ [i])
        {
          return false;
        }

    return true;
  }

  ACE_INLINE bool
  UUID_Node::operator != (UUID_Node const& right) const
  {
    return !(*this == right);
  }

//  ACE_INLINE bool
//  UUID_node::operator < (const UUID_node& rt) const
//  {
//    UUID_node right = rt;
//    for (size_t i = 0; i < NODE_ID_SIZE; ++i)
//      if (nodeID_ [i] < right.nodeID ()[i])
//      return true;
//
//    return false;
//  }
}

ACE_END_VERSIONED_NAMESPACE_DECL
