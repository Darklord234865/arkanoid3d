#include "shader.h"

#include <cstdio>
#include <vector>

static GLuint compile(GLenum type, const char* src)
{
    GLuint sh = glCreateShader(type);
    glShaderSource(sh, 1, &src, nullptr);
    glCompileShader(sh);

    GLint ok = 0;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetShaderiv(sh, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len + 1);
        glGetShaderInfoLog(sh, len, nullptr, log.data());
        fprintf(stderr, "%s shader error:\n%s\n",
                type == GL_VERTEX_SHADER ? "Vertex" : "Fragment", log.data());
        glDeleteShader(sh);
        return 0;
    }
    return sh;
}

void Shader::release()
{
    if (program)
        glDeleteProgram(program);
    program = 0;
}

bool Shader::build(const char* vertexSrc, const char* fragmentSrc)
{
    GLuint vs = compile(GL_VERTEX_SHADER, vertexSrc);
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragmentSrc);
    if (!vs || !fs)
        return false;

    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        fprintf(stderr, "Link error:\n%s\n", log);
        return false;
    }
    return true;
}

void Shader::use() const
{
    glUseProgram(program);
}

// location ищем каждый раз - юниформов мало, на скорость не влияет
void Shader::set(const char* name, const mat4& m) const
{
    glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, m.m);
}

void Shader::set(const char* name, const vec3& v) const
{
    glUniform3f(glGetUniformLocation(program, name), v.x, v.y, v.z);
}

void Shader::set(const char* name, float f) const
{
    glUniform1f(glGetUniformLocation(program, name), f);
}
