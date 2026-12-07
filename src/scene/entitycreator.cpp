#include "entitycreator.hpp"
#include "../components/aicomponent.hpp"
#include "../components/animationcomponent.hpp"
#include "../components/attackcomponent.hpp"
#include "../components/pushablecomponent.hpp"
#include "../components/collisioncomponent.hpp"
#include "../components/controlcomponent.hpp"
#include "../components/gravitycomponent.hpp"
#include "../components/healthcomponent.hpp"
#include "../components/positioncomponent.hpp"
#include "../components/projectilecomponent.hpp"
#include "../components/rendercomponent.hpp"
#include "../components/shootcomponent.hpp"
#include "../components/tilecomponent.hpp"
#include "../components/velocitycomponent.hpp"
#include "../include/json/json.hpp"
#include "../texturemanager.hpp"
#include "../utilities/constants.hpp"
#include "SDL2/SDL_rect.h"
#include "SDL2/SDL_render.h"
#include <SDL2/SDL_rwops.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>

using namespace Constants;
// --- Begin: JSON template helpers and template-driven entity creation ---

struct SpriteDef {
  std::string texture;
  SDL_Rect sourceRect;
  RENDER_LAYER layer;
};

static SpriteDef parseSpriteFromJSON(const nlohmann::json &entityDef) {
  SpriteDef def;
  if (entityDef.contains("sprite")) {
    auto &s = entityDef["sprite"];
    def.texture = s.value("texture", "error.png");

    auto &r = s["sourceRect"];
    def.sourceRect = {r.value("x", 0), r.value("y", 0), r.value("w", 128), r.value("h", 128)};

    def.layer = s["layer"];
  }
  return def;
}
// cached templates from data/data.json
static nlohmann::json g_entityTemplates;
static bool loadEntityTemplatesOnce() {
  if (!g_entityTemplates.is_null()) {
    return true;
  }

  std::string dataFilePath = "data/data.json";
  std::ifstream ifs(dataFilePath);
  if (!ifs.is_open()) {
    std::cout << "EntityCreator: failed to open " << dataFilePath << "\n";
    return false;
  }
  try {
    ifs >> g_entityTemplates;
  } catch (const std::exception &e) {
    std::cout << "EntityCreator: json parse error: " << e.what() << '\n';
    g_entityTemplates = nlohmann::json(); // empty
    return false;
    ifs.close();
  }
  ifs.close();
  return true;
}

static nlohmann::json findTemplateByType(const std::string_view &type) {
  if (!loadEntityTemplatesOnce()) {
    return nlohmann::json();
  }
  if (!g_entityTemplates.contains("entities")) {
    return nlohmann::json();
  }
  for (auto const &entDef : g_entityTemplates["entities"]) {
    if (entDef.value("type", "") == type) {
      return entDef;
    }
  }
  return nlohmann::json();
}

// Map texture filename (from the JSON) to TextureManager index.
// The game loads textures in a fixed order in TextureManager::loadTextures().
// Adjust mapping if you change load order or add more textures.
static int textureIndexFromName(const std::string &textureName) {
  return TextureManager::getTextureIndex(textureName);
}

