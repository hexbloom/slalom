#pragma once

namespace Game {

#if defined(__wasm__)
typedef signed char i8;
typedef unsigned char u8;
typedef signed short i16;
typedef unsigned short u16;
typedef signed int i32;
typedef unsigned int u32;
typedef signed long long i64;
typedef unsigned long long u64;
typedef unsigned int usize;
typedef unsigned int uptr;
typedef float f32;
typedef double f64;
#else 
#error unsupported platform!
#endif

}
