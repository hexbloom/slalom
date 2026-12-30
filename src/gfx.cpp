#include "gfx.h"
#include "log.h"
#include "platform.h"
#include "shader.h"

namespace Game {

void strFormat(Str& str, GfxShaderType val) {
    switch (val) {
        case GfxShaderType::Vertex:
            str.append("Vertex");
            break;
        case GfxShaderType::Fragment:
            str.append("Fragment");
            break;
    }
}

void Gfx::init() {
    platformGfxClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void Gfx::renderBegin() {
    platformGfxClear(); 
}

GfxHandle Gfx::createShader(GfxShaderType type, const char* src) {
    GfxHandle handle = platformGfxCreateShader(type, src);
    if (handle == GFX_HANDLE_INVALID) {
        logErr("failed to create shader of type: ", type);
    }
    return handle;
}

GfxHandle Gfx::createProgram(GfxHandle vertShader, GfxHandle fragShader) {
    GfxHandle handle = platformGfxCreateProgram(vertShader, fragShader);
    if (handle == GFX_HANDLE_INVALID) {
        logErr("failed to create program with vert shader: ", vertShader, ", frag shader: ", fragShader);
    }
    return handle;
}

GfxHandle Gfx::createBuffer(const float* data, usize count) {
    GfxHandle handle = platformGfxCreateBuffer(data, count);
    if (handle == GFX_HANDLE_INVALID) {
        logErr("failed to create buffer for data: ", data, ", count: ", count);
    }
    return handle;
}

void Gfx::draw(GfxHandle program, GfxHandle buffer, usize vertCount) {
    platformGfxDraw(program, buffer, vertCount);
}

void Gfx::setUniformMat4(GfxHandle program, const char* name, const Mat4& matrix) {
    platformGfxSetUniformMat4(program, name, matrix);
}

float Gfx::aspectRatio() {
    return platformGfxGetAspectRatio();
}

}
