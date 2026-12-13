#ifndef ANIMATIONSYSTEM_HPP
#define ANIMATIONSYSTEM_HPP
#include "../components/animationcomponent.hpp"
#include "../components/rendercomponent.hpp"
#include "../components/shootcomponent.hpp"
#include "../scene/sceneinfo.hpp"

class AnimationSystem {
public:
  explicit AnimationSystem(SceneInfo &level) : currentLevel(level) {}
  void update();

private:
  SceneInfo &currentLevel;
  void resetAnimation(AnimationComponent &animationComponent) const;

  void determineAnimationState(AnimationComponent &animationComponent, entt::entity entity) const;

  void playFrame(RenderComponent &renderComponent, int const frame) const;
  void playFrame(RenderComponent &renderComponent, int const y, int const frame) const;
  void playFrame(RenderComponent &renderComponent, int const y, int const w, int const h,
                 int const frame) const;

  void animate(AnimationComponent &animationComponent, entt::entity entity) const;

  void resetAnimationFrame(AnimationComponent &animationComponent) const;
};

#endif
