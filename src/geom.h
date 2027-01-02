#pragma once

#include "arrayList.h"
#include "math.h"

namespace Game {

void addVertex(ArrayList<float>& vertices, Vec3 v);
void addTri(ArrayList<float>& vertices, Vec3 a, Vec3 b, Vec3 c);
void addQuad(ArrayList<float>& vertices, Vec3 a, Vec3 b, Vec3 c, Vec3 d);
void addBox(ArrayList<float>& vertices, Vec3 center, Vec3 halfSize);

}
