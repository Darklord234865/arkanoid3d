#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>

#include "glfuncs.h"

namespace gl {
#define GL_DEFINE(ret, name, args) name##_t name = nullptr;
GL_FUNCS(GL_DEFINE)
#undef GL_DEFINE
}

bool loadGL()
{
    bool ok = true;
#define GL_LOAD(ret, name, args) \
    gl::name = (gl::name##_t)glfwGetProcAddress(#name); \
    if (!gl::name) { fprintf(stderr, "OpenGL function not found: %s\n", #name); ok = false; }
    GL_FUNCS(GL_LOAD)
#undef GL_LOAD
    return ok;
}
