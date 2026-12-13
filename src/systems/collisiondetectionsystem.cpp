#include "collisiondetectionsystem.hpp"
#include "../components/collisioncomponent.hpp"
#include "../components/controlcomponent.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/projectilecomponent.hpp"
#include "../components/pushablecomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../utilities/constants.hpp"
#include "../utilities/physics.hpp"
#include "transformsystem.hpp"
#include <cstdio>

void CollisionDetectionSystem::update() {

  // repetition TODO update only entities that have moved or changed position due to player input or
  // physics
  CollisionDetectionSystem::resetCollisions();
  CollisionDetectionSystem::updateCollisionComponents();
  CollisionDetectionSystem::checkCollisions();
  CollisionDetectionSystem::handlePushableCollisions();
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

void CollisionDetectionSystem::handlePushableCollisions() {
  auto &reg = currentLevel->registry;
  auto view =
      reg.view<CollisionComponent, PositionComponent, VelocityComponent, ControlComponent>();
  for (auto entity : view) {
    CollisionComponent const &cc = view.get<CollisionComponent>(entity);
    VelocityComponent &vc = view.get<VelocityComponent>(entity);
    PositionComponent &pc = view.get<PositionComponent>(entity);

    for (Collision const &collision : cc.right) {
      if (collision.collisionType == COLLISION::PUSHABLE && cc.collisionType == COLLISION::PC) {
        checkPushableCollisions(vc, pc, collision, entity, collision.entity);
      }
    }

    for (Collision const &collision : cc.left) {
      if (collision.collisionType == COLLISION::PUSHABLE && cc.collisionType == COLLISION::PC) {
        checkPushableCollisions(vc, pc, collision, entity, collision.entity);
      }
    }
  }
}

void CollisionDetectionSystem::checkPushableCollisions(VelocityComponent &vc, PositionComponent &pc,
                                                       Collision const &collision,
                                                       entt::entity playerEntity,
                                                       entt::entity entity) const {
  auto &pushableVel = currentLevel->registry.get<VelocityComponent>(entity);
  auto &pushable = currentLevel->registry.get<PushableComponent>(entity);

  if (pushable.canMove) {
    if (vc.velocity.x > 0) {
      pushableVel.velocity.x += pushableVel.velocityIncrement.x;
    } else if (vc.velocity.x < 0) {
      pushableVel.velocity.x -= pushableVel.velocityIncrement.x;
    }
    stopX(vc, pc, collision.positionDifference.x);

    pushable.isPushed = true;
    pushable.pushedBy = playerEntity;
    vc.currentTopVelocity.x = pushableVel.topVelocity.x;
    vc.velocity.x = pushableVel.velocity.x;
  } else {
    stopX(vc, pc, collision.positionDifference.x);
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
      const std::vector<entt::entity> &entities = grid.at(tx, ty);
      if (!entities.empty()) {

        for (entt::entity entityAtCoordinate : entities) {
          if (entityAtCoordinate != entt::null || entityAtCoordinate != entity) {

            CollisionComponent const *b = reg.try_get<CollisionComponent>(entityAtCoordinate);
            if (!b) {
              continue;
            }

            Velocity bVel = {0, 0};
            if (reg.try_get<VelocityComponent>(entityAtCoordinate)) {
              bVel = reg.try_get<VelocityComponent>(entityAtCoordinate)->velocity;
            }

            checkLeftCollision(a, *b, aVel, bVel, entityAtCoordinate);
            checkDownLeftCollision(a, *b, aVel, bVel, entityAtCoordinate);
            checkRightCollision(a, *b, aVel, bVel, entityAtCoordinate);
            checkDownRightCollision(a, *b, aVel, bVel, entityAtCoordinate);
            checkDownCollision(a, *b, aVel, bVel, entityAtCoordinate);
            checkUpCollision(a, *b, aVel, bVel, entityAtCoordinate);
          }
        }
      }
    }
  }
}

void CollisionDetectionSystem::checkLeftCollision(CollisionComponent &a,
                                                  CollisionComponent const &b, Velocity aVel,
                                                  Velocity bVel, entt::entity entity) const {

  if (!a.left.hasCollidedWithEntity(entity)) {
    if (Physics::collisionLeft(a.collisionRect, aVel, b.collisionRect, bVel)) {
      Position positionDifference = {a.collisionRect.x - (b.collisionRect.x + b.collisionRect.w),
                                     0};

      addCollision(a.left, b, entity, bVel, positionDifference);
    }
  }
}

void CollisionDetectionSystem::checkRightCollision(CollisionComponent &a,
                                                   CollisionComponent const &b, Velocity aVel,
                                                   Velocity bVel, entt::entity entity) const {
  if (!a.right.hasCollidedWithEntity(entity)) {
    if (Physics::collisionRight(a.collisionRect, aVel, b.collisionRect, bVel)) {
      Position positionDifference = {(a.collisionRect.x + a.collisionRect.w) - b.collisionRect.x,
                                     0};

      addCollision(a.right, b, entity, bVel, positionDifference);
    }
  }
}

