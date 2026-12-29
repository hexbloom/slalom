#pragma once

#include "str.h"

namespace Game {

constexpr float PI        = 3.14159265358979323846f;
constexpr float TAU       = 6.28318530717958647692f;
constexpr float HALF_PI   = 1.57079632679489661923f;
constexpr float E         = 2.71828182845904523536f;
constexpr float LN2       = 0.69314718056f;
constexpr float EPSILON   = 1.19209290e-7f;
constexpr float SQRT2     = 1.41421356237f;

constexpr float FLOAT_INF = (1e30f * 1e30f);

template <typename T>
bool min(const T& a, const T& b) {
    return (a < b) ? a : b;
}

template <typename T>
bool max(const T& a, const T& b) {
    return (a < b) ? b : a;
}

template <typename T>
T clamp(const T& x, const T& min, const T& max) {
    if (x < min) {
        return min;
    }
    if (x > max) {
        return max;
    }
    return x;
}

template <typename T>
    requires(IsSigned<T>::value)
T sign(T x) {
    if (x < static_cast<T>(0)) {
        return static_cast<T>(-1);
    }
    if (x > static_cast<T>(0)) {
        return static_cast<T>(1);
    }
    return static_cast<T>(0);
}

bool isInf(float x);
bool isNaN(float x);
float abs(float x);
float floor(float x);
float ceil(float x);
float round(float x);
float invsqrt(float x);
float sqrt(float x);
float sin(float x);
float cos(float x);
float tan(float x);
float asin(float x);
float acos(float x);
float atan(float x);
float atan2(float y, float x);
float degToRad(float x);
float radToDeg(float x);

struct Vec3 {
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float inX, float inY, float inZ) : x(inX), y(inY), z(inZ) {}

    Vec3 operator+(Vec3 other) const;
    Vec3& operator+=(Vec3 other);

    Vec3 operator-(Vec3 other) const;
    Vec3& operator-=(Vec3 other);

    Vec3 operator*(Vec3 other) const;
    Vec3& operator*=(Vec3 other);

    Vec3 operator*(float val) const;
    Vec3& operator*=(float val);

    Vec3 operator/(Vec3 other) const;
    Vec3& operator/=(Vec3 other);

    Vec3 operator/(float val) const;
    Vec3& operator/=(float val);

    float len() const;
    float lenSq() const;

    static float dot(Vec3 a, Vec3 b);
    static Vec3 cross(Vec3 a, Vec3 b);
    static Vec3 normalize(Vec3 v);

    float x;
    float y;
    float z;
};

struct Mat4 {
    constexpr Mat4() : data{} {}

    f32& operator()(int row, int col);
    const f32& operator()(int row, int col) const;

    Mat4 operator*(Mat4 other) const;
    Mat4& operator*=(Mat4 other);

    static constexpr Mat4 identity() {
        Mat4 result = Mat4();
        result(0, 0) = 1.0f;
        result(1, 1) = 1.0f;
        result(2, 2) = 1.0f;
        result(3, 3) = 1.0f;
        return result;
    };

    static Mat4 perspective(float fovY, float aspect, float nearPlane, float farPlane);
    static Mat4 lookAt(Vec3 eye, Vec3 target, Vec3 up);

    float data[16];
};

void strFormat(Str& str, Vec3 val);
void strFormat(Str& str, const Mat4& val);

}
