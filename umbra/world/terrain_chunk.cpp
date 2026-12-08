#include "world/terrain_chunk.h"

#include <cstdint>
#include <vector>

TerrainChunk::~TerrainChunk() {
    if (ebo_) gl::DeleteBuffers(1, &ebo_);
    if (vbo_) gl::DeleteBuffers(1, &vbo_);
    if (vao_) gl::DeleteVertexArrays(1, &vao_);
}

void TerrainChunk::build(int chunkX, int chunkZ, const WorldGen& world) {
    cx_ = chunkX;
    cz_ = chunkZ;

    constexpr int w = kCells + 1;  // vertices per side
    static_assert(w * w <= 65536, "uint16 indices are not enough");
    constexpr int kFloatsPerVertex = 4;

    // Positions are chunk-local; the world offset is applied in the shader.
    std::vector<float> verts;
    verts.reserve(static_cast<size_t>(w) * w * kFloatsPerVertex);
    for (int z = 0; z < w; ++z) {
        for (int x = 0; x < w; ++x) {
            const TerrainSample s = world.sample(originX() + static_cast<float>(x),
                                                 originZ() + static_cast<float>(z));
            verts.push_back(static_cast<float>(x));
            verts.push_back(s.height);
            verts.push_back(static_cast<float>(z));
            verts.push_back(s.temperature);
        }
    }

    // Two counter-clockwise triangles per cell (front face points up).
    std::vector<uint16_t> idx;
    idx.reserve(static_cast<size_t>(kCells) * kCells * 6);
    for (int z = 0; z < kCells; ++z) {
        for (int x = 0; x < kCells; ++x) {
            const uint16_t i00 = static_cast<uint16_t>(z * w + x);
            const uint16_t i10 = static_cast<uint16_t>(z * w + x + 1);
            const uint16_t i01 = static_cast<uint16_t>((z + 1) * w + x);
            const uint16_t i11 = static_cast<uint16_t>((z + 1) * w + x + 1);
            idx.insert(idx.end(), {i00, i01, i10, i10, i01, i11});
        }
    }
    indexCount_ = static_cast<GLsizei>(idx.size());

    gl::GenVertexArrays(1, &vao_);
    gl::BindVertexArray(vao_);

    gl::GenBuffers(1, &vbo_);
    gl::BindBuffer(GL_ARRAY_BUFFER, vbo_);
    gl::BufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(verts.size() * sizeof(float)),
                   verts.data(), GL_STATIC_DRAW);
    const GLsizei stride = kFloatsPerVertex * sizeof(float);
    gl::EnableVertexAttribArray(0);
    gl::VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
    gl::EnableVertexAttribArray(1);
    gl::VertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, stride,
                            reinterpret_cast<const void*>(3 * sizeof(float)));

    gl::GenBuffers(1, &ebo_);
    gl::BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    gl::BufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(idx.size() * sizeof(uint16_t)),
                   idx.data(), GL_STATIC_DRAW);

    gl::BindVertexArray(0);
}

void TerrainChunk::draw() const {
    gl::BindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_SHORT, nullptr);
}
