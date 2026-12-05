#ifndef TILECOMPONENT_HPP
#define TILECOMPONENT_HPP
#include "../include/json/json.hpp"
#include "../utilities/utils.hpp"

enum class TILE : std::uint8_t {
  EMPTY = 0,
  SOLID = 1,
  SEMISOLID = 2,
  LADDER = 3,
  LADDERSTART = 4,
  PUSHABLE = 5
};

NLOHMANN_JSON_SERIALIZE_ENUM(TILE, {
                                       {TILE::EMPTY, "EMPTY"},
                                       {TILE::SOLID, "SOLID"},
                                       {TILE::SEMISOLID, "SEMISOLID"},
                                       {TILE::LADDER, "LADDER"},
                                       {TILE::LADDERSTART, "LADDERSTART"},
                                       {TILE::PUSHABLE, "PUSHABLE"},
                                   })

struct TileComponent {
  explicit TileComponent(TILE tile, int x, int y) : tile(tile), tilePosition({x, y}) {}
  TILE tile = TILE::EMPTY;
  Utils::Position tilePosition{0, 0};
};

#endif
