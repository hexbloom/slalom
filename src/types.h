#pragma once

#include "platformTypes.h"

namespace Game {

template <typename T>
struct IsInteger
{
    static constexpr bool value = false;
};
template<> struct IsInteger<s8>    { static constexpr bool value = true; };
template<> struct IsInteger<u8>    { static constexpr bool value = true; };
template<> struct IsInteger<s16>   { static constexpr bool value = true; };
template<> struct IsInteger<u16>   { static constexpr bool value = true; };
template<> struct IsInteger<s32>   { static constexpr bool value = true; };
template<> struct IsInteger<u32>   { static constexpr bool value = true; };
template<> struct IsInteger<s64>   { static constexpr bool value = true; };
template<> struct IsInteger<u64>   { static constexpr bool value = true; };

}
