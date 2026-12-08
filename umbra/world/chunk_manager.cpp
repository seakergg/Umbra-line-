#include "world/chunk_manager.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

void ChunkManager::update(const glm::vec3& focus, int maxBuilds) {
    const int pcx = static_cast<int>(std::floor(focus.x / TerrainChunk::kCells));
    const int pcz = static_cast<int>(std::floor(focus.z / TerrainChunk::kCells));

    // Unload chunks that are clearly out of range (+1 gives some hysteresis).
    for (auto it = chunks_.begin(); it != chunks_.end();) {
        const int dx = std::abs(it->second->chunkX() - pcx);
        const int dz = std::abs(it->second->chunkZ() - pcz);
        if (std::max(dx, dz) > kViewRadius + 1) it = chunks_.erase(it);
        else ++it;
    }

    // Build missing chunks, nearest ring first.
    int builds = 0;
    for (int r = 0; r <= kViewRadius && builds < maxBuilds; ++r) {
        for (int dz = -r; dz <= r && builds < maxBuilds; ++dz) {
            for (int dx = -r; dx <= r && builds < maxBuilds; ++dx) {
                if (std::max(std::abs(dx), std::abs(dz)) != r) continue;
                const int cx = pcx + dx, cz = pcz + dz;
                const uint64_t k = key(cx, cz);
                if (chunks_.count(k)) continue;
                auto chunk = std::make_unique<TerrainChunk>();
                chunk->build(cx, cz, world_);
                chunks_.emplace(k, std::move(chunk));
                ++builds;
            }
        }
    }
}

void ChunkManager::draw(const TerrainRenderer& renderer) const {
    for (const auto& entry : chunks_) renderer.draw(*entry.second);
}
