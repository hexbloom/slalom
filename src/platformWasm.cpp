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

WASM_IMPORT("env", "jsBootstrap")
int jsBootstrap();

WASM_IMPORT("env", "jsConsoleLog")
void jsConsoleLog(int level, const char* msg, int len);

WASM_IMPORT("env", "jsGetTime")
f64 jsGetTime();

WASM_IMPORT("env", "jsGetInputMask")
u8 jsGetInputMask();

WASM_IMPORT("env", "jsClearColor")
void jsClearColor(float r, float g, float b, float a);

WASM_IMPORT("env", "jsClear")
void jsClear();

WASM_IMPORT("env", "jsCreateShader")
GfxHandle jsCreateShader(u8 type, const char* source, int sourceLen);

WASM_IMPORT("env", "jsCreateProgram")
GfxHandle jsCreateProgram(GfxHandle vertShader, GfxHandle fragShader);

WASM_IMPORT("env", "jsCreateBuffer")
GfxHandle jsCreateBuffer(const float* data, int count);
 
WASM_IMPORT("env", "jsDraw")
void jsDraw(GfxHandle program, GfxHandle buffer, int vertCount);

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

f64 platformTime() {
    return jsGetTime();
}

void platformLog(LogLevel level, const char* msg, int len) {
    jsConsoleLog(static_cast<int>(level), msg, len);
}

void* platformMemAlloc(usize size, usize align) {
    constexpr usize PAGE_SIZE = 64 * 1024;

    if (size == 0 || align == 0 || !isPowerOfTwo(align) || align > PAGE_SIZE) {
        errPush("alloc", "invalid size or align");
        return nullptr;
    }

    usize numPages = (size / PAGE_SIZE) + ((size % PAGE_SIZE) != 0); // round up
    usize basePage = __builtin_wasm_memory_grow(0, numPages);
    if (basePage == static_cast<usize>(-1)) {
        errPush("alloc", "wasm memory grow failed");
        return nullptr;
    }

    return reinterpret_cast<void*>(basePage * PAGE_SIZE);
}


InputMask platformInputMask() {
    return InputMask(jsGetInputMask());
}

void platformGfxClearColor(float r, float g, float b, float a) {
    jsClearColor(r, g, b, a);
}

void platformGfxClear() {
    jsClear();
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

}
