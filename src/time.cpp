#include "time.h"
#include "platform.h"

namespace Game {
    f64 timeElapsed() {
        return platformTimeElapsed();
    }
}
