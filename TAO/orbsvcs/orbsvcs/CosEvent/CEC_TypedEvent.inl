TAO_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_INLINE
TAO_CEC_TypedEvent::TAO_CEC_TypedEvent () = default;

ACE_INLINE
TAO_CEC_TypedEvent::TAO_CEC_TypedEvent (CORBA::NVList_ptr list, char const *operation)
  :  list_ (CORBA::NVList::_duplicate (list)),
     operation_ (operation)
{
}

ACE_INLINE
TAO_CEC_TypedEvent &
TAO_CEC_TypedEvent::operator= (TAO_CEC_TypedEvent const &) = default;

TAO_END_VERSIONED_NAMESPACE_DECL
