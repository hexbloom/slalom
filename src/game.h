#pragma once

#include "input.h"
#include "mem.h"

namespace Game {

class GameState {
public:
    GameState() : mMem(), mInput(), mPrevTime(0), mAccumulator(0) {}

    static void bootstrap();
    static GameState& get();

    void init();
    void update();
private:
    void sim();
    void pres();

    static GameState sInstance;

    Mem mMem;
    Input mInput;
    f64 mPrevTime;
    f64 mAccumulator;
};

}
