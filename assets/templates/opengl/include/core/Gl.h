#pragma once

// The OpenGL 3.3 entry points used by {{PROJECT_NAME}}.
//
// The system GL header only promises OpenGL 1.1, so anything newer is a
// function pointer we fill in after a context exists (see LoadGl). The names
// match the OpenGL C API on purpose. When you call a function that is not
// listed here, add the typedef, the pointer, and one line in src/core/Gl.cpp.
//
// On Windows these pointers are stdcall. The macro below keeps the calling
// convention right so the same source builds on Linux, macOS, and Windows.

#include <cstddef>
#include <cstdint>

#if defined(_WIN32)
#define PIGEON_GL_CALL __stdcall
#else
#define PIGEON_GL_CALL
#endif

using GLenum = unsigned int;
using GLuint = unsigned int;
using GLint = int;
using GLsizei = int;
using GLsizeiptr = std::ptrdiff_t;
using GLboolean = unsigned char;
using GLchar = char;
using GLfloat = float;
using GLbitfield = unsigned int;

constexpr GLenum GL_COLOR_BUFFER_BIT = 0x00004000;
constexpr GLenum GL_FALSE = 0;
constexpr GLenum GL_TRUE = 1;
constexpr GLenum GL_TRIANGLES = 0x0004;
constexpr GLenum GL_FLOAT = 0x1406;
constexpr GLenum GL_ARRAY_BUFFER = 0x8892;
constexpr GLenum GL_STATIC_DRAW = 0x88E4;
constexpr GLenum GL_VERTEX_SHADER = 0x8B31;
constexpr GLenum GL_FRAGMENT_SHADER = 0x8B30;
constexpr GLenum GL_COMPILE_STATUS = 0x8B81;
constexpr GLenum GL_LINK_STATUS = 0x8B82;

#define PIGEON_GL_FUNCTION(ret, name, ...)             \
  using PFN_##name = ret(PIGEON_GL_CALL*)(__VA_ARGS__); \
  inline PFN_##name name = nullptr;

PIGEON_GL_FUNCTION(void, glViewport, GLint, GLint, GLsizei, GLsizei)
PIGEON_GL_FUNCTION(void, glClear, GLbitfield)
PIGEON_GL_FUNCTION(void, glClearColor, GLfloat, GLfloat, GLfloat, GLfloat)
PIGEON_GL_FUNCTION(void, glGenVertexArrays, GLsizei, GLuint*)
PIGEON_GL_FUNCTION(void, glBindVertexArray, GLuint)
PIGEON_GL_FUNCTION(void, glDeleteVertexArrays, GLsizei, const GLuint*)
PIGEON_GL_FUNCTION(void, glGenBuffers, GLsizei, GLuint*)
PIGEON_GL_FUNCTION(void, glBindBuffer, GLenum, GLuint)
PIGEON_GL_FUNCTION(void, glDeleteBuffers, GLsizei, const GLuint*)
PIGEON_GL_FUNCTION(void, glBufferData, GLenum, GLsizeiptr, const void*, GLenum)
PIGEON_GL_FUNCTION(void, glVertexAttribPointer, GLuint, GLint, GLenum, GLboolean, GLsizei, const void*)
PIGEON_GL_FUNCTION(void, glEnableVertexAttribArray, GLuint)
PIGEON_GL_FUNCTION(void, glDrawArrays, GLenum, GLint, GLsizei)
PIGEON_GL_FUNCTION(GLuint, glCreateShader, GLenum)
PIGEON_GL_FUNCTION(void, glShaderSource, GLuint, GLsizei, const GLchar* const*, const GLint*)
PIGEON_GL_FUNCTION(void, glCompileShader, GLuint)
PIGEON_GL_FUNCTION(void, glGetShaderiv, GLuint, GLenum, GLint*)
PIGEON_GL_FUNCTION(void, glGetShaderInfoLog, GLuint, GLsizei, GLsizei*, GLchar*)
PIGEON_GL_FUNCTION(void, glDeleteShader, GLuint)
PIGEON_GL_FUNCTION(GLuint, glCreateProgram, void)
PIGEON_GL_FUNCTION(void, glAttachShader, GLuint, GLuint)
PIGEON_GL_FUNCTION(void, glLinkProgram, GLuint)
PIGEON_GL_FUNCTION(void, glGetProgramiv, GLuint, GLenum, GLint*)
PIGEON_GL_FUNCTION(void, glGetProgramInfoLog, GLuint, GLsizei, GLsizei*, GLchar*)
PIGEON_GL_FUNCTION(void, glUseProgram, GLuint)
PIGEON_GL_FUNCTION(void, glDeleteProgram, GLuint)
PIGEON_GL_FUNCTION(GLint, glGetUniformLocation, GLuint, const GLchar*)
PIGEON_GL_FUNCTION(void, glUniform4f, GLint, GLfloat, GLfloat, GLfloat, GLfloat)

#undef PIGEON_GL_FUNCTION

namespace core {

// `loader` is glfwGetProcAddress, passed in so this file does not include GLFW.
using GlLoader = void* (*)(const char*);
void LoadGl(GlLoader loader);

}  // namespace core
