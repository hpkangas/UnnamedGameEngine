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
    handleDownCollision(vc, pc, cc, entity);
    handleUpCollision(vc, pc, cc, entity);
    checkPushablePushed(vc, pc, cc, entity);
  }
}

void CollisionSystem::handleDownCollision(VelocityComponent &vc, PositionComponent &pc,
                                          CollisionComponent const &cc, entt::entity entity) const {
  for (const Collision &collision : cc.down) {
    if (collision.collisionType == COLLISION::SOLID ||
        collision.collisionType == COLLISION::PUSHABLE) {
      stopY(vc, pc, collision.positionDifference.y);
      if (vc.isMoved) {
        vc.velocity.y += collision.velocity.y;
      } else {
        vc.velocity += collision.velocity;
      }
      
      if (cc.collisionType == COLLISION::PROJECTILE) {
        auto &projectile = currentLevel->registry.get<ProjectileComponent>(entity);
        projectile.collided = true;
      }
      break;
    }

    if (collision.collisionType == COLLISION::LADDERSTART) {
      if (!vc.isMoved) {
        // TODO Teleports out of ladderstart tile to top but requires design decisions about lerping
        // etc
        stopY(vc, pc, collision.positionDifference.y);
      }
    }
  }
}

void CollisionSystem::handleUpCollision(VelocityComponent &vc, PositionComponent &pc,
                                        CollisionComponent const &cc, entt::entity entity) const {
  for (const Collision &collision : cc.up) {
    if (collision.collisionType == COLLISION::SOLID) {
      if (vc.velocity.y < 0) {
        stopY(vc, pc, collision.positionDifference.y);
      }
      if (cc.collisionType == COLLISION::PROJECTILE) {
        auto &projectile = currentLevel->registry.get<ProjectileComponent>(entity);
        projectile.collided = true;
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

      if (cc.collisionType == COLLISION::PUSHABLE) {
        auto &pushable = currentLevel->registry.get<PushableComponent>(entity);
        pushable.canMove = false;
        if (pushable.isPushed) {
          auto &playervc = currentLevel->registry.get<VelocityComponent>(pushable.pushedBy);
          auto &playerpc = currentLevel->registry.get<PositionComponent>(pushable.pushedBy);
          stopX(playervc, playerpc, collision.positionDifference.x);
        }
      }

      if (cc.collisionType == COLLISION::PROJECTILE) {
        auto &projectile = currentLevel->registry.get<ProjectileComponent>(entity);
        projectile.collided = true;
      }
    }

    if (collision.collisionType == COLLISION::PUSHABLE) {
      if (cc.collisionType != COLLISION::PC) {
        stopX(vc, pc, collision.positionDifference.x);
      }
      if (cc.collisionType == COLLISION::PROJECTILE) {
        auto &projectile = currentLevel->registry.get<ProjectileComponent>(entity);
        projectile.collided = true;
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

    hc.damageTaken = pc.damage; // ??

    for (auto collidedEntity : cc.collisionIds) {
      if (collidedEntity == pc.shooterEntity) {
        continue;
      }
      if (reg.any_of<HealthComponent>(collidedEntity) && reg.any_of<AIComponent>(collidedEntity)) {
        auto &health = reg.get<HealthComponent>(collidedEntity);
        if (health.healthState != HEALTH_STATE::DEAD) {
          health.damageTaken = pc.damage;
          hc.damageTaken = pc.damage;
          pc.collided = true;

          // move projectile far away. Or should it be destroyed immediately?
        }
      }
    }
    if (pc.collided) {
      posc.position = {-1000, -1000};
      vc.velocity = {0, 0};
    }
  }
}

void CollisionSystem::checkPushablePushed(VelocityComponent &vc, PositionComponent &pc,
                                          CollisionComponent const &cc, entt::entity entity) const {
  if (cc.collisionType == COLLISION::PUSHABLE && !cc.right.collisionWith(COLLISION::PC) &&
      !cc.left.collisionWith(COLLISION::PC)) {
    auto &pushable = currentLevel->registry.get<PushableComponent>(entity);
    stopX(vc, pc);
    pushable.isPushed = false;
    pushable.pushedBy = entt::null;
  }
}
