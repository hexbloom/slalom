#include "game.h"
#include "err.h"
#include "log.h"
#include "platform.h"

namespace Game {

GameState* GameState::sInstance = nullptr;

void GameState::bootstrap() {
    constexpr usize GAME_MEM_SIZE = 16 * 1024;
    void* gamePtr = platformMemAlloc(GAME_MEM_SIZE, alignof(GameState));
    if (gamePtr == nullptr) {
        return;
    }

    uptr memPtr = reinterpret_cast<uptr>(gamePtr) + sizeof(GameState);
    usize memSize = GAME_MEM_SIZE - (memPtr - reinterpret_cast<uptr>(gamePtr));

    sInstance = reinterpret_cast<GameState*>(gamePtr);
    *sInstance = GameState(reinterpret_cast<void*>(memPtr), memSize);
}

GameState* GameState::get() {
    return sInstance;
}

void GameState::init() {
    mGfx.init();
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
    mGfx.render();
}

}
