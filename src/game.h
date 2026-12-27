#pragma once

#include "mem.h"

namespace Game {

class GameState {
public:
    GameState() : mMem(), mPrevTime(0), mAccumulator(0) {}

    static void bootstrap();
    static GameState& get();

    void init();
    void update();
private:
    void sim();
    void pres();

    static GameState sInstance;

    Mem mMem;
    f64 mPrevTime;
    f64 mAccumulator;
};

}
