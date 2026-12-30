#pragma once

#include "camera.h"
#include "gfx.h"
#include "mem.h"

namespace Game {

class Terrain {
public:
    Terrain() : mVertices(nullptr), mProgram(GFX_HANDLE_INVALID), mBuffer(GFX_HANDLE_INVALID) {}

    void init(Gfx& gfx, Allocator allocator);
    void render(Gfx& gfx, const Camera& camera);

    float heightAt(float x, float z) const;
private:
    void generateTerrain();
    void addVertex(usize& index, Vec3 vertex);

    float* mVertices;
    GfxHandle mProgram;
    GfxHandle mBuffer;
};

}
