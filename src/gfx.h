#pragma once

#include "core.h"

namespace Game {

using GfxHandle = u32;

constexpr GfxHandle GFX_HANDLE_INVALID = 0;

enum class GfxShaderType : u8 {
    Vertex = 0,
    Fragment = 1
};

class Gfx {
public:
    Gfx() : mProgram(GFX_HANDLE_INVALID), mBuffer(GFX_HANDLE_INVALID) {}
    void init();
    void render();
private:
    GfxHandle mProgram;
    GfxHandle mBuffer;
};

}
