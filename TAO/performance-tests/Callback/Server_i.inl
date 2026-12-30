ACE_INLINE
Server_i::Server_i ()
  : done_ (0)
{
}

ACE_INLINE bool
Server_i::done () const
{
  return this->done_;
}
