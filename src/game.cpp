#include "game.h"
#include "err.h"
#include "log.h"
#include "platform.h"

namespace Game {

GameState GameState::sInstance;

void GameState::bootstrap() {
    constexpr usize GAME_MEM_SIZE = 16 * 1024;
    constexpr usize GAME_MEM_ALIGN = 16;
    sInstance.mMem.init(GAME_MEM_SIZE, GAME_MEM_ALIGN);
    if (errExists("mem")) {
        return;
    }
}

GameState& GameState::get() {
    return sInstance;
}

void GameState::init() {
    mGfx.init();
    mPrevTime = platformGetTime();
}

void GameState::update() {
    constexpr f64 DELTA_TIME = 1.0 / 60.0;
    constexpr f64 MAX_DELTA_TIME = 0.25;

    f64 curTime = platformGetTime();
    f64 dt = curTime - mPrevTime;

    if (dt > MAX_DELTA_TIME) {
        dt = MAX_DELTA_TIME;
    }

    mAccumulator += dt;

    mInput.update(platformGetInputMask());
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
