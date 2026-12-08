#include "render/terrain_renderer.h"

#include <glm/gtc/type_ptr.hpp>

#include "render/palette.h"

namespace {

const char* kVertexSrc = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in float aTemp;   // -1 frozen .. 0 twilight .. +1 scorched
uniform mat4 uViewProj;
uniform vec3 uOffset;
out vec3 vWorld;
out float vTemp;
void main() {
    vWorld = aPos + uOffset;
    vTemp = aTemp;
    gl_Position = uViewProj * vec4(vWorld, 1.0);
}
)";

// Flat-shaded from screen-space derivatives, so no normal buffer is needed.
// Ground colour comes from the per-vertex temperature, so zones blend smoothly.
const char* kFragmentSrc = R"(#version 330 core
in vec3 vWorld;
in float vTemp;
out vec4 FragColor;
uniform vec3 uCamPos;
uniform vec3 uSky;
uniform vec3 uAmbient;
uniform vec3 uSun;
uniform vec3 uHot;
uniform vec3 uMild;
uniform vec3 uCold;
uniform vec3 uSnow;
void main() {
    vec3 n = normalize(cross(dFdx(vWorld), dFdy(vWorld)));
    if (n.y < 0.0) n = -n;
    vec3 sunDir = normalize(vec3(0.4, 0.8, 0.3));
    vec3 light = uAmbient + uSun * max(dot(n, sunDir), 0.0);

    vec3 base = vTemp > 0.0 ? mix(uMild, uHot, smoothstep(0.1, 0.7, vTemp))
                            : mix(uMild, uCold, smoothstep(0.1, 0.7, -vTemp));
    // Snow on the high ground of the cold side.
    float snow = smoothstep(5.0, 12.0, vWorld.y) * smoothstep(0.2, 0.6, -vTemp);
    base = mix(base, uSnow, snow);

    float dist = length(vWorld - uCamPos);
    float fog = 1.0 - exp(-dist * 0.006);
    FragColor = vec4(mix(base * light, uSky, fog), 1.0);
}
)";

float mixf(float a, float b, float t) { return a + (b - a) * t; }

void setColor(GLint loc, uint32_t rgb, float scale = 1.0f) {
    gl::Uniform3f(loc, palette::red(rgb) * scale, palette::green(rgb) * scale, palette::blue(rgb) * scale);
}

void setMix(GLint loc, uint32_t a, uint32_t b, float t) {
    using namespace palette;
    gl::Uniform3f(loc, mixf(red(a), red(b), t), mixf(green(a), green(b), t), mixf(blue(a), blue(b), t));
}

}  // namespace

bool TerrainRenderer::init() {
    if (!program_.build(kVertexSrc, kFragmentSrc)) return false;
    uViewProj_ = program_.uniform("uViewProj");
    uCamPos_ = program_.uniform("uCamPos");
    uOffset_ = program_.uniform("uOffset");

    // Constants: set once, they stay with the program.
    program_.use();
    using namespace palette;
    setColor(program_.uniform("uSky"), kNight);
    setColor(program_.uniform("uAmbient"), kMist, 0.35f);          // cool twilight fill
    setColor(program_.uniform("uSun"), kAmber, 0.65f);             // warm key light
    setMix(program_.uniform("uHot"), kSand, kAmber, 0.25f);        // scorched sun side
    setMix(program_.uniform("uMild"), kPine, kLime, 0.25f);        // living twilight band
    setMix(program_.uniform("uCold"), kAzure, kViolet, 0.3f);      // frozen dark side
    setColor(program_.uniform("uSnow"), kMist);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    return true;
}

void TerrainRenderer::begin(const glm::mat4& viewProj, const glm::vec3& camPos) const {
    program_.use();
    gl::UniformMatrix4fv(uViewProj_, 1, GL_FALSE, glm::value_ptr(viewProj));
    gl::Uniform3f(uCamPos_, camPos.x, camPos.y, camPos.z);
}

void TerrainRenderer::draw(const TerrainChunk& chunk) const {
    gl::Uniform3f(uOffset_, chunk.originX(), 0.0f, chunk.originZ());
    chunk.draw();
}
