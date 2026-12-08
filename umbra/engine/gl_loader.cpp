#include "engine/gl_loader.h"

namespace gl {

#define X(name, type) type name = nullptr;
UMBRA_GL_FUNCS(X)
#undef X

bool load() {
    bool ok = true;
#define X(name, type)                                                           \
    name = reinterpret_cast<type>(SDL_GL_GetProcAddress("gl" #name));           \
    if (!name) {                                                                \
        SDL_Log("Missing OpenGL function: gl%s", #name);                        \
        ok = false;                                                             \
    }
    UMBRA_GL_FUNCS(X)
#undef X
    return ok;
}

}  // namespace gl
