#include "math.h"

namespace Game {

// https://github.com/z-libs/zmath.h

bool isInf(float x) {
    u32 u = bitCast<u32>(x);
    return (u & 0x7FFFFFFF) == 0x7F800000;
}

bool isNaN(float x) {
    u32 u = bitCast<u32>(x);
    return (u & 0x7F800000) == 0x7F800000 && (u & 0x007FFFFF) != 0;
}

float abs(float x) {
    u32 u = bitCast<u32>(x);
    u &= 0x7FFFFFFF;
    return bitCast<float>(u);
}

constexpr float NO_FRACT_LIMIT = 8388608.0f;

float floor(float x) {
    if (abs(x) >= NO_FRACT_LIMIT) 
    {
        return x;
    }
    int i = static_cast<int>(x);
    if (x < 0.0f && x != static_cast<float>(i)) 
    {
        return static_cast<float>(i - 1);
    }
    return static_cast<float>(i);
}

float ceil(float x) {
    if (abs(x) >= NO_FRACT_LIMIT) 
    {
        return x;
    }
    int i = static_cast<int>(x);
    if (x > 0.0f && x != static_cast<float>(i)) 
    {
        return static_cast<float>(i + 1);
    }
    return static_cast<float>(i);
}

float round(float x) {
    return (x >= 0.0f) ? floor(x + 0.5f) : ceil(x - 0.5f);
}

float invsqrt(float x) {
    float xHalf = 0.5f * x;
    u32 i = bitCast<u32>(x);
    i = 0x5f3759df - (i >> 1);
    x = bitCast<float>(i);
    x = x * (1.5f - xHalf * x * x);
    return x;
}

float sqrt(float x) {
    if (x <= 0.0f) 
    {
        return 0.0f;
    }
    float guess = x * invsqrt(x); 
    return 0.5f * (guess + x / guess);
}

float sin(float x) {
    constexpr float SIN_C0 = -0.1666666664f;
    constexpr float SIN_C1 = 0.0083333315f;
    constexpr float SIN_C2 = -0.0001984090f;
    constexpr float SIN_C3 = 0.0000027526f;

    float q = x * (1.0f / TAU);
    q = round(q);
    x -= q * TAU;

    if (x > HALF_PI) 
    {
        x = PI - x;
    }
    else if (x < -HALF_PI) 
    {
        x = -PI - x;
    }

    float x2 = x * x;
    return x * (1.0f + x2 * (SIN_C0 + x2 * (SIN_C1 + x2 * (SIN_C2 + x2 * SIN_C3))));
}

float cos(float x) {
    return sin(x + HALF_PI); 
}

float tan(float x) {
    float c = cos(x);
    if (abs(c) < 1e-5f) 
    {
        return 0.0f;
    }
    return sin(x) / c;
}

float asin(float x) {
    x = clamp(x, -1.0f, 1.0f);
    return atan(x / sqrt(1.0f - x * x));
}

float acos(float x) {
    return HALF_PI - asin(x); 
}

float atan(float x) {
    float sign = 1.0f;
    if (x < 0.0f) 
    { 
        x = -x; 
        sign = -1.0f; 
    }
    bool complement = (x > 1.0f);
    if (complement) 
    {
        x = 1.0f / x;
    }
    float x2 = x * x;
    float y = x * (0.99997726f + x2 * (-0.33262347f + x2 * (0.19354346f + 
              x2 * (-0.11643287f + x2 * (0.05265332f - x2 * 0.01172120f)))));
    if (complement) 
    {
        y = HALF_PI - y;
    }
    return sign * y;
}

float atan2(float y, float x) {
    if (x == 0.0f) 
    {
        return (y > 0.0f) ? HALF_PI : ((y < 0.0f) ? -HALF_PI : 0.0f);
    }
    float res = atan(y / x);
    if (x < 0.0f) 
    {
        res += (y >= 0.0f) ? PI : -PI;
    }
    return res;
}

float degToRad(float x) {
    return x * (PI / 180.0f); 
}

float radToDeg(float x) {
    return x * (180.0f / PI); 
}

Vec3 Vec3::operator+(Vec3 other) const {
    Vec3 result = *this;
    result += other;
    return result;
}

Vec3& Vec3::operator+=(Vec3 other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

Vec3 Vec3::operator-(Vec3 other) const {
    Vec3 result = *this;
    result -= other;
    return result;
}

Vec3& Vec3::operator-=(Vec3 other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

Vec3 Vec3::operator*(Vec3 other) const {
    Vec3 result = *this;
    result *= other;
    return result;
}

Vec3& Vec3::operator*=(Vec3 other) {
    x *= other.x;
    y *= other.y;
    z *= other.z;
    return *this;
}

Vec3 Vec3::operator*(float val) const {
    Vec3 result = *this;
    result *= val;
    return result;
}

Vec3& Vec3::operator*=(float val) {
    x *= val;
    y *= val;
    z *= val;
    return *this;
}

Vec3 Vec3::operator/(Vec3 other) const {
    Vec3 result = *this;
    result /= other;
    return result;
}

Vec3& Vec3::operator/=(Vec3 other) {
    x /= other.x;
    y /= other.y;
    z /= other.z;
    return *this;
}

Vec3 Vec3::operator/(float val) const {
    Vec3 result = *this;
    result /= val;
    return result;
}

Vec3& Vec3::operator/=(float val) {
    x /= val;
    y /= val;
    z /= val;
    return *this;
}

float Vec3::len() const {
    return sqrt(lenSq());
}

float Vec3::lenSq() const {
    return dot(*this, *this);
}

float Vec3::dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 Vec3::cross(Vec3 a, Vec3 b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

Vec3 Vec3::normalize(Vec3 v) {
    float len = v.len();
    return len == 0.0f ? Vec3() : v / len;
}

f32& Mat4::operator()(int row, int col) {
    return data[col * 4 + row];
}

const f32& Mat4::operator()(int row, int col) const {
    return data[col * 4 + row];
}

Mat4 Mat4::operator*(Mat4 other) const {
    Mat4 result = *this;
    result *= other;
    return result;
}

Mat4& Mat4::operator*=(Mat4 other) {
    Mat4 result = {};
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            for (int k = 0; k < 4; ++k) {
                result(j, i) += (*this)(j, k) * other(k, i);
            }
        }
    }

    *this = result;
    return *this;
}

void Mat4::setPos(Vec3 pos) {
    (*this)(0, 3) = pos.x;
    (*this)(1, 3) = pos.y;
    (*this)(2, 3) = pos.z;
}

Mat4 Mat4::perspective(float fovY, float aspect, float nearPlane, float farPlane) {
    float f = 1.0f / tan(fovY * 0.5f);

    Mat4 result = Mat4();
    result(0, 0) = f / aspect;
    result(1, 1) = f;
    result(2, 2) = (farPlane + nearPlane) / (nearPlane - farPlane);
    result(2, 3) = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
    result(3, 2) = -1.0f;

    return result;
}

Mat4 Mat4::lookAt(Vec3 eye, Vec3 target, Vec3 up) {
    Vec3 forward = Vec3::normalize(target - eye);
    Vec3 right = Vec3::normalize(Vec3::cross(forward, up));
    Vec3 cameraUp = Vec3::cross(right, forward);

    Mat4 result = Mat4::identity(); 

    result(0, 0) = right.x;
    result(0, 1) = right.y;
    result(0, 2) = right.z;
    result(0, 3) = -Vec3::dot(right, eye);

    result(1, 0) = cameraUp.x;
    result(1, 1) = cameraUp.y;
    result(1, 2) = cameraUp.z;
    result(1, 3) = -Vec3::dot(cameraUp, eye);

    result(2, 0) = -forward.x;
    result(2, 1) = -forward.y;
    result(2, 2) = -forward.z;
    result(2, 3) = Vec3::dot(forward, eye);

    return result;
}

void strFormat(Str& str, Vec3 val) {
    str.append("{ ");
    str.append(val.x);
    str.append(", ");
    str.append(val.y);
    str.append(", ");
    str.append(val.z);
    str.append(" }");
}

void strFormat(Str& str, const Mat4& val) {
    for (int i = 0; i < 4; ++i) {
        str.append("{ ");
        for (int j = 0; j < 4; ++j) {
            str.append(val(i, j));
            if (j < 3) {
                str.append(", ");
            }
        }
        if (i < 3) {
            str.append(" }, ");
        } else {
            str.append(" }");
        }
    }
}

}
