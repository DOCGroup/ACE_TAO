// author    : Boris Kolpackov <boris@dre.vanderbilt.edu>

#ifndef TMCAST_PROTOCOL_HPP
#define TMCAST_PROTOCOL_HPP

namespace ACE_TMCast
{
  namespace Protocol
  {
    inline constexpr unsigned long MEMBER_ID_LENGTH = 38;

    struct MemberId
    {
      char id[MEMBER_ID_LENGTH];
      /*
        unsigned long  ip;
        unsigned short port;
      */
    };

    using TransactionId = unsigned short;

    using TransactionStatus = unsigned char;

    inline constexpr TransactionStatus TS_BEGIN    = 1;
    inline constexpr TransactionStatus TS_COMMIT   = 2;
    inline constexpr TransactionStatus TS_ABORT    = 3;
    inline constexpr TransactionStatus TS_COMMITED = 4;
    inline constexpr TransactionStatus TS_ABORTED  = 5;

    struct Transaction
    {
      TransactionId id;
      TransactionStatus status;
    };

    // Transaction List (TL)

    // unsigned long const TL_LENGTH = 1;

    // typedef Transaction TransactionList[TL_LENGTH];


    struct MessageHeader
    {
      unsigned long length;

      unsigned long check_sum;

      MemberId member_id;

      Transaction current;

      //TransactionList transaction_list;
    };

    inline constexpr unsigned long MAX_MESSAGE_SIZE = 768;

    constexpr unsigned long
    MAX_PAYLOAD_SIZE = MAX_MESSAGE_SIZE - sizeof (MessageHeader);

    // Protocol timing
    //
    //

    /// Synchronization period in microseconds.
    inline constexpr unsigned long SYNC_PERIOD = 30000;

    /// Voting frame in synchronization periods.
    inline constexpr unsigned short VOTING_FRAME = 4;
    /// Separation frame in synchronization periods.
    inline constexpr unsigned short SEPARATION_FRAME = 5;

    // FATAL_SILENCE_FRAME in SYNC_PERIOD's
    // Generally it's a good idea to set it to < VOTING_FRAME + SEPARATION_FRAME
    //

    inline constexpr short FATAL_SILENCE_FRAME = VOTING_FRAME + SEPARATION_FRAME - 2;

    // short const FATAL_SILENCE_FRAME = 10000;

    // Helpers

    // std::string
    // tslabel (Protocol::TransactionStatus s);

    // std::ostream&
    // operator << (std::ostream& o, Transaction const& t);
  }
}

#endif // TMCAST_PROTOCOL_HPP
