#pragma once
#ifndef SCENE_HPP
#define SCENE_HPP
#include "../camera.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../systems/aisystem.hpp"
#include "../systems/animationsystem.hpp"
#include "../systems/attacksystem.hpp"
#include "../systems/collisiondetectionsystem.hpp"
#include "../systems/collisionsystem.hpp"
#include "../systems/controlsystem.hpp"
#include "../systems/gravitysystem.hpp"
#include "../systems/healthsystem.hpp"
#include "../systems/rendersystem.hpp"
#include "../systems/shootsystem.hpp"
#include "../systems/transformsystem.hpp"

struct Scene {
  inline static bool isRunning = false;

  bool init();
  void handleEvents();
  void update();
  void render() const;

  SceneInfo currentLevel;
  Camera camera;

  entt::entity selectedPlayer = entt::null;

  RenderSystem renderSystem{currentLevel};
  ControlSystem controlSystem{currentLevel};
  CollisionDetectionSystem collisionDetectionSystem{currentLevel};
  CollisionSystem collisionSystem{currentLevel};
  TransformSystem transformSystem{currentLevel};
  AnimationSystem animationSystem{currentLevel};
  GravitySystem gravitySystem{currentLevel};
  AISystem AISystem{currentLevel};
  AttackSystem attackSystem{currentLevel};
  ShootSystem shootSystem{currentLevel};
  HealthSystem healthSystem{currentLevel};

  void updateCamera(const PositionComponent &transformComponent,
                   const VelocityComponent &velocityComponent) const;
  void centerCamera(const PositionComponent &transformComponent) const;

  void destroyEntities();

  // template <typename T> T *GetComponent(int entity) {
  //   for (auto &c : currentLevel.components) {
  //     if (c.first == entity) {
  //       if (T *tc = dynamic_cast<T *>(c.second.get())) {
  //         return tc;
  //       }
  //     }
  //   }
  //   return nullptr;
  // }
};

#endif /* GAME_HPP */
