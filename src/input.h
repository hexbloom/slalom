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
    Input() : mCur(InputMask::None) {}
    void update();

    bool isDown(InputMask input) const;
private:
    InputMask mCur; 
};

}
