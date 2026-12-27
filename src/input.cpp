#include "input.h"

namespace Game {

void Input::update(InputMask inputMask) {
    mPrev = mCur;
    mCur = inputMask;
}

}
