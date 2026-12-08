#pragma once
#include <cstdint>

// Temperature is stored normalised: -1 = frozen dark side, 0 = twilight band,
// +1 = scorched sun side.
struct TerrainSample {
    float height;
    float temperature;
};

enum class Zone { Sun, Twilight, Dark };

// Procedural world: three zones along the Z axis (sun side at -Z, dark side at +Z).
// Everything is a pure function of (x, z, seed, bandCenterZ), so the server and
// every client generate identical terrain from the seed alone.
class WorldGen {
public:
    static constexpr float kZoneScale = 320.0f;  // distance (units) over which the zones blend

    // Hook for the wobble (a later milestone moves the habitable band by changing this).
    float bandCenterZ = 0.0f;

    explicit WorldGen(uint32_t seed = 1337u) : seed_(seed) {}
    uint32_t seed() const { return seed_; }

    TerrainSample sample(float x, float z) const;  // height + temperature in one pass
    float height(float x, float z) const { return sample(x, z).height; }
    float temperature(float x, float z) const;     // normalised, -1..1
    float temperatureCelsius(float x, float z) const;

    static Zone zoneOf(float normalizedTemperature);
    static const char* zoneName(Zone zone);

private:
    float heightFor(float x, float z, float temperature) const;
    uint32_t seed_;
};
