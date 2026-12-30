#include "input.h"
#include "platform.h"

namespace Game {

void Input::update() {
    mCur = platformGetInputMask();
}

bool Input::isDown(InputMask input) const {
    return (static_cast<u8>(mCur) & static_cast<u8>(input)) != 0;
}

}
