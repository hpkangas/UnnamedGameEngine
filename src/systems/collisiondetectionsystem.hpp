#ifndef COLLISIONDETECTIONSYSTEM_HPP
#define COLLISIONDETECTIONSYSTEM_HPP
#include "../components/collisioncomponent.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/projectilecomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../scene/sceneinfo.hpp"

using namespace Utils;
class CollisionDetectionSystem {
public:
  SceneInfo *currentLevel = nullptr;
  void update();

  void updateCollisionComponents();

  void checkGenericCollisions();

  void checkCollisions();

  void checkCollisionsOnGrid(CollisionComponent &object, PositionComponent const &position,
                             VelocityComponent const &velocity, entt::entity const entity) const;

  void checkLeftCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                          Velocity bVel) const;
  void checkRightCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                           Velocity bVel) const;
  void checkUpCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                        Velocity bVel) const;
  void checkDownCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                          Velocity bVel) const;

  void checkDownRightCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                               Velocity bVel) const;

  void checkDownLeftCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                              Velocity bVel) const;

  void resetCollisions(CollisionComponent &collisionComponent) const;

  void updateCollisionRect(CollisionComponent &aComponent,
                           PositionComponent const &objectPositionComponent) const;

  void checkProjectileCollision(ProjectileComponent &projectile,
                                CollisionComponent const &projectileCollision) const;
};

#endif
