#pragma once

#include "core/Application.h"
#include "core/Shader.h"

#include <memory>

// The scene. Edit src/App.cpp; the window loop lives in core/Application.
class App : public core::Application {
public:
  App();

protected:
  bool OnInit() override;
  void OnUpdate(float dt) override;
  void OnRender() override;
  void OnShutdown() override;

private:
  std::unique_ptr<core::Shader> shader_;
  GLuint vao_ = 0;
  GLuint vbo_ = 0;
  float time_ = 0.0f;
};
