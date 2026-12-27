#pragma once

#include "core.h"
#include "input.h"
#include "log.h"

namespace Game {

void* platformAlloc(usize size, usize align);
void platformLog(LogLevel level, const char* msg, int len);
f64 platformGetTime();
InputMask platformGetInputMask();
void platformClearColor(float r, float g, float b, float a);
void platformClear();

}
