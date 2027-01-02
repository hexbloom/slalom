#pragma once

#include "arrayList.h"
#include "camera.h"
#include "gfx.h"
#include "math.h"
#include "mem.h"
#include "player.h"
#include "rand.h"

namespace Game {

class Terrain {
public:
    void init(Gfx& gfx, Allocator allocator);
    void render(Gfx& gfx, const Camera& camera);

    float heightAt(float x, float z) const;
private:
    static constexpr int TERRAIN_COLS = 64;
    static constexpr int TERRAIN_ROWS = 64;
    static constexpr float TERRAIN_WIDTH = 256.0f;
    static constexpr float TERRAIN_LENGTH = 256.0f;
    static constexpr float TERRAIN_SLOPE = 0.12f;
    static constexpr usize TERRAIN_VERTEX_COUNT = (TERRAIN_COLS - 1) * (TERRAIN_ROWS - 1) * 6;

    void generateTerrain(Allocator allocator);

    ArrayList<float> mVertices;
    GfxHandle mProgram = GFX_HANDLE_INVALID;
    GfxHandle mBuffer = GFX_HANDLE_INVALID;
};

enum class GateResult : u8 {
    None,
    Pass,
    Miss,
};

class Gate {
public:
    void init(Gfx& gfx, Vec3 position, const Terrain& terrain, Allocator allocator);
    void render(Gfx& gfx, const Camera& camera, GfxHandle program);

    GateResult checkPlayerCrossed(const Player& player);

private:
    Vec3 mPos;
    Vec3 mLastPlayerPos;
    bool mHasLastPlayerPos = false;
    GateResult mResult = GateResult::None;
    float mWidth = 5.0f;
    float mHeight = 3.0f;
    ArrayList<float> mVertices;
    GfxHandle mBuffer = GFX_HANDLE_INVALID;
};

class Collectible {
public:
    void init(Gfx& gfx, Vec3 position, float radius, const Terrain& terrain, Allocator allocator);
    void render(Gfx& gfx, const Camera& camera, GfxHandle program);

    bool tryCollect(const Player& player);

private:
    Vec3 mPos = {};
    float mRadius = 0.75f;
    bool mCollected = false;
    ArrayList<float> mVertices;
    GfxHandle mBuffer = GFX_HANDLE_INVALID;
};

class Course {
public:
    void init(Gfx& gfx, Allocator allocator, u64 seed);
    void update(const Player& player);
    void render(Gfx& gfx, const Camera& camera);

    inline Terrain& terrain() { return mTerrain; };
    inline const Terrain& terrain() const { return mTerrain; }

    bool complete() const { return mComplete; }

private:
    void generateGates(Gfx& gfx, Rand& rand);
    void generateCollectibles(Gfx& gfx, Rand& rand);

    Terrain mTerrain;

    ArrayList<Gate> mGates;
    ArrayList<Collectible> mCollectibles;
    Allocator mAllocator;

    static constexpr float START_Z = -8.0f;
    static constexpr float GATE_PENALTY = 3.0f;
    static constexpr u32 COLLECTIBLE_SCORE = 100;

    int mGatePassCount = 0;
    int mGateMissCount = 0;
    int mCollectCount = 0;
    int mScore = 0;

    float mElapsedTime = 0.0;
    float mPenaltyTime = 0.0;

    float mEndZ = -240.0f;

    GfxHandle mObjectProgram = GFX_HANDLE_INVALID;

    bool mComplete = false;
};

}
