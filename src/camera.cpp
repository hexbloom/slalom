#include "camera.h"
#include "player.h"

namespace Game {
    void Camera::init(Vec3 pos, Vec3 target, float fov, float nearPlane, float farPlane) {
        mPos = pos;
        mTarget = target;
        mFov = fov;
        mNearPlane = nearPlane;
        mFarPlane = farPlane;
    }

    void Camera::update(const Player& player) {
        Vec3 playerPos = player.pos();

        mPos = {
            playerPos.x,
            playerPos.y + 6.0f,
            playerPos.z + 8.0f
        };

        mTarget = {
            playerPos.x,
            playerPos.y - 4.0f,
            playerPos.z - 35.0f
        };
    }

    Mat4 Camera::view() const {
        return Mat4::lookAt(mPos, mTarget, UP);
    }

    Mat4 Camera::proj(float aspect) const {
        return Mat4::perspective(degToRad(mFov), aspect, mNearPlane, mFarPlane);
    }
}
