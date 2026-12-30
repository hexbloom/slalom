#pragma once

#include "math.h"

namespace Game {

class Input;
class Terrain;

class Player {
public:
    Player() : mPos(), mMoveSpeed(0.0f), mTurnSpeed(0.0f), mBounds(0.0f) {}

    void init(Vec3 pos, float moveSpeed, float turnSpeed, float bounds, const Terrain& terrain);
    void update(const Input& input, const Terrain& terrain);

    Vec3 pos() const { return mPos; }

private:
    void snapToTerrain(const Terrain& terrain);

    Vec3 mPos;
    float mMoveSpeed;
    float mTurnSpeed;
    float mBounds;
};

}
