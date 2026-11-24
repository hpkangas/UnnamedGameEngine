#include "collisiondetectionsystem.hpp"
#include "../components/collisioncomponent.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/projectilecomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../utilities/constants.hpp"
#include "../utilities/physics.hpp"
#include <cstdio>

void CollisionDetectionSystem::update() {

  CollisionDetectionSystem::updateCollisionComponents();
  CollisionDetectionSystem::checkCollisions();
  CollisionDetectionSystem::checkGenericCollisions();
}

void CollisionDetectionSystem::checkCollisions() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<CollisionComponent, PositionComponent, VelocityComponent>();
  for (auto entity : view) {
    CollisionComponent &cc = view.get<CollisionComponent>(entity);
    PositionComponent const &pc = view.get<PositionComponent>(entity);
    VelocityComponent const &vc = view.get<VelocityComponent>(entity);
    checkCollisionsOnGrid(cc, pc, vc, entity);
  }
}

void CollisionDetectionSystem::checkCollisionsOnGrid(CollisionComponent &a,
                                                     PositionComponent const &position,
                                                     VelocityComponent const &velocity,
                                                     entt::entity const entity) const {
  auto &reg = currentLevel->registry;
  const Velocity &aVel = velocity.velocity;

  TileGrid const &grid = currentLevel->staticTileGrid;
  constexpr int pad = 32;
  const int minTx = (a.collisionRect.x - pad) / Constants::TILE_SIZE;
  const int maxTx = (a.collisionRect.x + a.collisionRect.w + pad) / Constants::TILE_SIZE;
  const int minTy = (a.collisionRect.y - pad) / Constants::TILE_SIZE;
  const int maxTy = (a.collisionRect.y + a.collisionRect.h + pad) / Constants::TILE_SIZE;

  for (int ty = minTy; ty <= maxTy; ++ty) {
    for (int tx = minTx; tx <= maxTx; ++tx) {
      std::vector<entt::entity> entities = grid.at(tx, ty);
      if (entities.empty() || entities.at(0) == entt::null) {
        continue;
      }

      for (entt::entity entityAtCoordinate : entities) {
        if (entityAtCoordinate == entt::null || entityAtCoordinate == entity) {
          continue;
        }

        CollisionComponent const *b = reg.try_get<CollisionComponent>(entityAtCoordinate);
        if (!b) {
          continue;
        }

        Velocity bVel = {0, 0};
        if (reg.try_get<VelocityComponent>(entityAtCoordinate)) {
          bVel = reg.try_get<VelocityComponent>(entityAtCoordinate)->velocity;
        }

        checkLeftCollision(a, *b, aVel, bVel);
        checkDownLeftCollision(a, *b, aVel, bVel);
        checkRightCollision(a, *b, aVel, bVel);
        checkDownRightCollision(a, *b, aVel, bVel);
        checkDownCollision(a, *b, aVel, bVel);
        checkUpCollision(a, *b, aVel, bVel);
      }
    }
  }
}

void CollisionDetectionSystem::checkLeftCollision(CollisionComponent &a,
                                                  CollisionComponent const &b, Velocity aVel,
                                                  Velocity bVel) const {

  if (Physics::collisionLeft(a.collisionRect, aVel, b.collisionRect, bVel)) {
    Collision collision;
    if (b.collisionType == COLLISION::SOLID) {
      collision.positionDifference = {a.collisionRect.x - (b.collisionRect.x + b.collisionRect.w), 0};
    }

    collision.velocity = bVel;
    collision.collision = true;
    collision.collisionType = b.collisionType;

    a.left.emplace_back(collision);
  }
}

void CollisionDetectionSystem::checkRightCollision(CollisionComponent &a,
                                                   CollisionComponent const &b, Velocity aVel,
                                                   Velocity bVel) const {
  if (Physics::collisionRight(a.collisionRect, aVel, b.collisionRect, bVel)) {
    Collision collision;
    if (b.collisionType == COLLISION::SOLID) {
      collision.positionDifference = {
          (a.collisionRect.x + a.collisionRect.w) - b.collisionRect.x, 0};
    }

    collision.velocity = bVel;
    collision.collision = true;
    collision.collisionType = b.collisionType;
    a.right.emplace_back(collision);
  }
}