entt::entity createEntityFromTemplate(const nlohmann::json &def, Position position, Velocity vel,
                                      SceneInfo &level) {
  if (def.is_null()) {
    return entt::null;
  }

  auto entity = level.registry.create();

  level.registry.emplace<PositionComponent>(entity, position.x, position.y);

  if (def.contains("velocity")) {
    auto velocityDef = def["velocity"];
    Velocity velocity;
    if (vel.x == 0 && vel.y == 0) {
      velocity = {velocityDef["currentVelocity"].value("x", 0.0f),
                  velocityDef["currentVelocity"].value("y", 0.0f)};
    } else {
      velocity = vel;
    }

    Velocity topVelocity = {velocityDef["topVelocity"].value("x", 0.0f),
                            velocityDef["topVelocity"].value("y", 0.0f)};
    Velocity inertia = {velocityDef["inertia"].value("x", 0.0f),
                        velocityDef["inertia"].value("y", 0.0f)};
    Velocity increment = {velocityDef["velocityIncrement"].value("x", 0.0f),
                          velocityDef["velocityIncrement"].value("y", 0.0f)};

    level.registry.emplace<VelocityComponent>(entity, velocity.x, velocity.y, topVelocity.x,
                                              topVelocity.y, inertia.x, inertia.y, increment.x,
                                              increment.y);
  }

  // Sprite/render (if present)
  SpriteDef sprite = parseSpriteFromJSON(def);
  if (!sprite.texture.empty()) {
    int texIndex = textureIndexFromName(sprite.texture);
    SDL_Rect src = sprite.sourceRect;
    SDL_Rect dst = {position.x, position.y, src.w, src.h};
    level.registry.emplace<RenderComponent>(entity, src, dst, SDL_FLIP_NONE, texIndex,
                                            sprite.layer);
    if (def.contains("animation")) {
      auto &ac = level.registry.emplace<AnimationComponent>(entity);
      auto animationKey = def["animation"];

      if (animationKey.contains("WALK")) {
        ac.walking.spriteSheetY = animationKey["WALK"]["spriteSheetY"];
        ac.walking.maxFrames = animationKey["WALK"]["maxFrames"];
      }
      if (animationKey.contains("ATTACKING")) {
        ac.attacking.spriteSheetY = animationKey["ATTACKING"]["spriteSheetY"];
        ac.attacking.maxFrames = animationKey["ATTACKING"]["maxFrames"];
      }

      if (animationKey.contains("CLIMBING")) {
        ac.climbing.spriteSheetY = animationKey["CLIMBING"]["spriteSheetY"];
        ac.climbing.maxFrames = animationKey["CLIMBING"]["maxFrames"];
      }

      if (animationKey.contains("DYING")) {
        ac.dying.spriteSheetY = animationKey["DYING"]["spriteSheetY"];
        ac.dying.maxFrames = animationKey["DYING"]["maxFrames"];
      }

      if (animationKey.contains("AIRBORNE")) {
        ac.airborne.spriteSheetY = animationKey["AIRBORNE"]["spriteSheetY"];
        ac.airborne.maxFrames = animationKey["AIRBORNE"]["maxFrames"];
      }

      if (animationKey.contains("PUSH")) {
        ac.pushing.spriteSheetY = animationKey["PUSH"]["spriteSheetY"];
        ac.pushing.maxFrames = animationKey["PUSH"]["maxFrames"];
      }

      if (animationKey.contains("STILL")) {
        ac.still.spriteSheetY = animationKey["STILL"]["spriteSheetY"];
        ac.still.maxFrames = animationKey["STILL"]["maxFrames"];
      }

      if (animationKey.contains("WALK")) {
        ac.walking.spriteSheetY = animationKey["WALK"]["spriteSheetY"];
        ac.walking.maxFrames = animationKey["WALK"]["maxFrames"];
      }

      if (animationKey.contains("SHOOTING")) {
        ac.shooting.spriteSheetY = animationKey["SHOOTING"]["spriteSheetY"];
        ac.shooting.maxFrames = animationKey["SHOOTING"]["maxFrames"];
      }
    }
  }

  // Health
  if (def.contains("health")) {
    const auto& healthDef = def["health"];
    int maxHealth = healthDef.value("maxHealth", 1);
    level.registry.emplace<HealthComponent>(entity, maxHealth);
  }

  if (def.contains("attack")) {
    const auto& attackDef = def["attack"];
    const int px = position.x;
    const int py = position.y;
    const SDL_Rect collisionRect = {px + Constants::PLAYER_WIDTH, py, Constants::PLAYER_WIDTH,
                                    Constants::PLAYER_HEIGHT};
    int attackFrames = attackDef.value("attackFrames", 36);
    int attackHitDetectionFrame = attackDef.value("attackHitDetectionFrame", 24);
    int damage = attackDef.value("damage", 1);
    level.registry.emplace<AttackComponent>(entity, attackFrames, attackHitDetectionFrame, damage,
                                            collisionRect);
  }

  if (def.contains("shoot")) {
    const auto& shootDef = def["shoot"];
    int shootFrames = shootDef.value("shootingFrames", 64);
    int launchFrame = shootDef.value("launchFrame", 32);
    int damage = shootDef.value("damage", 1);

    entt::entity shooterEntity = entity;
    level.registry.emplace<ShootComponent>(entity, shootFrames, launchFrame, damage, shooterEntity);
  }

  if (def.contains("projectile")) {
    level.registry.emplace<ProjectileComponent>(entity);
  }

  // Gravity
  if (def.contains("gravity")) {
    level.registry.emplace<GravityComponent>(entity, GRAVITY_STATE::GROUNDED);
  }

  // Control (for player)
  if (def.contains("control")) {
    level.registry.emplace<ControlComponent>(entity, CONTROL_STATE::NORMAL);
  }

  // AI (for enemy)
  if (def.contains("ai")) {
    level.registry.emplace<AIComponent>(entity);
  }

  if (def.contains("collision")) {
    const auto& collision = def["collision"];
    SDL_Rect collisionRect = {position.x, position.y, collision.value("w", 0),
                              collision.value("h", 0)};
    COLLISION collisionType = collision.value("type", COLLISION::EMPTY);
    level.registry.emplace<CollisionComponent>(entity, collisionRect, collisionType);
  }

  if(def.contains("pushable")){
    const auto& pushable = def["pushable"];
    level.registry.emplace<PushableComponent>(entity);
  }

  if (def.contains("tile")) {
    auto tile = def["tile"];
    level.registry.emplace<TileComponent>(entity, tile, position.x / 128, position.y / 128);
  }

  // Player entity pointer
  if (def.value("type", "") == "player") {
    level.playerEntity = entity;
  }

  return entity;
}

entt::entity EntityCreator::createEntity(std::string const &templateName, Position position,
                                         SceneInfo &level) {
  auto tpl = findTemplateByType(templateName);
  if (!tpl.is_null()) {
    return createEntityFromTemplate(tpl, position, Velocity{0, 0}, level);
  }
  return entt::null;
}

entt::entity EntityCreator::createEntity(std::string const &templateName, Position position,
                                         Velocity velocity, SceneInfo &level) {
  auto tpl = findTemplateByType(templateName);
  if (!tpl.is_null()) {
    return createEntityFromTemplate(tpl, position, velocity, level);
  }
  return entt::null;
}

entt::entity EntityCreator::createEntityOnTilePosition(std::string const &templateName, Position position,
                                                       SceneInfo &level) {
  position.x = position.x * Constants::TILE_SIZE;
  position.y = position.y * Constants::TILE_SIZE;
  return createEntity(templateName, position, level);
}
