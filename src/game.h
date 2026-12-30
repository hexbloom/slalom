#pragma once

#include "gfx.h"
#include "input.h"
#include "mem.h"
#include "terrain.h"

namespace Game {

class GameState {
public:
    GameState(void* memPtr, usize memSize)
        : mMem(memPtr, memSize), mInput(), mGfx(), mCamera(), mTerrain(), mAllocator(),
          mPrevTime(0), mAccumulator(0) {}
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
    Camera mCamera;
    Terrain mTerrain;
    Allocator mAllocator;
    f64 mPrevTime;
    f64 mAccumulator;
};

}