void CollisionDetectionSystem::checkUpCollision(CollisionComponent &a, CollisionComponent const &b,
                                                Velocity aVel, Velocity bVel) const {
  if (Physics::collisionUp(a.collisionRect, aVel, b.collisionRect, bVel)) {
    Collision collision;
    if (b.collisionType == COLLISION::SOLID) {
      collision.positionDifference = {
          0, a.collisionRect.y - (b.collisionRect.y + b.collisionRect.h)};
    }

    collision.velocity = bVel;
    collision.collision = true;
    collision.collisionType = b.collisionType;
    a.up.emplace_back(collision);
  }
}

void CollisionDetectionSystem::checkDownCollision(CollisionComponent &a,
                                                  CollisionComponent const &b, Velocity aVel,
                                                  Velocity bVel) const {
  if (Physics::collisionDown(a.collisionRect, aVel, b.collisionRect, bVel)) {
    Collision collision;
    if (b.collisionType == COLLISION::SOLID || b.collisionType == COLLISION::LADDERSTART) {
      collision.positionDifference = {
          0, (a.collisionRect.y + a.collisionRect.h) - b.collisionRect.y};
    }
    collision.velocity = bVel;
    collision.collision = true;
    collision.collisionType = b.collisionType;
    a.down.emplace_back(collision);
  }
}

void CollisionDetectionSystem::checkDownRightCollision(CollisionComponent &a,
                                                       CollisionComponent const &b, Velocity aVel,
                                                       Velocity bVel) const {
  if (Physics::collisionDownRight(a.collisionRect, b.collisionRect, aVel)) {
    if (b.collisionType == COLLISION::SOLID || b.collisionType == COLLISION::LADDERSTART) {
      Collision collision;
      collision.velocity = bVel;
      collision.collision = true;
      collision.collisionType = b.collisionType;
      a.downRight.emplace_back(collision);
    }
  }
}

void CollisionDetectionSystem::checkDownLeftCollision(CollisionComponent &a,
                                                      CollisionComponent const &b, Velocity aVel,
                                                      Velocity bVel) const {
  if (Physics::collisionDownLeft(a.collisionRect, b.collisionRect, aVel)) {
    if (b.collisionType == COLLISION::SOLID || b.collisionType == COLLISION::LADDERSTART) {
      Collision collision;
      collision.velocity = bVel;
      collision.collision = true;
      collision.collisionType = b.collisionType;
      a.downLeft.emplace_back(collision);
    }
  }
}

void CollisionDetectionSystem::checkGenericCollisions() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<CollisionComponent, PositionComponent, VelocityComponent>();
  std::vector<entt::entity> entities(view.begin(), view.end());

  for (std::size_t i = 0; i < entities.size(); ++i) {
    for (std::size_t j = i + 1; j < entities.size(); ++j) {
      auto a = entities[i];
      auto b = entities[j];

      auto &collisionA = view.get<CollisionComponent>(a);
      auto &collisionB = view.get<CollisionComponent>(b);

      if (Physics::checkCollision(collisionA.collisionRect, collisionB.collisionRect)) {
        collisionA.collisionIds.emplace_back(b);
        collisionB.collisionIds.emplace_back(a);
      }
    }
  }
}

void CollisionDetectionSystem::updateCollisionComponents() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<CollisionComponent, PositionComponent>();

  for (auto entity : view) {
    CollisionComponent &cc = view.get<CollisionComponent>(entity);
    PositionComponent const &pc = view.get<PositionComponent>(entity);
    updateCollisionRect(cc, pc);
    resetCollisions(cc);
  }
}

void CollisionDetectionSystem::updateCollisionRect(
    CollisionComponent &collisionComponent, PositionComponent const &transformComponent) const {
  collisionComponent.collisionRect.x = transformComponent.position.x;
  collisionComponent.collisionRect.y = transformComponent.position.y;

  collisionComponent.center = {
      (collisionComponent.collisionRect.x + collisionComponent.collisionRect.w +
       collisionComponent.collisionRect.x) /
          2,
      (collisionComponent.collisionRect.y + collisionComponent.collisionRect.h +
       collisionComponent.collisionRect.y) /
          2};
}

void CollisionDetectionSystem::resetCollisions(CollisionComponent &collisionComponent) const {
  collisionComponent.down.clear();
  collisionComponent.up.clear();
  collisionComponent.left.clear();
  collisionComponent.right.clear();
  collisionComponent.downRight.clear();
  collisionComponent.downLeft.clear();
}

void CollisionDetectionSystem::checkProjectileCollision(
    ProjectileComponent &projectile, CollisionComponent const &projectileCollision) const {
  projectile.collided = !projectileCollision.down.empty() || !projectileCollision.up.empty() ||
                        !projectileCollision.left.empty() || !projectileCollision.right.empty();
}
