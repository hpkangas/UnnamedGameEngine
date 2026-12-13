#ifndef AISYSTEM_HPP
#define AISYSTEM_HPP
#include "../components/aicomponent.hpp"
#include "../components/attackcomponent.hpp"
#include "../components/healthcomponent.hpp"
#include "../components/gravitycomponent.hpp"

#include "../scene/sceneinfo.hpp"

class AISystem {
public:
  explicit AISystem(SceneInfo &level) : currentLevel(level) {}
  void update() const;
  void determineAIState(AIComponent &aiComponent, AttackComponent const &attackComponent,
                        HealthComponent const &healthComponent, GravityComponent const &gravityComponent) const;

private:
  SceneInfo &currentLevel;
};

#endif
