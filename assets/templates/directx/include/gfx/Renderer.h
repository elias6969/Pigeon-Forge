#pragma once

#include <memory>

namespace gfx {

namespace detail {
struct Gpu;
}

// DirectX 12 device, swapchain, and the triangle pipeline.
//
// Init() takes the HWND as void* so this header does not include windows.h.
// Draw() records one frame and presents. Resize() rebuilds the back buffers
// when the window size changes. Add geometry and passes in src/gfx/Renderer.cpp.
class Renderer {
public:
  Renderer();
  ~Renderer();

  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  void Init(void* hwnd, int width, int height);
  void Resize(int width, int height);
  void Draw();
  void Shutdown();

private:
  std::unique_ptr<detail::Gpu> gpu_;
};

}  // namespace gfx
