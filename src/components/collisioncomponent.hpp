#ifndef COLLISIONCOMPONENT_HPP
#define COLLISIONCOMPONENT_HPP
#include "../include/entt/entt.hpp"
#include "../include/json/json.hpp"
#include "../utilities/utils.hpp"
#include "SDL2/SDL_rect.h"
#include <vector>
#include <cstdint>

enum class COLLISION : std::uint8_t{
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


struct Collision {
  entt::entity entity = entt::null;
  COLLISION collisionType = COLLISION::EMPTY;
  Utils::Position positionDifference = {0, 0};
  Utils::Velocity velocity = {0, 0};
  bool collision = false;
  
  void reset() {
    collision = false;
    collisionType = COLLISION::EMPTY;
    positionDifference = {0, 0};
    velocity = {0, 0};
    entity = entt::null;
  }
};

struct Collisions : std::vector<Collision> {
  template <typename... CollisionTypes>
  bool collisionWith(COLLISION collisionType, CollisionTypes... collisionTypes) const {
    for (Collision collision : *this) {
      if (collision.collisionType == collisionType ||
          ((collision.collisionType == collisionTypes) || ...)) {
        return true;
      }
    }
    return false;
  }

  bool hasCollidedWithEntity(entt::entity id) const{
    for (Collision collision : *this) {
      if (collision.entity == id) {
        return true;
      }
    }
    return false;
  }


};


NLOHMANN_JSON_SERIALIZE_ENUM(COLLISION, {{COLLISION::EMPTY, "EMPTY"},
                                         {COLLISION::SOLID, "SOLID"},
                                         {COLLISION::SEMISOLID, "SEMISOLID"},
                                         {COLLISION::LADDER, "LADDER"},
                                         {COLLISION::LADDERSTART, "LADDERSTART"},
                                         {COLLISION::PUSHABLE, "PUSHABLE"},
                                         {COLLISION::PC, "PC"},
                                         {COLLISION::ENEMY, "ENEMY"},
                                         {COLLISION::PROJECTILE, "PROJECTILE"}})

struct CollisionComponent {
  CollisionComponent(SDL_Rect collision, COLLISION collisionType)
      : collisionRect(collision), collisionType(collisionType) {}
  SDL_Rect collisionRect{0, 0, 0, 0};
  const COLLISION collisionType;
  Utils::Position center = {(collisionRect.x + collisionRect.w + collisionRect.w) / 2,
                            (collisionRect.y + collisionRect.h + collisionRect.h) / 2};

  std::vector<entt::entity> collisionIds;

  Collisions up;
  Collisions down;
  Collisions left;
  Collisions right;

  Collisions downRight;
  Collisions downLeft;

  
};

#endif
