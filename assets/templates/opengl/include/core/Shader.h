#pragma once

#include "core/Gl.h"

#include <string>

namespace core {

// A linked vertex + fragment program.
//
// Constructing it reads the two files, compiles them, and links. Failure
// throws std::runtime_error and includes the driver's compile or link log.
// The program is deleted in the destructor, which must run while the GL
// context is still current.
class Shader {
public:
  Shader(const std::string& vertexPath, const std::string& fragmentPath);
  ~Shader();

  Shader(const Shader&) = delete;
  Shader& operator=(const Shader&) = delete;

  void Bind() const;
  void SetVec4(const char* name, float x, float y, float z, float w) const;

private:
  GLuint program_ = 0;
};

}  // namespace core
