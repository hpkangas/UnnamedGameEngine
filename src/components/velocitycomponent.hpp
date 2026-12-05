#ifndef VELOCITYCOMPONENT_HPP
#define VELOCITYCOMPONENT_HPP
#include "../utilities/utils.hpp"

constexpr float playerJumpSpeed = -16.0f;
// constexpr float playerSpeed = 1.0f;
// constexpr float playerSpeedMax = 8.0f;
constexpr float playerClimbingSpeedMax = 4.0f;

struct VelocityComponent {
  VelocityComponent(){}
  VelocityComponent(float x, float y) : velocity({x, y}) {}
  VelocityComponent(float x, float y, float topX, float topY, float inertiaX, float inertiaY,
                    float incrementX, float incrementY)
      : velocity({x, y}), topVelocity(topX, topY), inertia(inertiaX, inertiaY),
        velocityIncrement(incrementX, incrementY) {}

  Utils::Velocity velocity{0, 0};
  Utils::Velocity topVelocity{0, 0};
  Utils::Velocity currentTopVelocity = topVelocity;
  Utils::Velocity velocityIncrement{0, 0};
  Utils::Velocity inertia{0, 0};

  bool isMoving = false;
  bool isMoved = false;
};

#endif
