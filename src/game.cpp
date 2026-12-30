#include "game.h"
#include "err.h"
#include "log.h"
#include "platform.h"

namespace Game {

GameState* GameState::sInstance = nullptr;

void GameState::bootstrap() {
    constexpr usize GAME_MEM_SIZE = 1024 * 1024;
    void* gamePtr = platformMemAlloc(GAME_MEM_SIZE, alignof(GameState));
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
    mTerrain.init(mGfx, mAllocator);
    mCamera = { Vec3(0.0f, 6.0f, 4.0f), Vec3(0.0f, -4.0f, -35.0f), 55.0f, 0.1f, 150.0f };
    mPrevTime = platformTime();
}

void GameState::update() {
    constexpr f64 DELTA_TIME = 1.0 / 60.0;
    constexpr f64 MAX_DELTA_TIME = 0.25;

    f64 curTime = platformTime();
    f64 dt = curTime - mPrevTime;

    if (dt > MAX_DELTA_TIME) {
        dt = MAX_DELTA_TIME;
    }

    mAccumulator += dt;

    mInput.update(platformInputMask());
    while (mAccumulator >= DELTA_TIME) {
        sim();
        mAccumulator -= DELTA_TIME;
    }

    pres();
    
    mPrevTime = curTime;
}

void GameState::sim() {

}

void GameState::pres() {
    mGfx.renderBegin();
    mTerrain.render(mGfx, mCamera);
}

}
