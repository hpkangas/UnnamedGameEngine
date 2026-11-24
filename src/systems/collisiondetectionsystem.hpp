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

  void checkLeftCollision(CollisionComponent &objectCollision,
                                    CollisionComponent const &tileCollision, Velocity objVel,
                                    Velocity const &tileVel) const;
  void checkRightCollision(CollisionComponent &objectCollision,
                                     CollisionComponent const &tileCollision, Velocity objVel,
                                     Velocity const &tileVel) const;
  void checkUpCollision(CollisionComponent &objectCollision,
                                  CollisionComponent const &tileCollision, Velocity objVel,
                                  Velocity const &tileVel) const;
  void checkDownCollision(CollisionComponent &objectCollision,
                                    CollisionComponent const &tileCollision, Velocity objVel,
                                    Velocity const &tileVel) const;

  void checkDownRightCollision(CollisionComponent &objectCollision,
                                         CollisionComponent const &tileCollision, Velocity objVel,
                                         Velocity const &tileVel) const;

  void checkDownLeftCollision(CollisionComponent &objectCollision,
                                        CollisionComponent const &tileCollision, Velocity objVel,
                                        Velocity const &tileVel) const;

  void resetCollisions(CollisionComponent &collisionComponent) const;

  void updateCollisionRect(CollisionComponent &objectCollisionComponent,
                           PositionComponent const &objectPositionComponent) const;

  void checkProjectileCollision(ProjectileComponent &projectile,
                                CollisionComponent const &projectileCollision) const;
};

#endif
