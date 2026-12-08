#pragma once
#include "engine/gl_loader.h"

// Thin RAII wrapper around a linked GLSL program.
class ShaderProgram {
public:
    ShaderProgram() = default;
    ~ShaderProgram();
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;

    bool build(const char* vertexSrc, const char* fragmentSrc);
    void use() const { gl::UseProgram(id_); }
    GLint uniform(const char* name) const { return gl::GetUniformLocation(id_, name); }

private:
    GLuint id_ = 0;
};
