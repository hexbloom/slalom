#pragma once

#include "platformTypes.h"

namespace Game {

template <typename T>
struct IsInteger {
    static constexpr bool value = false;
};
template<> struct IsInteger<i8>    { static constexpr bool value = true; };
template<> struct IsInteger<u8>    { static constexpr bool value = true; };
template<> struct IsInteger<i16>   { static constexpr bool value = true; };
template<> struct IsInteger<u16>   { static constexpr bool value = true; };
template<> struct IsInteger<i32>   { static constexpr bool value = true; };
template<> struct IsInteger<u32>   { static constexpr bool value = true; };
template<> struct IsInteger<i64>   { static constexpr bool value = true; };
template<> struct IsInteger<u64>   { static constexpr bool value = true; };

template <typename T>
struct IsSigned {
    static constexpr bool value = false;
};
template<> struct IsSigned<i8>    { static constexpr bool value = true; };
template<> struct IsSigned<i16>   { static constexpr bool value = true; };
template<> struct IsSigned<i32>   { static constexpr bool value = true; };
template<> struct IsSigned<i64>   { static constexpr bool value = true; };
template<> struct IsSigned<f32>   { static constexpr bool value = true; };
template<> struct IsSigned<f64>   { static constexpr bool value = true; };

template <typename T>
struct IsUnsigned {
    static constexpr bool value = false;
};
template<> struct IsUnsigned<u8>    { static constexpr bool value = true; };
template<> struct IsUnsigned<u16>   { static constexpr bool value = true; };
template<> struct IsUnsigned<u32>   { static constexpr bool value = true; };
template<> struct IsUnsigned<u64>   { static constexpr bool value = true; };

}
