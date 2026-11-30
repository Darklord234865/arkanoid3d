#pragma once
// Свой маленький загрузчик функций OpenGL 3.3 вместо glad/glew.
// Указатели получаем через glfwGetProcAddress после создания контекста,
// поэтому системные заголовки GL не нужны вообще.

#include <cstddef>

#ifdef _WIN32
#define GLAPIENTRY __stdcall
#else
#define GLAPIENTRY
#endif

typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef unsigned int GLbitfield;
typedef int GLint;
typedef int GLsizei;
typedef float GLfloat;
typedef char GLchar;
typedef unsigned char GLubyte;
typedef unsigned char GLboolean;
typedef std::ptrdiff_t GLsizeiptr;

#define GL_FALSE 0
#define GL_TRUE 1
#define GL_DEPTH_BUFFER_BIT 0x0100
#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_TRIANGLES 0x0004
#define GL_CULL_FACE 0x0B44
#define GL_DEPTH_TEST 0x0B71
#define GL_UNSIGNED_INT 0x1405
#define GL_FLOAT 0x1406
#define GL_RENDERER 0x1F01
#define GL_VERSION 0x1F02
#define GL_MULTISAMPLE 0x809D
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STATIC_DRAW 0x88E4
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER 0x8B31
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84

// список нужных функций: тип результата, имя, аргументы
#define GL_FUNCS(F) \
    F(void, glClear, (GLbitfield)) \
    F(void, glClearColor, (GLfloat, GLfloat, GLfloat, GLfloat)) \
    F(void, glEnable, (GLenum)) \
    F(void, glViewport, (GLint, GLint, GLsizei, GLsizei)) \
    F(const GLubyte*, glGetString, (GLenum)) \
    F(GLuint, glCreateShader, (GLenum)) \
    F(void, glShaderSource, (GLuint, GLsizei, const GLchar* const*, const GLint*)) \
    F(void, glCompileShader, (GLuint)) \
    F(void, glGetShaderiv, (GLuint, GLenum, GLint*)) \
    F(void, glGetShaderInfoLog, (GLuint, GLsizei, GLsizei*, GLchar*)) \
    F(void, glDeleteShader, (GLuint)) \
    F(GLuint, glCreateProgram, (void)) \
    F(void, glAttachShader, (GLuint, GLuint)) \
    F(void, glLinkProgram, (GLuint)) \
    F(void, glGetProgramiv, (GLuint, GLenum, GLint*)) \
    F(void, glGetProgramInfoLog, (GLuint, GLsizei, GLsizei*, GLchar*)) \
    F(void, glDeleteProgram, (GLuint)) \
    F(void, glUseProgram, (GLuint)) \
    F(GLint, glGetUniformLocation, (GLuint, const GLchar*)) \
    F(void, glUniformMatrix4fv, (GLint, GLsizei, GLboolean, const GLfloat*)) \
    F(void, glUniform3f, (GLint, GLfloat, GLfloat, GLfloat)) \
    F(void, glUniform1f, (GLint, GLfloat)) \
    F(void, glGenVertexArrays, (GLsizei, GLuint*)) \
    F(void, glBindVertexArray, (GLuint)) \
    F(void, glDeleteVertexArrays, (GLsizei, const GLuint*)) \
    F(void, glGenBuffers, (GLsizei, GLuint*)) \
    F(void, glBindBuffer, (GLenum, GLuint)) \
    F(void, glBufferData, (GLenum, GLsizeiptr, const void*, GLenum)) \
    F(void, glDeleteBuffers, (GLsizei, const GLuint*)) \
    F(void, glVertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void*)) \
    F(void, glEnableVertexAttribArray, (GLuint)) \
    F(void, glDrawElements, (GLenum, GLsizei, GLenum, const void*))

// функции лежат в namespace, чтобы имена не конфликтовали с libGL при линковке
namespace gl {
#define GL_DECLARE(ret, name, args) typedef ret (GLAPIENTRY *name##_t) args; extern name##_t name;
GL_FUNCS(GL_DECLARE)
#undef GL_DECLARE
}
using namespace gl;

// вызывать после glfwMakeContextCurrent
bool loadGL();
