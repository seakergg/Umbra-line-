#pragma once
#include <glm/glm.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <unordered_map>

#include "render/terrain_renderer.h"
#include "world/terrain_chunk.h"
#include "world/world_gen.h"

// Streams terrain chunks around a focus point: builds the nearest missing
// chunks first (limited per call so frames stay smooth) and unloads far ones.
class ChunkManager {
public:
    static constexpr int kViewRadius = 6;       // chunks in every direction
    static constexpr int kBuildsPerFrame = 2;

    explicit ChunkManager(const WorldGen& world) : world_(world) {}

    void update(const glm::vec3& focus, int maxBuilds = kBuildsPerFrame);
    void draw(const TerrainRenderer& renderer) const;
    size_t size() const { return chunks_.size(); }

private:
    static uint64_t key(int cx, int cz) {
        return (static_cast<uint64_t>(static_cast<uint32_t>(cx)) << 32) | static_cast<uint32_t>(cz);
    }

    const WorldGen& world_;
    std::unordered_map<uint64_t, std::unique_ptr<TerrainChunk>> chunks_;
};
