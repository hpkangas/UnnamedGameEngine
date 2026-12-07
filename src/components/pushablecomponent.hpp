#ifndef PUSHABLECOMPONENT_HPP
#define PUSHABLECOMPONENT_HPP
#include "../include/entt/entt.hpp"
#include <SDL2/SDL_rect.h>


struct PushableComponent {
    bool isPushed = false;
    bool canMove = true;
    entt::entity pushedBy = entt::null;
};

#endif 