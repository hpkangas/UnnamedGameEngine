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
  explicit CollisionDetectionSystem(SceneInfo &level) : currentLevel(level) {}
  void update();

  void updateCollisionComponents();

  void checkGenericCollisions();

  void checkCollisions();

  void checkCollisionsOnGrid(CollisionComponent &object, PositionComponent const &position,
                             VelocityComponent const &velocity, entt::entity const entity) const;

  void checkLeftCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                          Velocity bVel, entt::entity entity) const;
  void checkRightCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                           Velocity bVel, entt::entity entity) const;
  void checkUpCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                        Velocity bVel, entt::entity entity) const;
  void checkDownCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                          Velocity bVel, entt::entity entity) const;

  void checkDownRightCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                               Velocity bVel, entt::entity entity) const;

  void checkDownLeftCollision(CollisionComponent &a, CollisionComponent const &b, Velocity aVel,
                              Velocity bVel, entt::entity entity) const;

  void addCollision(Collisions &collisions, CollisionComponent const &other,
                    entt::entity otherEntity, Velocity otherVelocity, Position correction) const;

  void resetCollisions() const;
  void resetCollision(CollisionComponent &collisionComponent) const;

  void updateTileGridPosition(CollisionComponent &collisionComponent, entt::entity entity) const;

  void updateCollisionRect(CollisionComponent &aComponent,
                           PositionComponent const &objectPositionComponent) const;

  void checkProjectileCollision(ProjectileComponent &projectile,
                                CollisionComponent const &projectileCollision) const;

  void handlePushableCollisions();

  void checkPushableCollisions(VelocityComponent &vc, PositionComponent &pc,
                               Collision const &collision, entt::entity playerEntity,
                               entt::entity entity) const;
  void checkPushablePushed(VelocityComponent &vc, PositionComponent &pc,
                           CollisionComponent const &cc, entt::entity entity) const;

private:
  SceneInfo &currentLevel;
};

#endif
