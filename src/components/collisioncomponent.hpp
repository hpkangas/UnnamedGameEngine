#ifndef COLLISIONCOMPONENT_HPP
#define COLLISIONCOMPONENT_HPP
#include "../include/entt/entt.hpp"
#include "../include/json/json.hpp"
#include "../utilities/utils.hpp"
#include "SDL_rect.h"
#include <vector>

enum class COLLISION {
  EMPTY = 0,
  SOLID = 1,
  SEMISOLID = 2,
  LADDER = 3,
  LADDERSTART = 4,
  PUSHABLE = 5,
  PC = 6,
  ENEMY = 7,
  PROJECTILE = 8
};

typedef std::vector<COLLISION> collisionTypes;
struct Collision {
  bool collision = false;
  std::vector<COLLISION> collisionTypes;
  Utils::Position positionDifference = {0, 0};
  Utils::Velocity velocity = {0, 0};

  void reset() {
    collision = false;
    collisionTypes.clear();
    positionDifference = {0, 0};
    velocity = {0, 0};
  }
};

NLOHMANN_JSON_SERIALIZE_ENUM(COLLISION, {
                                            {COLLISION::EMPTY, "EMPTY"},
                                            {COLLISION::SOLID, "SOLID"},
                                            {COLLISION::SEMISOLID, "SEMISOLID"},
                                            {COLLISION::LADDER, "LADDER"},
                                            {COLLISION::LADDERSTART, "LADDERSTART"},
                                            {COLLISION::PUSHABLE, "PUSHABLE"},
                                            {COLLISION::PC, "PC"},
                                            {COLLISION::ENEMY, "ENEMY"},
                                            {COLLISION::PROJECTILE, "PROJECTILE"}
                                        })

struct CollisionComponent {
  explicit CollisionComponent(SDL_Rect collision, COLLISION collisionType) : collisionRect(collision),collisionType(collisionType) {}
  SDL_Rect collisionRect{0, 0, 0, 0};
  COLLISION collisionType;
  Utils::Position center = {(collisionRect.x + collisionRect.w + collisionRect.w) / 2,
                            (collisionRect.y + collisionRect.h + collisionRect.h) / 2};

  std::vector<entt::entity> collisionIds;

  Collision up;
  Collision down;
  Collision left;
  Collision right;

  Collision downRight;
  Collision downLeft;
};

#endif
