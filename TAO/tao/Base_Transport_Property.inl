TAO_BEGIN_VERSIONED_NAMESPACE_DECL

ACE_INLINE
TAO_Base_Transport_Property::
    TAO_Base_Transport_Property (TAO_Endpoint *endpoint, CORBA::Boolean flag)
  : TAO_Transport_Descriptor_Interface (endpoint, flag)
{
}

ACE_INLINE
TAO_Base_Transport_Property::TAO_Base_Transport_Property (TAO_Base_Transport_Property const &rhs)
  : TAO_Transport_Descriptor_Interface (rhs.endpoint_ ? rhs.endpoint_->duplicate () : nullptr, true)
{
}

TAO_END_VERSIONED_NAMESPACE_DECL
