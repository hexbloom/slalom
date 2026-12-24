#pragma once

#if defined(__wasm__)
    typedef unsigned int usize;
#else 
#error unsupported platform!
#endif
