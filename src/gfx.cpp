#include "gfx.h"
#include "platform.h"

namespace Game {

void Gfx::init() {
    platformClearColor(1.0f, 0.0f, 0.0f, 1.0f);
}

void Gfx::render() {
    platformClear(); 
}

}
