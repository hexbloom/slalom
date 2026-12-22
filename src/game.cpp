#if defined(__wasm__)
#define WASM_IMPORT(module, name) __attribute__((import_module(module), import_name(name)))
#define WASM_EXPORT(name) __attribute__((export_name(name)))
#else
#define WASM_IMPORT(module, name)
#define WASM_EXPORT(name)
#endif

extern "C" WASM_IMPORT("env", "jsConsoleLog")
void jsConsoleLog(int value);

extern "C" WASM_EXPORT("initGame")
void initGame()
{
    jsConsoleLog(100);
}

extern "C" WASM_EXPORT("updateGame")
void updateGame(float dt)
{
    (void)dt;
}

extern "C" WASM_EXPORT("deinitGame")
void deinitGame()
{
    jsConsoleLog(200);
}
