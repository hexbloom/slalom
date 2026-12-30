#pragma once

#include "math.h"

namespace Game {

struct Camera {
    Mat4 view() const;
    Mat4 proj(float aspect) const;

    static constexpr Vec3 UP = { 0, 1, 0 };

    Vec3 pos;
    Vec3 target;
    float fov;
    float nearPlane;
    float farPlane;
};

}
