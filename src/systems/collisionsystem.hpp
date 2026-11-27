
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
  void handleHorizontalCollisions(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc, Collisions const &collisions) const;

  void handleProjectileCollisions();

};

#endif
