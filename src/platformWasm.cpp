#include "core.h"
#include "err.h"
#include "game.h"
#include "log.h"
#include "platform.h"

#if defined(__wasm__)
#define WASM_IMPORT(module, name) __attribute__((import_module(module), import_name(name)))
#define WASM_EXPORT(name) __attribute__((export_name(name)))
#else
#define WASM_IMPORT(module, name)
#define WASM_EXPORT(name)
#endif

using namespace Game;

constexpr int RESULT_SUCCESS = 1;
constexpr int RESULT_FAILURE = 0;

extern "C" {

WASM_IMPORT("env", "bootstrap")
int jsBootstrap();

WASM_IMPORT("env", "consoleLog")
void jsConsoleLog(int level, const char* msg, int len);

WASM_IMPORT("env", "getTime")
f64 jsGetTime();

WASM_IMPORT("env", "getInputMask")
u8 jsGetInputMask();

WASM_IMPORT("env", "clearColor")
void jsClearColor(float r, float g, float b, float a);

WASM_IMPORT("env", "clear")
void jsClear();

WASM_IMPORT("env", "getAspectRatio")
float jsGetAspectRatio();

WASM_IMPORT("env", "createShader")
GfxHandle jsCreateShader(u8 type, const char* source, int sourceLen);

WASM_IMPORT("env", "createProgram")
GfxHandle jsCreateProgram(GfxHandle vertShader, GfxHandle fragShader);

WASM_IMPORT("env", "createBuffer")
GfxHandle jsCreateBuffer(const float* data, int count);
 
WASM_IMPORT("env", "draw")
void jsDraw(GfxHandle program, GfxHandle buffer, int vertCount);

WASM_IMPORT("env", "setUniformMat4")
void jsSetUniformMat4(GfxHandle program, const char* name, int nameLen, const float* data);

WASM_EXPORT("init")
int init()
{
    if (jsBootstrap() == RESULT_FAILURE) {
        return RESULT_FAILURE;
    }

    GameState::bootstrap();

    if (errExists()) {
        return RESULT_FAILURE;
    }

    GameState* game = GameState::get();
    if (game == nullptr) {
        return RESULT_FAILURE;
    }
    game->init();

    if (errExists()) {
        return RESULT_FAILURE;
    }

    return RESULT_SUCCESS;
}

WASM_EXPORT("update")
int update()
{
    GameState* game = GameState::get();
    if (game == nullptr) {
        return RESULT_FAILURE;
    }
    game->update();

    if (errExists()) {
        return RESULT_FAILURE;
    }

    return RESULT_SUCCESS;
}

}

namespace Game {

f64 platformTimeElapsed() {
    return jsGetTime();
}

void platformLog(LogLevel level, const char* msg, int len) {
    jsConsoleLog(static_cast<int>(level), msg, len);
}

void* platformMemAlloc(usize size, usize align) {
    constexpr usize PAGE_SIZE = 64 * 1024;

    if (size == 0 || align == 0 || !isPowerOfTwo(align) || align > PAGE_SIZE) {
        logErr("invalid size or align. size: ", size, ", align: ", align);
        return nullptr;
    }

    usize numPages = (size / PAGE_SIZE) + ((size % PAGE_SIZE) != 0); // round up
    usize basePage = __builtin_wasm_memory_grow(0, numPages);
    if (basePage == static_cast<usize>(-1)) {
        logErr("wasm memory grow failed!");
        return nullptr;
    }

    return reinterpret_cast<void*>(basePage * PAGE_SIZE);
}


InputMask platformGetInputMask() {
    return InputMask(jsGetInputMask());
}

void platformGfxClearColor(float r, float g, float b, float a) {
    jsClearColor(r, g, b, a);
}

void platformGfxClear() {
    jsClear();
}

float platformGfxGetAspectRatio() {
    return jsGetAspectRatio();
}

GfxHandle platformGfxCreateShader(GfxShaderType type, const char* src) {
    constexpr int SHADER_MAX_LEN = 4096;
    return jsCreateShader(static_cast<u8>(type), src, strlen(src, SHADER_MAX_LEN));
}

GfxHandle platformGfxCreateProgram(GfxHandle vertShader, GfxHandle fragShader) {
    return jsCreateProgram(vertShader, fragShader);
}

GfxHandle platformGfxCreateBuffer(const float* data, usize count) {
    return jsCreateBuffer(data, count);
}

void platformGfxDraw(GfxHandle program, GfxHandle buffer, usize vertCount) {
    jsDraw(program, buffer, vertCount);
}

void platformGfxSetUniformMat4(GfxHandle program, const char* name, const Mat4& matrix) {
    constexpr int UNIFORM_NAME_MAX_LEN = 64;
    jsSetUniformMat4(program, name, strlen(name, UNIFORM_NAME_MAX_LEN), matrix.data); 
}

}
