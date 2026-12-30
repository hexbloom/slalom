#pragma once

#include "core.h"
#include "math.h"
#include "str.h"

namespace Game {

using GfxHandle = u32;

constexpr GfxHandle GFX_HANDLE_INVALID = 0;

enum class GfxShaderType : u8 {
    Vertex = 0,
    Fragment = 1
};

void strFormat(Str& str, GfxShaderType val);

class Gfx {
public:
    Gfx() {}
    void init();
    void renderBegin();

    GfxHandle createShader(GfxShaderType type, const char* src);
    GfxHandle createProgram(GfxHandle vertShader, GfxHandle fragShader);
    GfxHandle createBuffer(const float* data, usize count);
    void draw(GfxHandle program, GfxHandle buffer, usize vertCount);
    void setUniformMat4(GfxHandle program, const char* name, const Mat4& matrix);
    float aspectRatio();
};

}
