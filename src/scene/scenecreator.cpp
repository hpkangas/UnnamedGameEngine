#include "scenecreator.hpp"
#include "../components/collisioncomponent.hpp"
#include "../utilities/constants.hpp"
#include "../include/json/json.hpp"
#include "entitycreator.hpp"
#include <SDL2/SDL_rwops.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <utility>

SceneInfo SceneCreator::createLevel() {
  SceneInfo level;

  static nlohmann::json levelJson;

  levelJson = getLevelJson("data/level.json");
  createEntitiesFromJson(levelJson, level);

  return level;
}

nlohmann::json SceneCreator::getLevelJson(std::string const &filePath) {
  static nlohmann::json levelJson;

  std::ifstream ifs(filePath);
  if (!ifs.is_open()) {
    std::cout << "SceneCreator: failed to open " << filePath << "\n";
  }
  try {
    ifs >> levelJson;
  } catch (const std::exception &e) {
    std::cout << "SceneCreator: json parse error: " << e.what() << '\n';
    levelJson = nlohmann::json(); // empty
  }
  ifs.close();
  return levelJson;
}

void SceneCreator::createEntitiesFromJson(nlohmann::json const &levelJson, SceneInfo &level) {
  int x = 0;
  int y = 0;

  std::cout << "Creating scene" << "\n";
  auto tiles = levelJson["tiles"];
  for (const auto& row : tiles.items()) {
    y++;
    x = 0;
    for (const auto& col : row.value().items()) {
      if (col.value() != "") {
        createTileFromJson(col.value(), x, y, level);
      }
      x++;
    }
  }

  
  auto entities = levelJson["entities"];
  for (const auto& entity : entities.items()) {
    std::string type = entity.value().value("type", "");
    int posX = entity.value().value("x", 0);
    int posY = entity.value().value("y", 0);
    createTileFromJson(type, posX, posY, level);
  }

  level.levelLength = x+1000;
  level.levelHeight = y+1000;
  editTileGrid(level);
}

void SceneCreator::createTileFromJson(std::string currentValue, int x, int y, SceneInfo &level) {
  EntityCreator::createEntityOnTilePosition(std::move(currentValue), Position{x, y}, level);
}

//Won't work with different sized entities
void SceneCreator::editTileGrid(SceneInfo &level) {
  level.staticTileGrid.resize(level.levelLength, level.levelHeight + 1);
  auto positions = level.registry.view<CollisionComponent>();
  for (entt::entity entity : positions) {
    CollisionComponent const &cc = level.registry.get<CollisionComponent>(entity);
    level.staticTileGrid.set(cc.collisionRect.x/ Constants::TILE_SIZE, cc.collisionRect.y/ Constants::TILE_SIZE, entity);
  }
}
