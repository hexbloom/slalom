#pragma once

#include "gfx.h"
#include "input.h"
#include "mem.h"
#include "terrain.h"
#include "player.h"

namespace Game {

class GameState {
public:
    GameState(void* memPtr, usize memSize) : mMem(memPtr, memSize) {}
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
    Input mInput = Input();
    Gfx mGfx = Gfx();
    Camera mCamera = Camera();
    Terrain mTerrain = Terrain();
    Player mPlayer = Player();
    Allocator mAllocator = Allocator();
    f64 mPrevTime = 0.0;
    f64 mAccumulator = 0.0;
};

}
