
#ifndef COLLISIONSYSTEM_HPP
#define COLLISIONSYSTEM_HPP
#include "../components/collisioncomponent.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../scene/sceneinfo.hpp"

class CollisionSystem {
public:
  explicit CollisionSystem(SceneInfo &level) : currentLevel(level) {}

  void update();

  void handleTileCollisions();

  void handleDownCollision(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc, entt::entity entity) const;
  void handleUpCollision(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc, entt::entity entity) const;
  void handleHorizontalCollisions(VelocityComponent &vc, PositionComponent &pc, CollisionComponent const &cc, Collisions const &collisions, entt::entity entity) const;
  void checkPushablePushed(VelocityComponent &vc, PositionComponent &pc,
                              CollisionComponent const &cc, entt::entity entity) const;
  void handleProjectileCollisions();

private:
  SceneInfo &currentLevel;

};

#endif
