#include "render/shader.h"

namespace {

GLuint compile(GLenum type, const char* src) {
    GLuint s = gl::CreateShader(type);
    gl::ShaderSource(s, 1, &src, nullptr);
    gl::CompileShader(s);
    GLint ok = 0;
    gl::GetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        gl::GetShaderInfoLog(s, sizeof(log), nullptr, log);
        SDL_Log("Shader compile error (%s):\n%s",
                type == GL_VERTEX_SHADER ? "vertex" : "fragment", log);
        gl::DeleteShader(s);
        return 0;
    }
    return s;
}

}  // namespace

ShaderProgram::~ShaderProgram() {
    if (id_) gl::DeleteProgram(id_);
}

bool ShaderProgram::build(const char* vertexSrc, const char* fragmentSrc) {
    GLuint vs = compile(GL_VERTEX_SHADER, vertexSrc);
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragmentSrc);
    if (!vs || !fs) {
        if (vs) gl::DeleteShader(vs);
        if (fs) gl::DeleteShader(fs);
        return false;
    }

    id_ = gl::CreateProgram();
    gl::AttachShader(id_, vs);
    gl::AttachShader(id_, fs);
    gl::LinkProgram(id_);
    gl::DeleteShader(vs);
    gl::DeleteShader(fs);

    GLint ok = 0;
    gl::GetProgramiv(id_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        gl::GetProgramInfoLog(id_, sizeof(log), nullptr, log);
        SDL_Log("Shader link error:\n%s", log);
        gl::DeleteProgram(id_);
        id_ = 0;
        return false;
    }
    return true;
}
