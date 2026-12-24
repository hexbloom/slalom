#include "game.h"
#include "err.h"
#include "log.h"
#include "mem.h"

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
        logInfo("game state init"); 
    }

    void GameState::update(float time) {
        (void)time;
    }
}
