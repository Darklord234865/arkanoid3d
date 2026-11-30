#pragma once
#include "glfuncs.h"
#include "mathlib.h"

class Shader {
public:
    bool build(const char* vertexSrc, const char* fragmentSrc);
    void use() const;
    void release();

    void set(const char* name, const mat4& m) const;
    void set(const char* name, const vec3& v) const;
    void set(const char* name, float f) const;

private:
    GLuint program = 0;
};
