#ifndef AICOMPONENT_HPP
#define AICOMPONENT_HPP

#include <cstdint>

enum class AI_STATE : std::uint8_t { DEAD = 0, NORMAL = 1, AIRBORNE = 2, ATTACKING = 3 };

struct AIComponent {
  bool on = true;
  bool movingRight = true;
  AI_STATE state = AI_STATE::NORMAL;
};

#endif
