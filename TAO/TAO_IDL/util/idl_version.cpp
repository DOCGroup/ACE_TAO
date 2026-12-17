/**
 * Source File for Tracking IDL Versions
 *
 * Header File Counterpart is include/idl_version.h
 */

#include "idl_version.h"

namespace {
  std::string const idlVersionNames[IDL_VERSION_COUNT] = {
    "Invalid",
    "3",
    "4"
  };

  /**
   * Values for __TAO_IDL_IDL_VERSION. Should work like __TAO_IDL does.
   */
  std::string const idl_version_macros[IDL_VERSION_COUNT] = {
    "0x0",
    "0x030000",
    "0x040000"
  };
}

IdlVersion::IdlVersion (SpecificIdlVersion version)
{
  this->version (version);
}

SpecificIdlVersion IdlVersion::version () const
{
  return version_;
}

void IdlVersion::version (SpecificIdlVersion version)
{
  version_ = version < IDL_VERSION_COUNT ? version : IDL_VERSION_INVALID;
}

bool IdlVersion::is_valid () const
{
  return version_ != IDL_VERSION_INVALID;
}

std::string const& IdlVersion::to_string () const
{
  return idlVersionNames[version_];
}

void IdlVersion::from_string (std::string const& version)
{
  for (int i {};
       i < IDL_VERSION_COUNT; ++i)
    {
      if (version == idlVersionNames[i])
        {
          version_ = static_cast<SpecificIdlVersion> (i);
          return;
        }
    }
  version_ = IDL_VERSION_INVALID;
}

std::string const& IdlVersion::to_macro () const
{
  return idl_version_macros[version_];
}

IdlVersion::operator SpecificIdlVersion () const
{
  return version_;
}

bool IdlVersion::operator== (SpecificIdlVersion other) const
{
  return version_ == other;
}

bool IdlVersion::operator!= (SpecificIdlVersion other) const
{
  return version_ != other;
}

bool IdlVersion::operator> (SpecificIdlVersion other) const
{
  return version_ > other;
}

bool IdlVersion::operator>= (SpecificIdlVersion other) const
{
  return version_ >= other;
}

bool IdlVersion::operator< (SpecificIdlVersion other) const
{
  return version_ < other;
}

bool IdlVersion::operator<= (SpecificIdlVersion other) const
{
  return version_ <= other;
}

