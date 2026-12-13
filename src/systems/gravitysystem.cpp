#include "gravitysystem.hpp"
#include "../components/controlcomponent.hpp"

using namespace Utils;

constexpr float GRAVITY_UNIT = 0.75f;
constexpr float MAX_GRAVITY = 11.0;

void GravitySystem::update() const {
  auto &reg = currentLevel->registry;
  auto view = reg.view<GravityComponent, VelocityComponent>();
  for (auto entity : view) {
    auto &gravityComponent = view.get<GravityComponent>(entity);
    auto &velocityComponent = view.get<VelocityComponent>(entity);
    updateGravity(gravityComponent, velocityComponent, entity);
  }
}

void GravitySystem::updateGravity(GravityComponent &gravityComponent,
                                  VelocityComponent &velocityComponent, entt::entity entity) const {
  auto &reg = currentLevel->registry;

  if (reg.any_of<CollisionComponent>(entity)) {
    const CollisionComponent &collisionComponent= reg.get<CollisionComponent>(entity);

    if (collisionComponent.down.collisionWith(COLLISION::SOLID) &&
        (collisionComponent.down.collisionWith(COLLISION::LADDER))) {
      gravityComponent.gravityState = GRAVITY_STATE::GROUNDED;

    } else if (collisionComponent.down.collisionWith(COLLISION::SOLID) ||
               collisionComponent.down.collisionWith(COLLISION::LADDERSTART)||
              collisionComponent.down.collisionWith(COLLISION::PUSHABLE)) {
      gravityComponent.gravityState = GRAVITY_STATE::GROUNDED;
    } else {
      gravityComponent.gravityState = GRAVITY_STATE::AIRBORNE;
    }
  }

  if (reg.any_of<ControlComponent>(entity)) {
    const ControlComponent &controlComponent = reg.get<ControlComponent>(entity);
    if (controlComponent.controlState == CONTROL_STATE::CLIMBING) {
      gravityComponent.gravityState = GRAVITY_STATE::GROUNDED;
    }
  }

  switch (gravityComponent.gravityState) {
  case GRAVITY_STATE::GROUNDED:
    break;

  case GRAVITY_STATE::AIRBORNE:
    gravity(velocityComponent);
    break;

  default:
    break;
  }
}

void GravitySystem::gravity(VelocityComponent &velocityComponent) const {
  if (velocityComponent.velocity.y < MAX_GRAVITY) {
    velocityComponent.velocity.y = velocityComponent.velocity.y + GRAVITY_UNIT;
  }
}
