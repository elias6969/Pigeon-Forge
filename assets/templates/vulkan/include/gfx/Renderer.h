#pragma once

#include <memory>

struct GLFWwindow;

namespace gfx {

namespace detail {
struct Gpu;
}

// Vulkan device, swapchain, and the triangle pipeline.
//
// Init() builds everything the first frame needs. Draw() acquires an image,
// records a command buffer, and presents. NotifyResized() (the window's
// framebuffer callback) asks Draw() to rebuild the swapchain. GPU handles
// stay in the .cpp so this header does not include vulkan.h; add new GPU
// work in src/gfx/Renderer.cpp, in Record().
class Renderer {
public:
  Renderer();
  ~Renderer();

  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  void Init(GLFWwindow* window);
  void NotifyResized();
  void Draw();
  void Shutdown();

private:
  std::unique_ptr<detail::Gpu> gpu_;
};

}  // namespace gfx
