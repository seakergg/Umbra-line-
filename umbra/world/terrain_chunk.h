#pragma once
#include "engine/gl_loader.h"
#include "world/world_gen.h"

// One square patch of terrain, built once and kept on the GPU.
// Vertex = position (3 floats) + normalised temperature (1 float).
class TerrainChunk {
public:
    static constexpr int kCells = 64;  // cells per side, 1 world unit each

    TerrainChunk() = default;
    ~TerrainChunk();
    TerrainChunk(const TerrainChunk&) = delete;
    TerrainChunk& operator=(const TerrainChunk&) = delete;

    void build(int chunkX, int chunkZ, const WorldGen& world);
    void draw() const;

    int chunkX() const { return cx_; }
    int chunkZ() const { return cz_; }
    float originX() const { return static_cast<float>(cx_ * kCells); }
    float originZ() const { return static_cast<float>(cz_ * kCells); }

private:
    GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;
    GLsizei indexCount_ = 0;
    int cx_ = 0, cz_ = 0;
};
