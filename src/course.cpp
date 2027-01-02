#include "course.h"
#include "geom.h"
#include "rand.h"
#include "shader.h"

namespace Game {

void Terrain::init(Gfx& gfx, Allocator allocator) {
    GfxHandle vertShader = gfx.createShader(GfxShaderType::Vertex, TERRAIN_VERTEX_SHADER);
    GfxHandle fragShader = gfx.createShader(GfxShaderType::Fragment, TERRAIN_FRAGMENT_SHADER);
    if (vertShader == GFX_HANDLE_INVALID || fragShader == GFX_HANDLE_INVALID) {
        return;
    }

    mProgram = gfx.createProgram(vertShader, fragShader);
    if (mProgram == GFX_HANDLE_INVALID) {
        return;
    }

    generateTerrain(allocator);

    mBuffer = gfx.createBuffer(mVertices.data(), mVertices.size());
}

void Terrain::render(Gfx& gfx, const Camera& camera) {
    gfx.setUniformMat4(mProgram, "uView", camera.view());
    gfx.setUniformMat4(mProgram, "uViewProj", camera.proj(gfx.aspectRatio()) * camera.view());
    gfx.draw(mProgram, mBuffer, mVertices.size());
}

float Terrain::heightAt(float x, float z) const {
    (void)x;
    float distance = -z;
    return -TERRAIN_SLOPE * distance + 0.8f * sin(distance * 0.11f + z * 0.3f);
}

void Terrain::generateTerrain(Allocator allocator) {
    mVertices = ArrayList<float>(allocator, TERRAIN_VERTEX_COUNT);

    for (int row = 0; row < TERRAIN_ROWS - 1; ++row) {
        float z0 = -TERRAIN_LENGTH * static_cast<float>(row) / (TERRAIN_ROWS - 1);
        float z1 = -TERRAIN_LENGTH * static_cast<float>(row + 1) / (TERRAIN_ROWS - 1);

        for (int col = 0; col < TERRAIN_COLS - 1; ++col) {
            float x0 = -TERRAIN_WIDTH * 0.5f + TERRAIN_WIDTH * static_cast<float>(col) / (TERRAIN_COLS - 1);
            float x1 = -TERRAIN_WIDTH * 0.5f + TERRAIN_WIDTH * static_cast<float>(col + 1) / (TERRAIN_COLS - 1);

            Vec3 a = { x0, heightAt(x0, z0), z0 };
            Vec3 b = { x1, heightAt(x1, z0), z0 };
            Vec3 c = { x0, heightAt(x0, z1), z1 };
            Vec3 d = { x1, heightAt(x1, z1), z1 };
            addQuad(mVertices, a, b, c, d);
        }
    }
}

void Gate::init(Gfx& gfx, Vec3 pos, const Terrain& terrain, Allocator allocator) {
    mPos = pos;
    mPos.y = terrain.heightAt(pos.x, pos.z);

    mVertices = ArrayList<float>(allocator);

    constexpr float POST_WIDTH = 0.15f;
    constexpr float POST_DEPTH = 0.15f;
    constexpr float POST_SPACING = 3.0f;

    float leftBoxX = mPos.x - POST_SPACING;
    float rightBoxX = mPos.x + POST_SPACING;
    Vec3 leftBoxPos = { leftBoxX, terrain.heightAt(leftBoxX, mPos.z), mPos.z };
    Vec3 rightBoxPos = { rightBoxX, terrain.heightAt(rightBoxX, mPos.z), mPos.z };
    addBox(mVertices, leftBoxPos, { POST_WIDTH, mHeight * 0.5f, POST_DEPTH });
    addBox(mVertices, rightBoxPos, { POST_WIDTH, mHeight * 0.5f, POST_DEPTH });
    mBuffer = gfx.createBuffer(mVertices.data(), mVertices.size());
}

void Gate::render(Gfx& gfx, const Camera& camera, GfxHandle program) {
    gfx.setUniformMat4(program, "uView", camera.view());
    gfx.setUniformMat4(program, "uViewProj", camera.proj(gfx.aspectRatio()) * camera.view());
    gfx.setUniformMat4(program, "uModel", Mat4::identity());

    gfx.draw(program, mBuffer, mVertices.size());
}

void Obstacle::init(Gfx& gfx, Vec3 pos, float radius, const Terrain& terrain, Allocator allocator) {
    mPos = pos;
    mRadius = radius;

    mPos.y = terrain.heightAt(pos.x, pos.z) + radius;

    Vec3 top = { mPos.x, mPos.y + radius, mPos.z };
    Vec3 bot = { mPos.x, mPos.y - radius, mPos.z };

    Vec3 left = { mPos.x - radius, mPos.y, mPos.z };
    Vec3 right = { mPos.x + radius, mPos.y, mPos.z };

    Vec3 front = { mPos.x, mPos.y, mPos.z + radius };
    Vec3 back = { mPos.x, mPos.y, mPos.z - radius };

    mVertices = ArrayList<float>(allocator);
    addTri(mVertices, top, front, right);
    addTri(mVertices, top, right, back);
    addTri(mVertices, top, back, left);
    addTri(mVertices, top, left, front);

    addTri(mVertices, bot, right, front);
    addTri(mVertices, bot, back, right);
    addTri(mVertices, bot, left, back);
    addTri(mVertices, bot, front, left);

    mBuffer = gfx.createBuffer(mVertices.data(), mVertices.size());
}

void Obstacle::render(Gfx& gfx, const Camera& camera, GfxHandle program) {
    gfx.setUniformMat4(program, "uView", camera.view());
    gfx.setUniformMat4(program, "uViewProj", camera.proj(gfx.aspectRatio()) * camera.view());
    gfx.setUniformMat4(program, "uModel", Mat4::identity());

    gfx.draw(program, mBuffer, mVertices.size());
}

void Course::init(Gfx& gfx, Allocator allocator, u64 seed) {
    mAllocator = allocator;

    Rand rand(seed);

    mTerrain.init(gfx, allocator);

    GfxHandle vertShader = gfx.createShader(GfxShaderType::Vertex, OBJECT_VERTEX_SHADER);
    GfxHandle fragShader = gfx.createShader(GfxShaderType::Fragment, OBJECT_FRAGMENT_SHADER);
    if (vertShader == GFX_HANDLE_INVALID || fragShader == GFX_HANDLE_INVALID) {
        return;
    }

    mObjectProgram = gfx.createProgram(vertShader, fragShader);
    if (mObjectProgram == GFX_HANDLE_INVALID) {
        return;
    }

    generateGates(gfx, rand);
    generateObstacles(gfx, rand);
}

void Course::render(Gfx& gfx, const Camera& camera) {
    mTerrain.render(gfx, camera);

    for (usize i = 0; i < mGates.size(); ++i) {
        mGates[i].render(gfx, camera, mObjectProgram);
    }

    for (usize i = 0; i < mObstacles.size(); ++i) {
        mObstacles[i].render(gfx, camera, mObjectProgram);
    }
}

void Course::generateGates(Gfx& gfx, Rand& rand) {
    constexpr usize GATE_COUNT = 12;
    constexpr float GATE_SPACING = 18.0f;
    constexpr float GATE_OFFSET = 3.0f;

    mGates = ArrayList<Gate>(mAllocator, GATE_COUNT);

    for (usize i = 0; i < GATE_COUNT; ++i) {
        float side = (i % 2 == 0) ? -1.0f : 1.0f;
        float randOffset = rand.range(-0.75f, 0.75f);

        Vec3 position = { side * GATE_OFFSET + randOffset, 0.0f, -20.0f - static_cast<float>(i) * GATE_SPACING };

        mGates.push(Gate());
        mGates[i].init(gfx, position, mTerrain, mAllocator);
    }
}

void Course::generateObstacles(Gfx& gfx, Rand& rand) {
    constexpr usize OBSTACLE_COUNT = 12;
    constexpr float OBSTACLE_SPACING = 18.0f;

    mObstacles = ArrayList<Obstacle>(mAllocator, OBSTACLE_COUNT);
    for (usize i = 0; i < OBSTACLE_COUNT; ++i) {
        float spacing = -11.0f - static_cast<float>(i) * OBSTACLE_SPACING;
        Vec3 position = { rand.range(-7.0f, 7.0f), 0.0f, spacing + rand.range(-3.0f, 3.0f) };

        float radius = rand.range(0.5f, 1.0f);

        mObstacles.push(Obstacle());
        mObstacles[i].init(gfx, position, radius, mTerrain, mAllocator);
    }
}

}
