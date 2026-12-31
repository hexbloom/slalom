#include "rand.h"
#include "math.h"

namespace {

using u64 = Game::u64;

// https://rosettacode.org/wiki/Pseudo-random_numbers/Splitmix64
static u64 nextSplitMix64(u64 state) {
    state += 0x9e3779b97f4a7c15;
    u64 z = state;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
    z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
    return z ^ (z >> 31);
}

static u64 rotl(u64 x, int k) {
    return (x << k) | (x >> (64 - k));
}

}

namespace Game {

Rand::Rand(u64 seed) {
    mData[0] = seed;
    mData[1] = nextSplitMix64(mData[0]);
    mData[2] = nextSplitMix64(mData[1]);
    mData[3] = nextSplitMix64(mData[2]);
}
    
// https://prng.di.unimi.it/xoshiro256plusplus.c
u64 Rand::nextRaw() {
	u64 result = rotl(mData[0] + mData[3], 23) + mData[0];
	u64 t = mData[1] << 17;

	mData[2] ^= mData[0];
	mData[3] ^= mData[1];
	mData[1] ^= mData[2];
	mData[0] ^= mData[3];

	mData[2] ^= t;

	mData[3] = rotl(mData[3], 45);

	return result;
}

float Rand::next() {
    return static_cast<f32>(nextRaw() >> 40) * 0x1.0p-24f;
}

float Rand::range(float min, float max) {
    if (min >= max) {
        return min;
    }
    return min + (next() * (max - min));
}

int Rand::rangeInt(int min, int max) {
    if (min >= max) {
        return min;
    }

    u64 diff = static_cast<u64>(max - min);
    return static_cast<int>(nextRaw() % diff) + min;
}

}
