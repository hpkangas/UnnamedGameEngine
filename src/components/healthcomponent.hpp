#pragma once
#ifndef HEALTHCOMPONENT_HPP
#define HEALTHCOMPONENT_HPP
#include <cstdint>

enum class HEALTH_STATE : std::uint8_t { DEAD = 0, DAMAGED = 1, HEALTHY = 2 };

struct HealthComponent {
  explicit HealthComponent(int maxHealth) : maxHealth(maxHealth) {}
  HEALTH_STATE healthState = HEALTH_STATE::HEALTHY;
  int maxHealth = 0;
  int currentHealth = maxHealth;
  int damageTaken = 0;
};

#endif
