#ifndef CONTROLCOMPONENT_HPP
#define CONTROLCOMPONENT_HPP

#include <cstdint>
enum class CONTROL_STATE : std::uint8_t{
  DEAD = 0,
  NORMAL = 1,
  AIRBORNE = 2,
  FALLING = 3,
  CLIMBING = 4,
  ATTACKING = 5,
  SHOOTING = 6
};
struct ControlComponent {
  explicit ControlComponent(CONTROL_STATE state) : controlState(state) {}

  bool canClimbDown = false;
  bool canClimbUp = false;
  CONTROL_STATE controlState = CONTROL_STATE::NORMAL;
};
#endif
