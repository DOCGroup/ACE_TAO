/**
 * @file Truncate.h
 * @author Steve Huston  <shuston@riverace.com>
 * @author Ossama Othman <ossama_othman@symantec.com>
 * @author Russell Mora  <russell_mora@symantec.com>
 */

#ifndef ACE_TRUNCATE_H
#define ACE_TRUNCATE_H

#include /**/ "ace/pre.h"

#include "ace/config-all.h"

#if !defined (ACE_LACKS_PRAGMA_ONCE)
# pragma once
#endif /* ACE_LACKS_PRAGMA_ONCE */

#include "ace/Global_Macros.h"
#include <limits>
#include <type_traits>

ACE_BEGIN_VERSIONED_NAMESPACE_DECL

namespace ACE_Utils
{
  template<typename T>
  struct Sign_Check
  {
    static constexpr bool is_signed = std::is_signed_v<T>;
  };

  /// Retrieve the unsigned counterpart of an integer type or value.
  template<typename T>
  struct To_Unsigned
  {
    using signed_type = std::make_signed_t<T>;
    using unsigned_type = std::make_unsigned_t<T>;

    constexpr unsigned_type operator() (T x)
    {
      return static_cast<unsigned_type> (x);
    }
  };

  /**
   * @struct Safe_Comparator
   *
   * @brief Conservative comparison of types that may not be safely
   *        promoted and/or converted to each other.
   *
   * The comparison operations provided by this structure perform
   * negative value checking when necessary to prevent wrap-around
   * when explicitly casting to an unsigned type.
   *
   * @internal This structure is not meant for general use.
   */
  template<typename LEFT, typename RIGHT, bool IS_LEFT_SIGNED, bool IS_RIGHT_SIGNED>
  struct Safe_Comparator
  {
    static constexpr bool greater_than (LEFT lhs, RIGHT rhs)
    {
      if constexpr (IS_LEFT_SIGNED == IS_RIGHT_SIGNED)
        {
          return lhs > rhs;
        }
      else if constexpr (IS_LEFT_SIGNED)
        {
          return lhs >= 0 && To_Unsigned<LEFT> {} (lhs) > rhs;
        }
      else
        {
          return rhs < 0 || lhs > To_Unsigned<RIGHT> {} (rhs);
        }
    }
  };

  /**
   * @struct Fast_Comparator
   *
   * @brief Quick comparison of types that can be safely promoted
   *        and/or converted to each other.
   *
   * The comparison operations provided by this structure perform no
   * negative value checking, meaning it is not applicable to all
   * types.  Check the value of the @c USABLE enumerator to determine
   * if it applies to the types in question.
   *
   * @internal This structure is not meant for general use.
   */
  template<typename LEFT, typename RIGHT>
  struct Fast_Comparator
  {
    static constexpr bool USE_LEFT =
      (sizeof (LEFT) > sizeof (RIGHT) && (Sign_Check<LEFT>::is_signed || !Sign_Check<RIGHT>::is_signed))
      || (sizeof (LEFT) == sizeof (RIGHT) && Sign_Check<LEFT>::is_signed == Sign_Check<RIGHT>::is_signed);

    static constexpr bool USE_RIGHT =
      sizeof (RIGHT) > sizeof (LEFT) && (Sign_Check<RIGHT>::is_signed || !Sign_Check<LEFT>::is_signed);

    static constexpr bool USABLE = USE_LEFT || USE_RIGHT;

    using promote_type = std::conditional_t<USE_LEFT, LEFT, std::conditional_t<USE_RIGHT, RIGHT, void>>;

    static constexpr bool greater_than (LEFT lhs, RIGHT rhs)
    {
      // The explicit cast is assumed to change the type of rhs without
      // changing its value.
      return
        (static_cast<promote_type> (lhs) > static_cast<promote_type> (rhs));
    }

  };

