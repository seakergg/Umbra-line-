#include "render/hud_renderer.h"

#include <cstddef>

namespace {

const char* kVertexSrc = R"(#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec4 aColor;
uniform vec2 uScreen;
out vec4 vColor;
void main() {
    vec2 ndc = vec2(aPos.x / uScreen.x * 2.0 - 1.0, 1.0 - aPos.y / uScreen.y * 2.0);
    gl_Position = vec4(ndc, 0.0, 1.0);
    vColor = aColor;
}
)";

const char* kFragmentSrc = R"(#version 330 core
in vec4 vColor;
out vec4 FragColor;
void main() { FragColor = vColor; }
)";

}  // namespace

HudRenderer::~HudRenderer() {
    if (vbo_) gl::DeleteBuffers(1, &vbo_);
    if (vao_) gl::DeleteVertexArrays(1, &vao_);
}

bool HudRenderer::init() {
    if (!program_.build(kVertexSrc, kFragmentSrc)) return false;
    uScreen_ = program_.uniform("uScreen");

    gl::GenVertexArrays(1, &vao_);
    gl::BindVertexArray(vao_);
    gl::GenBuffers(1, &vbo_);
    gl::BindBuffer(GL_ARRAY_BUFFER, vbo_);
    gl::EnableVertexAttribArray(0);
    gl::VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                            reinterpret_cast<const void*>(offsetof(Vertex, x)));
    gl::EnableVertexAttribArray(1);
    gl::VertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex),
                            reinterpret_cast<const void*>(offsetof(Vertex, r)));
    gl::BindVertexArray(0);

    verts_.reserve(2048);
    return true;
}

void HudRenderer::begin(int screenW, int screenH) {
    screenW_ = static_cast<float>(screenW > 0 ? screenW : 1);
    screenH_ = static_cast<float>(screenH > 0 ? screenH : 1);
    verts_.clear();
}

void HudRenderer::rect(float x, float y, float w, float h, uint32_t rgba) {
    const uint8_t r = static_cast<uint8_t>(rgba >> 24);
    const uint8_t g = static_cast<uint8_t>(rgba >> 16);
    const uint8_t b = static_cast<uint8_t>(rgba >> 8);
    const uint8_t a = static_cast<uint8_t>(rgba);
    const Vertex v00{x, y, r, g, b, a};
    const Vertex v10{x + w, y, r, g, b, a};
    const Vertex v01{x, y + h, r, g, b, a};
    const Vertex v11{x + w, y + h, r, g, b, a};
    verts_.insert(verts_.end(), {v00, v01, v10, v10, v01, v11});
}

void HudRenderer::flush() {
    if (verts_.empty()) return;

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    program_.use();
    gl::Uniform2f(uScreen_, screenW_, screenH_);
    gl::BindVertexArray(vao_);
    gl::BindBuffer(GL_ARRAY_BUFFER, vbo_);
    gl::BufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(verts_.size() * sizeof(Vertex)),
                   verts_.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(verts_.size()));

    glDisable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    verts_.clear();
}
