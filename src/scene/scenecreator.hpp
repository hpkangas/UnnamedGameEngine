#pragma once
#ifndef SCENECREATOR_HPP
#define SCENECREATOR_HPP
#include "sceneinfo.hpp"
#include "../include/json/json.hpp"

namespace SceneCreator {
void createLevel(SceneInfo &level);
void createTileFromJson(std::string currentValue, int x, int y, SceneInfo &level);
nlohmann::json getLevelJson(std::string const &filePath);
void createEntitiesFromJson(nlohmann::json const &levelJson, SceneInfo &level);
void editTileGrid(SceneInfo &level);

}
#endif
