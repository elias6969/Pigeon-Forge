#pragma once

// Game shell for {{PROJECT_NAME}}.
// Put per-frame logic in OnUpdate and drawing in OnDraw (src/App.cpp).
class App {
public:
  int Run();

private:
  bool OnStart();
  void OnUpdate(float dt);
  void OnDraw();
  void OnShutdown();

  float time_ = 0.0f;
};
