#ifndef GAME_H
#define GAME_H

#include <random>
#include "SDL.h"
#include "controller.h"
#include "renderer.h"
#include "snake.h"
#include "obstacle.h"
#include <fstream>
#include <thread>
#include <vector>
#include <condition_variable>

class Game {
 public:
  Game(std::size_t grid_width, std::size_t grid_height);
  void Run(Controller const &controller, Renderer &renderer,
           std::size_t target_frame_duration);
  bool Create_File(const std::string& filename, const std::string& content);
  void Save_Score(const std::string& filename, const std::string& content);
  int GetScore() const;
  int GetSize() const;
  bool is_bonus_food_active;

 private:
  Snake snake;
  Obstacle obstacle_obj;
  std::vector<SDL_Point> food_bad_vector;
  SDL_Point food;
  SDL_Point food_bad; //Added line
  SDL_Point obstacle;
  SDL_Point bonus_add_food;
  //std::mutex _mutex;
  

  std::random_device dev;
  std::mt19937 engine;
  std::uniform_int_distribution<int> random_w;
  std::uniform_int_distribution<int> random_h;

  int score{0};

  void PlaceFood();
  void PlaceFood_Bad(); //Added line
  void PlaceBonusFood();
  void BonusFoodTimer();
  void Update();
};

#endif