#include "world/world_gen.h"

#include <algorithm>
#include <cmath>

#include "world/noise.h"

namespace {

float smoothstep(float a, float b, float x) {
    const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

}  // namespace

float WorldGen::temperature(float x, float z) const {
    // The band meanders a little along X so zone borders are not straight lines.
    const float meander = 60.0f * noise::gradient(x * 0.004f, 17.3f, seed_ + 7u);
    const float s = (z - bandCenterZ + meander) / kZoneScale;
    return -std::tanh(0.9f * s);
}

float WorldGen::temperatureCelsius(float x, float z) const {
    const float t = temperature(x, z);
    const float base = t >= 0.0f ? 18.0f + 77.0f * t     // up to +95 C on the sun side
                                 : 18.0f + 88.0f * t;    // down to -70 C on the dark side
    return base + 2.0f * noise::fbm(x * 0.03f, z * 0.03f, seed_ + 41u, 2);
}

float WorldGen::heightFor(float x, float z, float t) const {
    const float wHot = smoothstep(0.2f, 0.75f, t);
    const float wCold = smoothstep(0.2f, 0.75f, -t);
    const float wMild = 1.0f - std::max(wHot, wCold);

    float h = 0.0f;
    if (wMild > 0.0f) {  // twilight: gentle hills
        h += wMild * (10.0f * noise::fbm(x * 0.008f, z * 0.008f, seed_, 4) +
                      0.6f * noise::fbm(x * 0.05f, z * 0.05f, seed_ + 11u, 2));
    }
    if (wHot > 0.0f) {  // sun side: long dunes, stretched along X
        h += wHot * (20.0f * noise::fbm(x * 0.005f, z * 0.011f, seed_ + 23u, 3) +
                     0.5f * noise::fbm(x * 0.12f, z * 0.12f, seed_ + 29u, 1));
    }
    if (wCold > 0.0f) {  // dark side: sharp ridged ice
        const float r = 1.0f - std::fabs(noise::fbm(x * 0.01f, z * 0.01f, seed_ + 31u, 4));
        h += wCold * (16.0f * r * r - 6.0f);
    }
    return h;
}

TerrainSample WorldGen::sample(float x, float z) const {
    const float t = temperature(x, z);
    return {heightFor(x, z, t), t};
}

Zone WorldGen::zoneOf(float t) {
    if (t > 0.35f) return Zone::Sun;
    if (t < -0.35f) return Zone::Dark;
    return Zone::Twilight;
}

const char* WorldGen::zoneName(Zone zone) {
    switch (zone) {
        case Zone::Sun: return "Sun side";
        case Zone::Dark: return "Dark side";
        default: return "Twilight";
    }
}
