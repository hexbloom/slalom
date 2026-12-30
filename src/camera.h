#pragma once

#include "math.h"

namespace Game {

class Player;

class Camera {
public:
    void init(Vec3 pos, Vec3 target, float fov, float nearPlane, float farPlane);
    void update(const Player& player);

    Mat4 view() const;
    Mat4 proj(float aspect) const;

    static constexpr Vec3 UP = { 0.0f, 1.0f, 0.0f };

private:
    Vec3 mPos = Vec3();
    Vec3 mTarget = Vec3();
    float mFov = 0.0f;
    float mNearPlane = 0.0f;
    float mFarPlane = 0.0f;
};

}
