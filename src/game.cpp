#include "arrayList.h"
#include "game.h"
#include "err.h"
#include "log.h"
#include "time.h"

namespace Game {

GameState* GameState::sInstance = nullptr;

void GameState::bootstrap() {
    constexpr usize GAME_MEM_SIZE = 1024 * 1024;
    void* gamePtr = memAlloc(GAME_MEM_SIZE, alignof(GameState));
    if (gamePtr == nullptr) {
        return;
    }

    uptr gameOffset = reinterpret_cast<uptr>(gamePtr);
    uptr memOffset = gameOffset + sizeof(GameState);
    usize memSize = GAME_MEM_SIZE - (memOffset - gameOffset);
    sInstance = new(gamePtr) GameState(reinterpret_cast<void*>(memOffset), memSize);
}

GameState* GameState::get() {
    return sInstance;
}

void GameState::init() {
    mAllocator = mMem.newArena(1023 * 1024, 16);

    mGfx.init();
    mCamera.init(Vec3(0.0f, 6.0f, 4.0f), Vec3(0.0f, -4.0f, -35.0f), 55.0f, 0.1f, 150.0f);
    mCourse.init(mGfx, mAllocator, 0x12345678);
    mPlayer.init(Vec3(0.0f, 0.0f, -2.0f), 18.0f, 10.0f, 8.0f, mCourse.terrain());
    mPrevTime = timeElapsed();
}

void GameState::update() {
    f64 curTime = timeElapsed();
    f64 dt = curTime - mPrevTime;

    if (dt > MAX_DELTA_TIME) {
        dt = MAX_DELTA_TIME;
    }

    mAccumulator += dt;

    while (mAccumulator >= DELTA_TIME) {
        sim();
        mAccumulator -= DELTA_TIME;
    }

    pres();
    
    mPrevTime = curTime;
}

void GameState::sim() {
    mInput.update();
    mPlayer.update(mInput, mCourse.terrain());
}

void GameState::pres() {
    mCamera.update(mPlayer);

    mGfx.renderBegin();
    mCourse.render(mGfx, mCamera);
}

}
