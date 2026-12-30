#pragma once

#include "math.h"

namespace Game {

class Input;
class Terrain;

class Player {
public:
    void init(Vec3 pos, float moveSpeed, float turnSpeed, float bounds, const Terrain& terrain);
    void update(const Input& input, const Terrain& terrain);

    Vec3 pos() const { return mPos; }

private:
    void snapToTerrain(const Terrain& terrain);

    Vec3 mPos = Vec3();
    float mMoveSpeed = 0.0f;
    float mTurnSpeed = 0.0f;
    float mBounds = 0.0f;
};

}