  /**
   * @struct Comparator
   *
   * @brief Structure that provides optimal comparison operation for
   *        given types.
   *
   * The comparison operations provided by this structure are chosen
   * at compile time based on the signs and sizes of types being
   * compared.
   * @par
   * Comparisons of values with the same sign or those with types that
   * can be promoted safely are done quickly, without any range
   * checking.
   * @par
   * Comparisons of values of different types that cannot be safely
   * promoted incur an additional check for a negative value to allow
   * the compiler to perform the appropriate implicit unsigned type
   * promotion.
   *
   * @note In general, the operations found in this structure should
   *       not be used to work around compiler diagnostics regarding
   *       comparison of signed and unsigned types.  Verify that your
   *       types are correct before relying on those operations.
   *
   * @internal This structure is not meant for general use.
   */
  template<typename LEFT, typename RIGHT>
  struct Comparator
  {
    using comp_type = std::conditional_t<Fast_Comparator<LEFT, RIGHT>::USABLE, Fast_Comparator<LEFT, RIGHT>,
                                         Safe_Comparator<LEFT, RIGHT, Sign_Check<LEFT>::is_signed,
                                                         Sign_Check<RIGHT>::is_signed>>;
  };

  /**
   * @struct Truncator
   *
   * @brief Truncate value of type @c FROM to value of type @c TO.
   *
   * Truncate a value of type @c FROM to value of type @c TO, if the
   * value is larger than the maximum of value of type @c TO.
   */
  template<typename FROM, typename TO>
  struct Truncator
  {
    static bool const
      // max FROM always greater than max TO
      MAX_FROM_GT_MAX_TO = (sizeof(FROM) > sizeof (TO)
                            || (sizeof(FROM) == sizeof (TO)
                                && Sign_Check<FROM>::is_signed == 0));

    using comp_to_type = std::conditional_t<MAX_FROM_GT_MAX_TO, FROM, TO>;

    // Take advantage of knowledge that we're casting a positive value
    // to a type large enough to hold it so that we can bypass
    // negative value checks at compile-time.  Otherwise fallback on
    // the safer comparison.
    using comparator = std::conditional_t<MAX_FROM_GT_MAX_TO, Fast_Comparator<FROM, comp_to_type>,
                                          typename Comparator<FROM, comp_to_type>::comp_type>;

    /// Truncate a value of type @c FROM to value of type @c TO, if
    /// the value is larger than the maximum of value of type @c TO.
    constexpr TO operator() (FROM val)
    {
      return
        (comparator::greater_than (val, (std::numeric_limits<TO>::max) ())
         ? (std::numeric_limits<TO>::max) ()
         : static_cast<TO> (val));
    }

  };

  /// Partial specialization for the case where the types are the same.
  /// No truncation is necessary.
  template<typename T>
  struct Truncator<T, T>
  {
    constexpr T operator() (T val)
    {
      return val;
    }
  };

  /**
   * @struct Noop_Truncator
   *
   * @brief No-op truncation.
   *
   * This structure/functor performs no truncation since it assumes
   * that @c sizeof(FROM) is less than @c sizeof(TO), meaning that the
   * maximum value of FROM is less than the maximum value of TO.
   */
  template<typename FROM, typename TO>
  struct Noop_Truncator
  {
    constexpr TO operator() (FROM val)
    {
      return static_cast<TO> (val);
    }
  };

  /**
   * @class truncate_cast
   *
   * @brief Helper function to truncate an integral value to the
   *        maximum  value of the given type.
   *
   *        Very useful since ACE methods return @c int very often and
   *        the value's source is often a different-size integral
   *        type, such as @c size_t.  This function hides the
   *        truncation logic and resolves compiler diagnostics.
   *
   * @internal Internal use only.
   */
  template<typename TO, typename FROM>
  constexpr TO truncate_cast (FROM val)
  {
    if constexpr (std::is_integral_v<FROM> && std::is_integral_v<TO>)
      {
        if constexpr (std::numeric_limits<FROM>::digits > std::numeric_limits<TO>::digits)
          {
            constexpr TO maximum = (std::numeric_limits<TO>::max) ();
            if (val > static_cast<FROM> (maximum))
              {
                return maximum;
              }
          }
        return static_cast<TO> (val);
      }
    else
      {
        using truncator = std::conditional_t<(sizeof (FROM) < sizeof (TO)),
                                             Noop_Truncator<FROM, TO>, Truncator<FROM, TO>>;
        return truncator () (val);
      }
  }

} // namespace ACE_Utils

ACE_END_VERSIONED_NAMESPACE_DECL

#include /**/ "ace/post.h"

#endif /* ACE_TRUNCATE_H*/
