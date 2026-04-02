#include <SDL2/SDL.h>

#include <iostream>

namespace {
SDL_Window* window;
SDL_Renderer* renderer;
bool is_running = false;
}  // namespace

auto InitWindow() -> bool {
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
    std::cerr << "SDL Init Err" << '\n';
    return false;
  }
  window =
      SDL_CreateWindow(NULL, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       800, 600, SDL_WINDOW_BORDERLESS);
  if (window == NULL) {
    std::cerr << "Windows Create Err" << '\n';
    return false;
  }
  renderer = SDL_CreateRenderer(window, -1, 0);
  if (renderer == NULL) {
    std::cerr << "Renderer Create Err" << '\n';
    return false;
  }
  return true;
}

auto SetUp() -> void {}

auto UpDate() -> void {}

auto Render() -> void {
  SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
  SDL_RenderClear(renderer);
  SDL_RenderPresent(renderer);
}

auto ProcessInput() -> void {
  SDL_Event event;
  SDL_PollEvent(&event);
  switch (event.type) {
    case SDL_QUIT:
      is_running = false;
      break;
    case SDL_KEYDOWN:
      if (event.key.keysym.sym == SDLK_ESCAPE) {
        is_running = false;
      }
      break;
  }
}

auto main(int argc, char* argv[]) -> int {
  is_running = InitWindow();
  SetUp();
  while (is_running) {
    ProcessInput();
    UpDate();
    Render();
  }
  return 0;
}