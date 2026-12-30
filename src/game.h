#pragma once

#include "gfx.h"
#include "input.h"
#include "mem.h"

namespace Game {

class GameState {
public:
    GameState(void* memPtr, usize memSize)
        : mMem(memPtr, memSize), mInput(), mGfx(), mPrevTime(0), mAccumulator(0) {}
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;
    GameState(GameState&&) = delete;
    GameState& operator=(GameState&&) = delete;

    static void bootstrap();
    static GameState* get();

    void init();
    void update();
private:
    void sim();
    void pres();

    static GameState* sInstance;

    Mem mMem;
    Input mInput;
    Gfx mGfx;
    f64 mPrevTime;
    f64 mAccumulator;
};

}
