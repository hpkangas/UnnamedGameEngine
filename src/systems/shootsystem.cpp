#include "shootsystem.hpp"
#include "../components/projectilecomponent.hpp"
#include "../scene/entitycreator.hpp"
#include <cstdlib>

void ShootSystem::update() {
  auto &reg = currentLevel->registry;
  auto view = reg.view<ShootComponent, PositionComponent, VelocityComponent>();

  for (auto entity : view) {
    ShootComponent &sc = view.get<ShootComponent>(entity);
    if (sc.shooting) {
      PositionComponent const &pc = view.get<PositionComponent>(entity);
      VelocityComponent const &vc = view.get<VelocityComponent>(entity);

      updateShootComponents(sc, pc, vc);
      if (sc.currentShootingFrame == sc.launchFrame) {
        createProjectile(sc, pc);
      }
    }
  }
}

void ShootSystem::updateShootComponents(ShootComponent &shootComponent,
                                        PositionComponent const &positionComponent,
                                        VelocityComponent const &velocityComponent) const {

  // TODO data from json
  // what determines projectile data: shooter or projectile?
  if (positionComponent.facingRight) {
    shootComponent.launchPosition = {positionComponent.position.x + 61,
                                     positionComponent.position.y + 57};
  } else {
    shootComponent.launchPosition = {positionComponent.position.x,
                                     positionComponent.position.y + 57};
  }
}

void ShootSystem::createProjectile(ShootComponent const &shootComponent,
                                   PositionComponent const &positionComponent) const {
  auto projectileEntity =
      EntityCreator::createEntity("arrow", shootComponent.launchPosition, *currentLevel);
  auto &projectileComponent = currentLevel->registry.get<ProjectileComponent>(projectileEntity);
  projectileComponent.shooterEntity = shootComponent.shooterEntity;
  projectileComponent.damage = shootComponent.damage;

  auto &projectilePositionComponent =
      currentLevel->registry.get<PositionComponent>(projectileEntity);
  bool turn = projectilePositionComponent.facingRight != positionComponent.facingRight;

  if (turn) {
    projectilePositionComponent.facingRight = positionComponent.facingRight;
    auto &projectileVelocityComponent =
        currentLevel->registry.get<VelocityComponent>(projectileEntity);
    projectileVelocityComponent.velocity.x = projectileVelocityComponent.velocity.x * -1;
  }
}
