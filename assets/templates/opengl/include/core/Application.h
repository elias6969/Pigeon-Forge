#pragma once

#include <string>

struct GLFWwindow;

namespace core {

// Owns the GLFW window and runs the frame loop.
//
// Subclass this and override the hooks. OnInit runs once the OpenGL 3.3
// context is current. OnUpdate then OnRender run until the window closes
// (Escape, or the close button). OnShutdown runs before the context is
// destroyed, which is when GPU resources have to be released.
class Application {
public:
  Application(std::string title, int width, int height);
  virtual ~Application();

  Application(const Application&) = delete;
  Application& operator=(const Application&) = delete;

  int Run();

protected:
  virtual bool OnInit() { return true; }
  virtual void OnUpdate(float dt) { (void)dt; }
  virtual void OnRender() {}
  virtual void OnShutdown() {}

  GLFWwindow* Window() const { return window_; }

private:
  GLFWwindow* window_ = nullptr;
  bool glfwReady_ = false;
};

}  // namespace core
