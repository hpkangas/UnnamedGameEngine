#pragma once
#ifndef TILEGRID_HPP
#define TILEGRID_HPP

#include "../include/entt/entt.hpp"
#include "../utilities/constants.hpp"
#include "../utilities/utils.hpp"
#include "SDL2/SDL_rect.h"

using Utils::Position;
using namespace Constants;

struct TileGrid {
  int width = 0;
  int height = 0;
  std::map<Position, std::vector<entt::entity>> entityCellPositions;
  std::unordered_map<entt::entity, std::vector<Position>> occupiedCells;

  static const std::vector<entt::entity> &empty() {
    static const std::vector<entt::entity> empty;
    return empty;
  }

  void resize(int w, int h) {
    width = w;
    height = h;

    if (width <= 0 || height <= 0) {
      entityCellPositions.clear();
      occupiedCells.clear();
    }
  }

  const std::vector<entt::entity> &at(int tx, int ty) const {
    if (tx < 0 || ty < 0 || tx >= width || ty >= height) {
      return empty();
    }
    const auto it = entityCellPositions.find(Position{tx, ty});
    return it == entityCellPositions.end() ? empty() : it->second;
  }

  const std::vector<Position> &getCells(entt::entity id) const {
    static const std::vector<Position> empty;

    const auto it = occupiedCells.find(id);
    return it == occupiedCells.end() ? empty : it->second;
  }

  void set(int tx, int ty, entt::entity id) {
    if (!isInBounds(tx, ty) || id == entt::null) {
      return;
    }

    const Position position{tx, ty};

    auto &entities = entityCellPositions[position];
    if (entities.size() < entities.capacity()) {
    }

    if (std::find(entities.begin(), entities.end(), id) == entities.end()) {
      entities.emplace_back(id);
    }

    auto &positions = occupiedCells[id];
    if (std::find(positions.begin(), positions.end(), position) == positions.end()) {
      positions.emplace_back(position);
    }
  }

  bool isInBounds(int tx, int ty) const { return tx >= 0 && ty >= 0 && tx < width && ty < height; }

  void addRect(int left, int top, int right, int bottom, entt::entity entity) {
    for (int ty = top; ty <= bottom; ++ty) {
      for (int tx = left; tx <= right; ++tx) {
        set(tx, ty, entity);
      }
    }
  }

  void updateEntity(int oldLeft, int oldTop, int oldRight, int oldBottom, entt::entity entity) {
    remove(entity);

    for (int ty = oldTop; ty <= oldBottom; ++ty) {
      for (int tx = oldLeft; tx <= oldRight; ++tx) {
        set(tx, ty, entity);
      }
    }
  }

  void updateEntity(const SDL_Rect &rect, entt::entity entity) {
    remove(entity);

    const int left = rect.x / Constants::TILE_SIZE;
    const int top = rect.y / Constants::TILE_SIZE;
    const int right = (rect.x + rect.w - 1) / Constants::TILE_SIZE;
    const int bottom = (rect.y + rect.h - 1) / Constants::TILE_SIZE;

    addRect(left, top, right, bottom, entity);
  }

  void remove(entt::entity id) {
    const auto entityIt = occupiedCells.find(id);
    if (entityIt == occupiedCells.end()) {
      return;
    }

    for (const Position &position : entityIt->second) {
      const auto cellIt = entityCellPositions.find(position);
      if (cellIt == entityCellPositions.end()) {
        continue;
      }

      auto &entities = cellIt->second;
      entities.erase(std::remove(entities.begin(), entities.end(), id), entities.end());

      if (entities.empty()) {
        entityCellPositions.erase(cellIt);
      }
    }

    occupiedCells.erase(entityIt);
  }
};

#endif
