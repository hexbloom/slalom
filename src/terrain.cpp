#include "terrain.h"
#include "shader.h"
#include "log.h"

namespace Game {

constexpr int TERRAIN_COLS = 64;
constexpr int TERRAIN_ROWS = 64;

constexpr float TERRAIN_WIDTH = 256.0f;
constexpr float TERRAIN_LENGTH = 256.0f;
constexpr float TERRAIN_SLOPE = 0.12f;

constexpr usize TERRAIN_VERTEX_COUNT = (TERRAIN_COLS - 1) * (TERRAIN_ROWS - 1) * 6;

void Terrain::init(Gfx& gfx, Allocator allocator) {
    GfxHandle vertShader = gfx.createShader(GfxShaderType::Vertex, VERTEX_SHADER);
    GfxHandle fragShader = gfx.createShader(GfxShaderType::Fragment, FRAGMENT_SHADER);
    if (vertShader == GFX_HANDLE_INVALID || fragShader == GFX_HANDLE_INVALID) {
        return;
    }

    mProgram = gfx.createProgram(vertShader, fragShader);
    if (mProgram == GFX_HANDLE_INVALID) {
        return;
    }

    constexpr usize TERRAIN_VERTEX_DATA_COUNT = TERRAIN_VERTEX_COUNT * 3;
    mVertices = allocator.createArray<float>(TERRAIN_VERTEX_DATA_COUNT);
    if (mVertices == nullptr) {
        return;
    }

    generateTerrain();

    mBuffer = gfx.createBuffer(mVertices, TERRAIN_VERTEX_DATA_COUNT);
}

void Terrain::render(Gfx& gfx, const Camera& camera) {
    gfx.setUniformMat4(mProgram, "uView", camera.view());
    gfx.setUniformMat4(mProgram, "uViewProj", camera.proj(gfx.aspectRatio()) * camera.view());
    gfx.draw(mProgram, mBuffer, TERRAIN_VERTEX_COUNT);
}

void Terrain::generateTerrain() {
    usize index = 0;

    for (int row = 0; row < TERRAIN_ROWS - 1; ++row) {
        float z0 = -TERRAIN_LENGTH * static_cast<float>(row) / (TERRAIN_ROWS - 1);
        float z1 = -TERRAIN_LENGTH * static_cast<float>(row + 1) / (TERRAIN_ROWS - 1);

        for (int col = 0; col < TERRAIN_COLS - 1; ++col) {
            float x0 = -TERRAIN_WIDTH * 0.5f + TERRAIN_WIDTH * static_cast<float>(col) / (TERRAIN_COLS - 1);
            float x1 = -TERRAIN_WIDTH * 0.5f + TERRAIN_WIDTH * static_cast<float>(col + 1) / (TERRAIN_COLS - 1);

            Vec3 a = { x0, terrainHeight(x0, z0), z0 };
            Vec3 b = { x1, terrainHeight(x1, z0), z0 };
            Vec3 c = { x0, terrainHeight(x0, z1), z1 };
            Vec3 d = { x1, terrainHeight(x1, z1), z1 };

            addVertex(index, a);
            addVertex(index, b);
            addVertex(index, c);

            addVertex(index, b);
            addVertex(index, d);
            addVertex(index, c);
        }
    }
}

float Terrain::terrainHeight(float x, float z) {
    (void)x;
    float distance = -z;
    return -TERRAIN_SLOPE * distance + 0.8f * sin(distance * 0.11f + z * 0.3f);
}

void Terrain::addVertex(usize& index, Vec3 vertex) {
    mVertices[index++] = vertex.x;
    mVertices[index++] = vertex.y;
    mVertices[index++] = vertex.z;
}

}