void CollisionDetectionSystem::checkUpCollision(CollisionComponent &a, CollisionComponent const &b,
                                                Velocity aVel, Velocity bVel,
                                                entt::entity entity) const {
  if (!a.up.hasCollidedWithEntity(entity)) {
    if (Physics::collisionUp(a.collisionRect, aVel, b.collisionRect, bVel)) {
      Position positionDifference = {0,
                                     a.collisionRect.y - (b.collisionRect.y + b.collisionRect.h)};

      addCollision(a.up, b, entity, bVel, positionDifference);
    }
  }
}

void CollisionDetectionSystem::checkDownCollision(CollisionComponent &a,
                                                  CollisionComponent const &b, Velocity aVel,
                                                  Velocity bVel, entt::entity entity) const {

  if (!a.down.hasCollidedWithEntity(entity)) {
    if (Physics::collisionDown(a.collisionRect, aVel, b.collisionRect, bVel)) {
      Position positionDifference = {0,
                                     (a.collisionRect.y + a.collisionRect.h) - b.collisionRect.y};
      addCollision(a.down, b, entity, bVel, positionDifference);
    }
  }
}

void CollisionDetectionSystem::checkDownRightCollision(CollisionComponent &a,
                                                       CollisionComponent const &b, Velocity aVel,
                                                       Velocity bVel, entt::entity entity) const {
  if (!a.downRight.hasCollidedWithEntity(entity)) {
    if (Physics::collisionDownRight(a.collisionRect, b.collisionRect, aVel)) {
      Position positionDifference = {0, 0};
      addCollision(a.downRight, b, entity, bVel, positionDifference);
    }
  }
}

void CollisionDetectionSystem::checkDownLeftCollision(CollisionComponent &a,
                                                      CollisionComponent const &b, Velocity aVel,
                                                      Velocity bVel, entt::entity entity) const {
  if (!a.downLeft.hasCollidedWithEntity(entity)) {
    if (Physics::collisionDownLeft(a.collisionRect, b.collisionRect, aVel)) {
      Position positionDifference = {0, 0};
      addCollision(a.downLeft, b, entity, bVel, positionDifference);
    }
  }
}

void CollisionDetectionSystem::addCollision(Collisions &collisions, CollisionComponent const &other,
                                            entt::entity otherEntity, Velocity otherVelocity,
                                            Position correction) const {

  Collision collision;
  collision.entity = otherEntity;
  collision.collisionType = other.collisionType;
  collision.velocity = otherVelocity;
  collision.collision = true;
  collision.positionDifference = correction;
  collisions.emplace_back(collision);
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
  auto view = reg.view<CollisionComponent, PositionComponent, VelocityComponent>();

  for (auto entity : view) {
    CollisionComponent &cc = view.get<CollisionComponent>(entity);
    PositionComponent const &pc = view.get<PositionComponent>(entity);
    updateCollisionRect(cc, pc);
    updateTileGridPosition(cc, entity);
  }
}

void CollisionDetectionSystem::updateTileGridPosition(CollisionComponent &collisionComponent,
                                                      entt::entity entity) const {
  int x = collisionComponent.collisionRect.x / Constants::TILE_SIZE;
  int y = collisionComponent.collisionRect.y / Constants::TILE_SIZE;
  int topRight = (collisionComponent.collisionRect.x + collisionComponent.collisionRect.w) /
                 Constants::TILE_SIZE;
  int bottomLeft = (collisionComponent.collisionRect.y + collisionComponent.collisionRect.h) /
                   Constants::TILE_SIZE;

  std::vector<Position> positions = {Position{x, y}, Position{x, bottomLeft}, Position{topRight, y},
                                     Position{topRight, bottomLeft}};

  auto &grid = currentLevel->staticTileGrid;
  grid.remove(entity);
  const SDL_Rect &rect = collisionComponent.collisionRect;
  const int left = rect.x / Constants::TILE_SIZE;
  const int top = rect.y / Constants::TILE_SIZE;
  const int right =
      (rect.x + rect.w - 1) / Constants::TILE_SIZE;
  const int bottom =
      (rect.y + rect.h - 1) / Constants::TILE_SIZE;
  grid.addRect(left, top, right, bottom, entity);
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

void CollisionDetectionSystem::resetCollisions() const {
  auto &reg = currentLevel->registry;
  auto view = reg.view<CollisionComponent, PositionComponent, VelocityComponent>();

  for (auto entity : view) {
    CollisionComponent &cc = view.get<CollisionComponent>(entity);
    resetCollision(cc);
  }
}

void CollisionDetectionSystem::resetCollision(CollisionComponent &collisionComponent) const {
  collisionComponent.down.clear();
  collisionComponent.up.clear();
  collisionComponent.left.clear();
  collisionComponent.right.clear();
  collisionComponent.downRight.clear();
  collisionComponent.downLeft.clear();
  collisionComponent.collisionIds.clear();
}

void CollisionDetectionSystem::checkProjectileCollision(
    ProjectileComponent &projectile, CollisionComponent const &projectileCollision) const {
  projectile.collided = !projectileCollision.down.empty() || !projectileCollision.up.empty() ||
                        !projectileCollision.left.empty() || !projectileCollision.right.empty();
}
