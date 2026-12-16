#pragma once

#include "gfx/Renderer.h"

struct GLFWwindow;

// Window plus the Vulkan renderer. The frame loop is in src/App.cpp.
class App {
public:
  App();
  ~App();

  App(const App&) = delete;
  App& operator=(const App&) = delete;

  int Run();

private:
  GLFWwindow* window_ = nullptr;
  bool glfwReady_ = false;
  gfx::Renderer renderer_;
};
