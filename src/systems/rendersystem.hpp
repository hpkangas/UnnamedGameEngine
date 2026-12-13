#ifndef RENDERSYSTEM_HPP
#define RENDERSYSTEM_HPP
#include "../components/rendercomponent.hpp"
#include "../scene/sceneinfo.hpp"
#include "SDL2/SDL_rect.h"

class RenderSystem {
  void renderStatic(const RenderInfo &RenderInfo) const;
  void renderNonStatic(const RenderInfo &RenderInfo) const;
  bool inView(const SDL_Rect &destinationRect) const;

public:
  explicit RenderSystem(SceneInfo &level) : currentLevel(level) {}
  void update() const;
  void render() const;

private:
  SceneInfo &currentLevel;
};

#endif
