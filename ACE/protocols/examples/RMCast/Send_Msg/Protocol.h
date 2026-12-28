// file      : Protocol.h
// author    : Boris Kolpackov <boris@kolpackov.net>
#ifndef PROTOCOL_H
#define PROTOCOL_H

inline constexpr unsigned short payload_size = 702;
inline constexpr unsigned long message_count = 80000;

struct Message
{
  unsigned int sn;

  unsigned short payload[payload_size];
};

#endif  // PROTOCOL_H
