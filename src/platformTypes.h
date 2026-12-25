#pragma once

#if defined(__wasm__)
typedef unsigned int usize;
typedef unsigned int uptr;
#else 
#error unsupported platform!
#endif
