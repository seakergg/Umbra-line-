#pragma once
#include <cstdint>
#include <vector>

#include "render/shader.h"

// Batched 2D rectangles in pixel coordinates (origin top-left).
// Usage per frame: begin(w, h) -> rect(...) calls -> flush().
// Colours are 0xRRGGBBAA (see palette::rgba).
class HudRenderer {
public:
    HudRenderer() = default;
    ~HudRenderer();
    HudRenderer(const HudRenderer&) = delete;
    HudRenderer& operator=(const HudRenderer&) = delete;

    bool init();
    void begin(int screenW, int screenH);
    void rect(float x, float y, float w, float h, uint32_t rgba);
    void flush();

private:
    struct Vertex {
        float x, y;
        uint8_t r, g, b, a;
    };

    ShaderProgram program_;
    GLuint vao_ = 0, vbo_ = 0;
    GLint uScreen_ = -1;
    float screenW_ = 1.0f, screenH_ = 1.0f;
    std::vector<Vertex> verts_;
};
