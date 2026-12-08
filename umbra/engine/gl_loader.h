#pragma once
// Minimal OpenGL function loader (no external dependency).
// GL 1.1 functions come from the system library; everything newer is loaded
// through SDL_GL_GetProcAddress into the gl:: namespace.
#include <SDL.h>
#include <SDL_opengl.h>

#define UMBRA_GL_FUNCS(X)                                              \
    X(CreateShader, PFNGLCREATESHADERPROC)                             \
    X(ShaderSource, PFNGLSHADERSOURCEPROC)                             \
    X(CompileShader, PFNGLCOMPILESHADERPROC)                           \
    X(GetShaderiv, PFNGLGETSHADERIVPROC)                               \
    X(GetShaderInfoLog, PFNGLGETSHADERINFOLOGPROC)                     \
    X(DeleteShader, PFNGLDELETESHADERPROC)                             \
    X(CreateProgram, PFNGLCREATEPROGRAMPROC)                           \
    X(AttachShader, PFNGLATTACHSHADERPROC)                             \
    X(LinkProgram, PFNGLLINKPROGRAMPROC)                               \
    X(GetProgramiv, PFNGLGETPROGRAMIVPROC)                             \
    X(GetProgramInfoLog, PFNGLGETPROGRAMINFOLOGPROC)                   \
    X(DeleteProgram, PFNGLDELETEPROGRAMPROC)                           \
    X(UseProgram, PFNGLUSEPROGRAMPROC)                                 \
    X(GetUniformLocation, PFNGLGETUNIFORMLOCATIONPROC)                 \
    X(UniformMatrix4fv, PFNGLUNIFORMMATRIX4FVPROC)                     \
    X(Uniform2f, PFNGLUNIFORM2FPROC)                                   \
    X(Uniform3f, PFNGLUNIFORM3FPROC)                                   \
    X(GenVertexArrays, PFNGLGENVERTEXARRAYSPROC)                       \
    X(BindVertexArray, PFNGLBINDVERTEXARRAYPROC)                       \
    X(DeleteVertexArrays, PFNGLDELETEVERTEXARRAYSPROC)                 \
    X(GenBuffers, PFNGLGENBUFFERSPROC)                                 \
    X(BindBuffer, PFNGLBINDBUFFERPROC)                                 \
    X(BufferData, PFNGLBUFFERDATAPROC)                                 \
    X(DeleteBuffers, PFNGLDELETEBUFFERSPROC)                           \
    X(EnableVertexAttribArray, PFNGLENABLEVERTEXATTRIBARRAYPROC)       \
    X(VertexAttribPointer, PFNGLVERTEXATTRIBPOINTERPROC)

namespace gl {
#define X(name, type) extern type name;
UMBRA_GL_FUNCS(X)
#undef X

// Call once, after the GL context is current. Returns false if anything is missing.
bool load();
}  // namespace gl
