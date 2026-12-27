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

extern "C" WASM_IMPORT("env", "jsBootstrap")
int jsBootstrap();

extern "C" WASM_IMPORT("env", "jsConsoleLog")
void jsConsoleLog(int level, const char* msg, int len);

extern "C" WASM_IMPORT("env", "jsGetTime")
f64 jsGetTime();

extern "C" WASM_IMPORT("env", "jsGetInputMask")
u8 jsGetInputMask();

extern "C" WASM_IMPORT("env", "jsClearColor")
void jsClearColor(float r, float g, float b, float a);

extern "C" WASM_IMPORT("env", "jsClear")
u8 jsClear();

extern "C" WASM_EXPORT("init")
int init()
{
    if (jsBootstrap() == RESULT_FAILURE) {
        return RESULT_FAILURE;
    }

    GameState::bootstrap();

    if (errExists()) {
        return RESULT_FAILURE;
    }

    GameState& game = GameState::get();
    game.init();

    if (errExists()) {
        return RESULT_FAILURE;
    }

    return RESULT_SUCCESS;
}

extern "C" WASM_EXPORT("update")
int update()
{
    GameState& game = GameState::get();
    game.update();

    if (errExists()) {
        return RESULT_FAILURE;
    }

    return RESULT_SUCCESS;
}

namespace Game {

void* platformAlloc(usize size, usize align) {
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

void platformLog(LogLevel level, const char* msg, int len) {
    jsConsoleLog(static_cast<int>(level), msg, len);
}

f64 platformGetTime() {
    return jsGetTime();
}

InputMask platformGetInputMask() {
    return InputMask(jsGetInputMask());
}

void platformClearColor(float r, float g, float b, float a) {
    jsClearColor(r, g, b, a);
}

void platformClear() {
    jsClear();
}

}
