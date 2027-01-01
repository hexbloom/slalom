#pragma once

#include "camera.h"
#include "course.h"
#include "gfx.h"
#include "input.h"
#include "mem.h"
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
    Input mInput;
    Gfx mGfx;
    Camera mCamera;
    Course mCourse;
    Player mPlayer;
    Allocator mAllocator;
    f64 mPrevTime = 0.0;
    f64 mAccumulator = 0.0;
};

}
