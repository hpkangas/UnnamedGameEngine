#ifndef HEALTHSYSTEM_HPP
#define HEALTHSYSTEM_HPP
#include "../scene/sceneinfo.hpp"
struct HealthSystem {
  explicit HealthSystem(SceneInfo &level) : currentLevel(level) {}
  void update();

private:
  SceneInfo &currentLevel;
};
#endif
