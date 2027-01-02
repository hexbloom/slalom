#pragma once

#include "arrayList.h"
#include "gfx.h"
#include "math.h"

namespace Game {

class Input;
class Terrain;
class Camera;
class Course;

class Player {
public:
    void init(Gfx& gfx, const Course& course, Allocator allocator);
    void update(const Input& input, const Course& course);
    void render(Gfx& gfx, const Camera& camera);

    Vec3 pos() const { return mPos; }
    float halfWidth() const { return 0.4f; }
    float collectRadius() const { return 2.0f; }

private:
    void snapToTerrain(const Terrain& terrain);

    Vec3 mPos = { 0.0f, 0.0f, -2.0f };
    float mMoveSpeed = 18.0f;
    float mTurnSpeed = 10.0f;
    float mBounds = 8.0f;

    GfxHandle mProgram = GFX_HANDLE_INVALID;
    ArrayList<float> mVertices;
    GfxHandle mBuffer = GFX_HANDLE_INVALID;
};

}
