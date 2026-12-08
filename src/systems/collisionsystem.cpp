#include "collisionsystem.hpp"
#include "../components/aicomponent.hpp"
#include "../components/healthcomponent.hpp"
#include "../components/projectilecomponent.hpp"
#include "../components/pushablecomponent.hpp"
#include "transformsystem.hpp"
#include <cstdio>
#include <iostream>

using namespace Utils;

void CollisionSystem::update() {
  // handlePushableCollisions();
  handleTileCollisions();
  handleProjectileCollisions();
}

void CollisionSystem::handleTileCollisions() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<CollisionComponent, PositionComponent, VelocityComponent>();
  for (auto entity : view) {
    CollisionComponent const &cc = view.get<CollisionComponent>(entity);
    VelocityComponent &vc = view.get<VelocityComponent>(entity);
    PositionComponent &pc = view.get<PositionComponent>(entity);

    handleHorizontalCollisions(vc, pc, cc, cc.right, entity);
    handleHorizontalCollisions(vc, pc, cc, cc.left, entity);
    handleDownCollision(vc, pc, cc);
    handleUpCollision(vc, pc, cc);
    checkPushablePushed(vc, pc, cc, entity);
  }
}

void CollisionSystem::handleDownCollision(VelocityComponent &vc, PositionComponent &pc,
                                          CollisionComponent const &cc) const {
  for (const Collision &collision : cc.down) {
    if (collision.collisionType == COLLISION::SOLID ||
        collision.collisionType == COLLISION::LADDERSTART ||
        collision.collisionType == COLLISION::PUSHABLE) {
      stopY(vc, pc, collision.positionDifference.y);
      if (vc.isMoved) {
        vc.velocity.y += collision.velocity.y;
      } else {
        vc.velocity += collision.velocity;
      }
      break;
    }
  }
}

void CollisionSystem::handleUpCollision(VelocityComponent &vc, PositionComponent &pc,
                                        CollisionComponent const &cc) const {
  for (const Collision &collision : cc.up) {
    if (collision.collisionType == COLLISION::SOLID) {
      if (vc.velocity.y < 0) {
        stopY(vc, pc, collision.positionDifference.y);
      }
    }
  }
}

void CollisionSystem::handleHorizontalCollisions(VelocityComponent &vc, PositionComponent &pc,
                                                 CollisionComponent const &cc,
                                                 Collisions const &collisions,
                                                 entt::entity entity) const {

  for (Collision const &collision : collisions) {
    if (collision.collisionType == COLLISION::SOLID ||
        collision.collisionType == COLLISION::LADDERSTART) {
      stopX(vc, pc, collision.positionDifference.x);
      vc.velocity.x += collision.velocity.x;
      if(cc.collisionType == COLLISION::PUSHABLE){
        auto &pushable = currentLevel->registry.get<PushableComponent>(entity);
        pushable.canMove = false;
        auto &playervc = currentLevel->registry.get<VelocityComponent>(pushable.pushedBy);
        auto &playerpc = currentLevel->registry.get<PositionComponent>(pushable.pushedBy);
        //not enough
          stopX(playervc, playerpc);
        
      }
    }
  }
}

void CollisionSystem::handleProjectileCollisions() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<ProjectileComponent, CollisionComponent, HealthComponent, PositionComponent,
                       VelocityComponent>();
  for (auto projectile : reg.view<ProjectileComponent>()) {
    ProjectileComponent &pc = reg.get<ProjectileComponent>(projectile);
    CollisionComponent const &cc = reg.get<CollisionComponent>(projectile);
    HealthComponent &hc = reg.get<HealthComponent>(projectile);
    PositionComponent &posc = reg.get<PositionComponent>(projectile);
    VelocityComponent &vc = reg.get<VelocityComponent>(projectile);

    bool collided = !cc.down.empty() || !cc.up.empty() || !cc.left.empty() || !cc.right.empty();

    if (collided) {
      hc.damageTaken = pc.damage;
    }

    for (auto collidedEntity : cc.collisionIds) {
      if (collidedEntity == pc.shooterEntity) {
        continue;
      }
      if (reg.any_of<HealthComponent>(collidedEntity) && reg.any_of<AIComponent>(collidedEntity)) {
        auto &health = reg.get<HealthComponent>(collidedEntity);
        if (health.healthState != HEALTH_STATE::DEAD) {
          health.damageTaken = pc.damage;
          hc.damageTaken = pc.damage;

          // move projectile far away. Or should it be destroyed immediately?
          posc.position = {-1000, -1000};
          vc.velocity = {0, 0};
        }
      }
    }
  }
}

void CollisionSystem::handlePushableCollisions() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<CollisionComponent, PositionComponent, VelocityComponent>();
  for (auto entity : view) {
    CollisionComponent const &cc = view.get<CollisionComponent>(entity);
    VelocityComponent &vc = view.get<VelocityComponent>(entity);
    PositionComponent &pc = view.get<PositionComponent>(entity);

    for (Collision const &collision : cc.right) {
      if (collision.collisionType == COLLISION::PUSHABLE && cc.collisionType == COLLISION::PC) {
        checkPushableCollisions(vc, pc, collision, collision.entity);
      }
    }

    for (Collision const &collision : cc.left) {
      if (collision.collisionType == COLLISION::PUSHABLE && cc.collisionType == COLLISION::PC) {
        checkPushableCollisions(vc, pc, collision, collision.entity);
      }
    }
  }
}

void CollisionSystem::checkPushableCollisions(VelocityComponent &vc, PositionComponent &pc,
                                              Collision const &collision,
                                              entt::entity entity) const {
  auto &pushableVel = currentLevel->registry.get<VelocityComponent>(entity);
  auto &pushable = currentLevel->registry.get<PushableComponent>(entity);

  if (vc.velocity.x > 0) {
    pushableVel.velocity.x += pushableVel.velocityIncrement.x;
  } else if (vc.velocity.x < 0) {
    pushableVel.velocity.x -= pushableVel.velocityIncrement.x;
  }

  stopX(vc, pc, collision.positionDifference.x);
  pushable.isPushed = true;
  vc.currentTopVelocity.x = pushableVel.topVelocity.x;
  vc.velocity.x = pushableVel.velocity.x;
}

void CollisionSystem::checkPushablePushed(VelocityComponent &vc, PositionComponent &pc,
                                          CollisionComponent const &cc, entt::entity entity) const {
  if (cc.collisionType == COLLISION::PUSHABLE && cc.right.empty() && cc.left.empty()) {
    auto &pushable = currentLevel->registry.get<PushableComponent>(entity);
    stopX(vc, pc);
    pushable.isPushed = false;
    pushable.pushedBy = entt::null;

  }
}
