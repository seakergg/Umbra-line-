#pragma once
#include <glm/glm.hpp>

#include "render/shader.h"
#include "world/terrain_chunk.h"

// Draws terrain chunks. Constant uniforms (palette, light) are set once in
// init(); only the camera uniforms change per frame.
class TerrainRenderer {
public:
    bool init();
    void begin(const glm::mat4& viewProj, const glm::vec3& camPos) const;
    void draw(const TerrainChunk& chunk) const;

private:
    ShaderProgram program_;
    GLint uViewProj_ = -1, uCamPos_ = -1, uOffset_ = -1;
};
