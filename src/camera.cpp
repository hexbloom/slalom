#include "camera.h"

namespace Game {
    Mat4 Camera::view() const {
        return Mat4::lookAt(pos, target, UP);
    }

    Mat4 Camera::proj(float aspect) const {
        return Mat4::perspective(degToRad(fov), aspect, nearPlane, farPlane);
    }
}
