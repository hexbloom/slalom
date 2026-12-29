#include "err.h"

namespace Game {

static bool sHasErr;

void errSet(bool hasErr) {
    sHasErr = hasErr;
}

bool errExists() {
    return sHasErr;
}

}
