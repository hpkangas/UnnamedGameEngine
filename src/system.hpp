#include "SDL2/SDL_render.h"
#include "SDL2/SDL_ttf.h"
#include "SDL2/SDL_video.h"

class System {
public:
  inline static SDL_Window *window = nullptr;
  inline static SDL_Renderer *renderer = nullptr;
  inline static TTF_Font *gFont = nullptr;

  inline static bool isRunning = false;

  void init(const char *title, const int xpos, const int ypos, const int width, const int height,
            const bool fullscreen) const;

  void clean() const;
  bool running() const;
};
