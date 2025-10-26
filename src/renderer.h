#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include "SDL.h"
#include "snake.h"
#include <thread>
#include <mutex>
#include "obstacle.h"

class Renderer {
 public:
  Renderer(const std::size_t screen_width, const std::size_t screen_height,
           const std::size_t grid_width, const std::size_t grid_height);
  ~Renderer();

  void Render(Snake const snake, SDL_Point const &food, SDL_Point const &food_bad, Obstacle &obstacle, SDL_Point const &bonus_add_food);
  void Render_Good_Food(SDL_Point const &food);
  void Render_Bonus_Food(SDL_Point const &bonus_add_food);
  void Render_Bad_Food(SDL_Point const &food_bad);
  void Render_Obstacle(Obstacle &obstacle);
  void Render_Follower_Snake(Snake const snake);
  void UpdateWindowTitle(int score, int fps);

 private:
  SDL_Window *sdl_window;
  SDL_Renderer *sdl_renderer;

  const std::size_t screen_width;
  const std::size_t screen_height;
  const std::size_t grid_width;
  const std::size_t grid_height;
};

#endif