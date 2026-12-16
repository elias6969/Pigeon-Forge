#pragma once

#include "gfx/Renderer.h"

// Win32 window for {{PROJECT_NAME}}. The message loop is in src/App.cpp.
class App {
public:
  App();
  ~App();

  App(const App&) = delete;
  App& operator=(const App&) = delete;

  int Run();
  void OnResize(int width, int height);
  void NoteClosed();

private:
  void* hwnd_ = nullptr;
  gfx::Renderer renderer_;
  bool ready_ = false;
};
