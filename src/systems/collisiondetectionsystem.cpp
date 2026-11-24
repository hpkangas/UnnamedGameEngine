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

void CollisionDetectionSystem::checkCollisionsOnGrid(CollisionComponent &cc,
                                                     PositionComponent const &position,
                                                     VelocityComponent const &velocity,
                                                     entt::entity const entity) const {
  auto &reg = currentLevel->registry;
  const Velocity &vel = velocity.velocity;

  TileGrid const &grid = currentLevel->staticTileGrid;
  constexpr int pad = 32;
  const int minTx = (cc.collisionRect.x - pad) / Constants::TILE_SIZE;
  const int maxTx = (cc.collisionRect.x + cc.collisionRect.w + pad) / Constants::TILE_SIZE;
  const int minTy = (cc.collisionRect.y - pad) / Constants::TILE_SIZE;
  const int maxTy = (cc.collisionRect.y + cc.collisionRect.h + pad) / Constants::TILE_SIZE;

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

        CollisionComponent const *tileC = reg.try_get<CollisionComponent>(entityAtCoordinate);
        Velocity tileVel = {0, 0};
        if (reg.try_get<VelocityComponent>(entityAtCoordinate)) {
          tileVel = reg.try_get<VelocityComponent>(entityAtCoordinate)->velocity;
        }
        if (!tileC) {
          continue;
        }

        checkLeftCollision(cc, *tileC, vel, tileVel);
        checkDownLeftCollision(cc, *tileC, vel, tileVel);
        checkRightCollision(cc, *tileC, vel, tileVel);
        checkDownRightCollision(cc, *tileC, vel, tileVel);
        checkDownCollision(cc, *tileC, vel, tileVel);
        checkUpCollision(cc, *tileC, vel, tileVel);
      }
    }
  }
}

void CollisionDetectionSystem::checkLeftCollision(CollisionComponent &objectCollision,
                                                  CollisionComponent const &tileCollision,
                                                  Velocity objVel, Velocity const &tileVel) const {

  if (Physics::collisionLeft(objectCollision.collisionRect, objVel, tileCollision.collisionRect,
                             tileVel)) {
    if (tileCollision.collisionType == COLLISION::SOLID) {
      objectCollision.left.positionDifference = {
          objectCollision.collisionRect.x -
              (tileCollision.collisionRect.x + tileCollision.collisionRect.w),
          0};
    }

    objectCollision.left.velocity = tileVel;
    objectCollision.left.collision = true;
    objectCollision.left.collisionTypes.emplace_back(tileCollision.collisionType);
  }
}

void CollisionDetectionSystem::checkRightCollision(CollisionComponent &objectCollision,
                                                   CollisionComponent const &tileCollision,
                                                   Velocity objVel, Velocity const &tileVel) const {
  if (Physics::collisionRight(objectCollision.collisionRect, objVel, tileCollision.collisionRect,
                              tileVel)) {
    if (tileCollision.collisionType == COLLISION::SOLID) {
      objectCollision.right.positionDifference = {(objectCollision.collisionRect.x +
                                                   objectCollision.collisionRect.w) -
                                                  tileCollision.collisionRect.x},
      0;
    }

    objectCollision.right.velocity = tileVel;
    objectCollision.right.collision = true;
    objectCollision.right.collisionTypes.emplace_back(tileCollision.collisionType);
  }
}

void CollisionDetectionSystem::checkUpCollision(CollisionComponent &objectCollision,
                                                CollisionComponent const &tileCollision,
                                                Velocity objVel, Velocity const &tileVel) const {
  if (Physics::collisionUp(objectCollision.collisionRect, objVel, tileCollision.collisionRect,
                           tileVel)) {
    if (tileCollision.collisionType == COLLISION::SOLID) {
      objectCollision.up.positionDifference = {
          0, (objectCollision.collisionRect.y) -
                 (tileCollision.collisionRect.y + tileCollision.collisionRect.h)};
    }

    objectCollision.up.collision = true;
    objectCollision.up.collisionTypes.emplace_back(tileCollision.collisionType);
  }
}

void CollisionDetectionSystem::checkDownCollision(CollisionComponent &objectCollision,
                                                  CollisionComponent const &tileCollision,
                                                  Velocity objVel, Velocity const &tileVel) const {
  if (Physics::collisionDown(objectCollision.collisionRect, objVel, tileCollision.collisionRect,
                             tileVel)) {
    if (tileCollision.collisionType == COLLISION::SOLID ||
        tileCollision.collisionType == COLLISION::LADDERSTART) {
      objectCollision.down.positionDifference = {
          0, (objectCollision.collisionRect.y + objectCollision.collisionRect.h) -
                 tileCollision.collisionRect.y};
    }
    objectCollision.down.velocity = tileVel;
    objectCollision.down.collision = true;
    objectCollision.down.collisionTypes.emplace_back(tileCollision.collisionType);
  }
}

void CollisionDetectionSystem::checkDownRightCollision(CollisionComponent &objectCollision,
                                                       CollisionComponent const &tileCollision,
                                                       Velocity objVel,
                                                       Velocity const &tileVel) const {
  if (Physics::collisionDownRight(objectCollision.collisionRect, tileCollision.collisionRect,
                                  objVel)) {
    if (tileCollision.collisionType == COLLISION::SOLID ||
        tileCollision.collisionType == COLLISION::LADDERSTART) {

      objectCollision.downRight.collision = true;
    }
  }
}

void CollisionDetectionSystem::checkDownLeftCollision(CollisionComponent &objectCollision,
                                                      CollisionComponent const &tileCollision,
                                                      Velocity objVel,
                                                      Velocity const &tileVel) const {
  if (Physics::collisionDownLeft(objectCollision.collisionRect, tileCollision.collisionRect,
                                 objVel)) {
    if (tileCollision.collisionType == COLLISION::SOLID ||
        tileCollision.collisionType == COLLISION::LADDERSTART) {

      objectCollision.downLeft.collision = true;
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
  collisionComponent.down.reset();
  collisionComponent.up.reset();
  collisionComponent.left.reset();
  collisionComponent.right.reset();
  collisionComponent.downRight.reset();
  collisionComponent.downLeft.reset();
}

void CollisionDetectionSystem::checkProjectileCollision(
    ProjectileComponent &projectile, CollisionComponent const &projectileCollision) const {
  projectile.collided = projectileCollision.down.collision || projectileCollision.up.collision ||
                        projectileCollision.left.collision || projectileCollision.right.collision;
}
