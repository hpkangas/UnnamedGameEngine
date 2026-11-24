#include "collisionsystem.hpp"
#include "../components/aicomponent.hpp"
#include "../components/healthcomponent.hpp"
#include "../components/projectilecomponent.hpp"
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
    handleLeftCollision(vc, pc, cc);
    handleRightCollision(vc, pc, cc);

    handleDownCollision(vc, pc, cc);
    handleUpCollision(vc, pc, cc);
  }
}

void CollisionSystem::handleDownCollision(VelocityComponent &vc, PositionComponent &pc,
                                          CollisionComponent const &cc) const {
  std::cout << cc.down.size() << std::endl;
  for (const Collision &collision : cc.down) {
    if (collision.collisionType == COLLISION::SOLID ||
        collision.collisionType == COLLISION::LADDERSTART) {
      stopY(vc, pc, collision.positionDifference.y);
      if (vc.isMoving) {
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

void CollisionSystem::handleLeftCollision(VelocityComponent &vc, PositionComponent &pc,
                                          CollisionComponent const &cc) const {
  for (const Collision &collision : cc.left) {

    if (collision.collisionType == COLLISION::SOLID ||
        collision.collisionType == COLLISION::LADDERSTART) {
      stopX(vc, pc, collision.positionDifference.x);
      vc.velocity.x += collision.velocity.x;

      if (cc.collisionType == COLLISION::PUSHABLE) {
        // stopX(vc, pc, cc.left.positionDifference.x);
      }
      break;
    }
  }
}

void CollisionSystem::handleRightCollision(VelocityComponent &vc, PositionComponent &pc,
                                           CollisionComponent const &cc) const {
  for (const Collision &collision : cc.right) {
    if (collision.collisionType == COLLISION::SOLID ||
        collision.collisionType == COLLISION::LADDERSTART) {
      stopX(vc, pc, collision.positionDifference.x);
      vc.velocity.x += collision.velocity.x;

      if (cc.collisionType == COLLISION::PUSHABLE) {
        // stopX(vc, pc, cc.left.positionDifference.x);
      }
      break;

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
