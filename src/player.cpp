#include "player.h"
#include "course.h"
#include "geom.h"
#include "input.h"
#include "time.h"
#include "shader.h"

namespace Game {

void Player::init(Gfx& gfx, const Course& course, Allocator allocator) {
    GfxHandle vertShader = gfx.createShader(GfxShaderType::Vertex, OBJECT_VERTEX_SHADER);
    GfxHandle fragShader = gfx.createShader(GfxShaderType::Fragment, OBJECT_FRAGMENT_SHADER);
    if (vertShader == GFX_HANDLE_INVALID || fragShader == GFX_HANDLE_INVALID) {
        return;
    }

    mProgram = gfx.createProgram(vertShader, fragShader);
    if (mProgram == GFX_HANDLE_INVALID) {
        return;
    }

    snapToTerrain(course.terrain());

    mVertices = ArrayList<float>(allocator);
    addBox(mVertices, mPos, { 0.4f, 0.5f, 0.3f });

    mBuffer = gfx.createBuffer(mVertices.data(), mVertices.size());
}

void Player::update(const Input& input, const Course& course) {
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

    snapToTerrain(course.terrain());
}

void Player::render(Gfx& gfx, const Camera& camera) {
    Mat4 model = Mat4::identity();
    model.setPos(mPos);

    gfx.setUniformMat4(mProgram, "uView", camera.view());
    gfx.setUniformMat4(mProgram, "uViewProj", camera.proj(gfx.aspectRatio()) * camera.view());
    gfx.setUniformMat4(mProgram, "uModel", model);

    gfx.draw(mProgram, mBuffer, mVertices.size());
}

void Player::snapToTerrain(const Terrain& terrain) {
    mPos.y = terrain.heightAt(mPos.x, mPos.z) + 0.5f;
}

}
