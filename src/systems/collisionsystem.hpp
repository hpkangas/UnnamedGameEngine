
#ifndef COLLISIONSYSTEM_HPP
#define COLLISIONSYSTEM_HPP
#include "../components/collisioncomponent.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../scene/sceneinfo.hpp"

class CollisionSystem {
public:
  SceneInfo *currentLevel = nullptr;

  void update();

  void handleTileCollisions();

  void handleDownCollision(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc) const;
  void handleUpCollision(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc) const;
  void handleLeftCollision(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc) const;
  void handleRightCollision(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc) const;

  void handleProjectileCollisions();

};

#endif
