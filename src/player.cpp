#include "player.h"
#include "input.h"
#include "terrain.h"
#include "time.h"

namespace Game {

void Player::init(Vec3 pos, float moveSpeed, float turnSpeed, float bounds, const Terrain& terrain) {
    mPos = pos;
    mMoveSpeed = moveSpeed;
    mTurnSpeed = turnSpeed;
    mBounds = bounds;

    snapToTerrain(terrain);
}

void Player::update(const Input& input, const Terrain& terrain) {
    float dir = 0.0f;

    if (input.isDown(InputMask::Left)) {
        dir -= 1.0f;
    }

    if (input.isDown(InputMask::Right)) {
        dir += 1.0f;
    }

    mPos.x += dir * mTurnSpeed * DELTA_TIME;
    mPos.x = clamp(mPos.x, -mBounds, mBounds);

    mPos.z -= mMoveSpeed * DELTA_TIME;

    snapToTerrain(terrain);
}

void Player::snapToTerrain(const Terrain& terrain) {
    mPos.y = terrain.heightAt(mPos.x, mPos.z) + 0.5f;
}

}
