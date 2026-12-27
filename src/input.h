#pragma once

#include "core.h"

namespace Game {

enum class InputMask : u8 {
    None = 0,
    Left = 1 << 0,
    Right = 1 << 1,
};

class Input {
public:
    Input() : mCur(InputMask::None), mPrev(InputMask::None) {}
    void update(InputMask inputMask);
private:
    InputMask mCur; 
    InputMask mPrev;
};

}
