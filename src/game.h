#pragma once

#include "mem.h"

namespace Game {
    class GameState {
    public:
        GameState() : mMem() {}

        static void bootstrap();
        static GameState& get();

        void init();
        void update(float time);
    private:
        static GameState sInstance;

        Mem mMem;
    };

}
