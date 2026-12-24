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

extern "C" WASM_IMPORT("env", "jsConsoleLog")
void jsConsoleLog(int level, const char* msg, int len);

extern "C" WASM_EXPORT("initGame")
int initGame()
{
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

extern "C" WASM_EXPORT("updateGame")
int updateGame(float jsTime)
{
    GameState& game = GameState::get();
    game.update(jsTime);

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

        usize numPages = (size / PAGE_SIZE) + ((size & (PAGE_SIZE - 1)) != 0); // round up
        usize basePage = __builtin_wasm_memory_grow(0, numPages);
        if (basePage == static_cast<usize>(-1)) {
            errPush("alloc", "wasm memory grow failed");
            return nullptr;
        }

        return reinterpret_cast<void*>(basePage * PAGE_SIZE);
    }
    
    void platformLog(LogLevel level, const char* msg) {
        constexpr int MAX_CONSOLE_LOG_LEN = 4096;
        jsConsoleLog(static_cast<int>(level), msg, strlen(msg, MAX_CONSOLE_LOG_LEN));
    }
}
