#pragma once
// Small, fast, deterministic 2D noise (no lookup tables, no allocations).
#include <cmath>
#include <cstdint>

namespace noise {

inline uint32_t hash(int x, int z, uint32_t seed) {
    uint32_t h = static_cast<uint32_t>(x) * 374761393u + static_cast<uint32_t>(z) * 668265263u +
                 seed * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

// Gradient (Perlin-style) noise, roughly in [-1, 1].
inline float gradient(float x, float z, uint32_t seed) {
    static constexpr float kDirs[8][2] = {{1.0f, 0.0f},       {-1.0f, 0.0f},      {0.0f, 1.0f},
                                          {0.0f, -1.0f},      {0.7071f, 0.7071f}, {-0.7071f, 0.7071f},
                                          {0.7071f, -0.7071f}, {-0.7071f, -0.7071f}};
    const float fx = std::floor(x), fz = std::floor(z);
    const int xi = static_cast<int>(fx), zi = static_cast<int>(fz);
    const float dx = x - fx, dz = z - fz;

    auto corner = [&](int cx, int cz, float ox, float oz) {
        const float* g = kDirs[hash(xi + cx, zi + cz, seed) & 7u];
        return g[0] * ox + g[1] * oz;
    };
    const float n00 = corner(0, 0, dx, dz);
    const float n10 = corner(1, 0, dx - 1.0f, dz);
    const float n01 = corner(0, 1, dx, dz - 1.0f);
    const float n11 = corner(1, 1, dx - 1.0f, dz - 1.0f);

    const float u = dx * dx * dx * (dx * (dx * 6.0f - 15.0f) + 10.0f);
    const float v = dz * dz * dz * (dz * (dz * 6.0f - 15.0f) + 10.0f);
    const float a = n00 + u * (n10 - n00);
    const float b = n01 + u * (n11 - n01);
    return (a + v * (b - a)) * 1.4142f;
}

// Fractal sum of gradient noise, normalised to roughly [-1, 1].
inline float fbm(float x, float z, uint32_t seed, int octaves) {
    float sum = 0.0f, amp = 1.0f, norm = 0.0f, freq = 1.0f;
    for (int i = 0; i < octaves; ++i) {
        sum += amp * gradient(x * freq, z * freq, seed + static_cast<uint32_t>(i) * 101u);
        norm += amp;
        amp *= 0.5f;
        freq *= 2.0f;
    }
    return sum / norm;
}

}  // namespace noise
