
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
  void handleHorizontalCollisions(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc, Collisions const &collisions, entt::entity entity) const;
  void handlePushableCollisions();

  void checkPushableCollisions(VelocityComponent &vc, PositionComponent &pc, Collision const &collision, entt::entity entity) const;
  void checkPushablePushed(VelocityComponent &vc, PositionComponent &pc,
                              CollisionComponent const &cc, entt::entity entity) const;
  void handleProjectileCollisions();

};

#endif
