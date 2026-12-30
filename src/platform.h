#pragma once

#include "core.h"
#include "gfx.h"
#include "input.h"
#include "log.h"
#include "math.h"

namespace Game {

f64 platformTimeElapsed();

void platformLog(LogLevel level, const char* msg, int len);

void* platformMemAlloc(usize size, usize align);

InputMask platformGetInputMask();

void platformGfxClearColor(float r, float g, float b, float a);
void platformGfxClear();
float platformGfxGetAspectRatio();
GfxHandle platformGfxCreateShader(GfxShaderType type, const char* src);
GfxHandle platformGfxCreateProgram(GfxHandle vertShader, GfxHandle fragShader);
GfxHandle platformGfxCreateBuffer(const float* data, usize count);
void platformGfxDraw(GfxHandle program, GfxHandle buffer, usize vertCount);
void platformGfxSetUniformMat4(GfxHandle program, const char* name, const Mat4& matrix);

}
