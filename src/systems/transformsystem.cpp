#include "transformsystem.hpp"
#include "../utilities/constants.hpp"
#include <iostream>

void TransformSystem::updateAll() const {
  auto view = currentLevel->registry.view<PositionComponent, VelocityComponent>();
  for (auto entity : view) {
    VelocityComponent &velocityComponent = view.get<VelocityComponent>(entity);
    PositionComponent &positionComponent = view.get<PositionComponent>(entity);
    update(velocityComponent, positionComponent);
  }
}

void TransformSystem::update(VelocityComponent &velocityComponent,
                             PositionComponent &positionComponent) const {

  float &xvel = velocityComponent.velocity.x;
  const float yvel = velocityComponent.velocity.y;
  int &xpos = positionComponent.position.x;
  const int ypos = positionComponent.position.y;

  if (!(xvel == 0)) {
    if (xvel > 0) {

      // if (!velocityComponent.isMoving) {
      //   xvel = xvel * velocityComponent.inertia.x;
      // }
      if (xvel > velocityComponent.currentTopVelocity.x) {
        xvel = velocityComponent.currentTopVelocity.x;
      }

    } else if (xvel < 0) {

      // if (!velocityComponent.isMoving) {
      //   xvel = xvel * velocityComponent.inertia.x;
      // }
      if (xvel < -velocityComponent.currentTopVelocity.x) {
        xvel = -velocityComponent.currentTopVelocity.x;
      }
    }

    positionComponent.position.x = xpos + xvel;
    velocityComponent.isMoving = true;

    positionComponent.tilePosition.x = positionComponent.position.x / Constants::TILE_SIZE;
  } else {
    velocityComponent.isMoving = false;
  }

  if (!(yvel == 0)) {
    positionComponent.position.y = ypos + yvel;
    positionComponent.tilePosition.y = positionComponent.position.y / Constants::TILE_SIZE;
  }

  velocityComponent.currentTopVelocity.x = velocityComponent.topVelocity.x;
}

void moveRight(VelocityComponent &velocityComponent, PositionComponent &positionComponent) {
  positionComponent.facingRight = true;
  velocityComponent.isMoved = true;

  velocityComponent.velocity.x += velocityComponent.velocityIncrement.x;
}

void moveLeft(VelocityComponent &velocityComponent, PositionComponent &positionComponent) {
  positionComponent.facingRight = false;
  velocityComponent.isMoved = true;

  velocityComponent.velocity.x -= velocityComponent.velocityIncrement.x;
}

void moveUp(VelocityComponent &velocityComponent) {
  velocityComponent.isMoved = true;
  velocityComponent.velocity.y = velocityComponent.velocity.y - 8;
  if (velocityComponent.velocity.y < -playerClimbingSpeedMax) {
    velocityComponent.velocity.y = -playerClimbingSpeedMax;
  }
}

void moveDown(VelocityComponent &velocityComponent) {
  velocityComponent.isMoved = true;
  velocityComponent.velocity.y = velocityComponent.velocity.y + 8;
  if (velocityComponent.velocity.y > playerClimbingSpeedMax) {
    velocityComponent.velocity.y = playerClimbingSpeedMax;
  }
}

void jump(VelocityComponent &velocityComponent) {
  velocityComponent.isMoved = true;
  velocityComponent.velocity.y = 0;
  velocityComponent.velocity.y += playerJumpSpeed;
}

void resetJump(VelocityComponent &velocityComponent) {}

void stopX(VelocityComponent &velocityComponent, PositionComponent &positionComponent) {
  stopX(velocityComponent, positionComponent, 0);
}

void stopX(VelocityComponent &velocityComponent, PositionComponent &positionComponent,
           int xposDif) {

  if (velocityComponent.velocity.x != 0) {
    if (xposDif != 0) {
      positionComponent.position.x = positionComponent.position.x - xposDif;
    }
    velocityComponent.velocity.x = 0;
  }
}

void moveToX(VelocityComponent &velocityComponent, PositionComponent &positionComponent,
             int xposDif) {
  positionComponent.position.x = positionComponent.position.x - xposDif;
}

void stopY(VelocityComponent &velocityComponent, PositionComponent &positionComponent) {
  stopY(velocityComponent, positionComponent, 0);
}

void stopY(VelocityComponent &velocityComponent, PositionComponent &positionComponent,
           int yposDif) {
  if (yposDif != 0) {
    positionComponent.position.y = positionComponent.position.y - yposDif;
  }
  velocityComponent.velocity.y = 0;
}
