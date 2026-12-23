#include "platform.h"
#include "core.h"
#include "log.h"

#if defined(__wasm__)
#define WASM_IMPORT(module, name) __attribute__((import_module(module), import_name(name)))
#define WASM_EXPORT(name) __attribute__((export_name(name)))
#else
#define WASM_IMPORT(module, name)
#define WASM_EXPORT(name)
#endif

using namespace Game;

extern "C" WASM_IMPORT("env", "jsConsoleLog")
void jsConsoleLog(int level, const char* msg, int len);

extern "C" WASM_EXPORT("initGame")
void initGame()
{
    logInfo("init game"); 
}

extern "C" WASM_EXPORT("updateGame")
void updateGame(float jsTime)
{
    (void)jsTime;
}

namespace Game {
    void logPlatform(LogLevel level, const char* msg) {
        constexpr int MAX_CONSOLE_LOG_LEN = 4096;
        jsConsoleLog(static_cast<int>(level), msg, strlen(msg, MAX_CONSOLE_LOG_LEN));
    }
}
