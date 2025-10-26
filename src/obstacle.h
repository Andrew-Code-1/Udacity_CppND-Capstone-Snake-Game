#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <random>
#include "SDL.h"
#include "controller.h"
#include "snake.h"
#include <fstream>
#include <memory>


class Obstacle {

  private:
  int grid_width;
  int grid_height;
  SDL_Point obstacle;
  std::random_device dev;
  std::mt19937 engine;
  std::uniform_int_distribution<int> random_w;
  std::uniform_int_distribution<int> random_h;

  

 public:
  //Constructor
  Obstacle(int grid_width, int grid_height);
  
  //1. Destructor
  ~Obstacle();

  //2. Copy constructor
  Obstacle(const Obstacle &source);

  //3. Copy assignment operator
  Obstacle& operator=(const Obstacle &source);

  //4. Move Constructor
  Obstacle(Obstacle &&source);

  //5. Move assignment operator
  Obstacle &operator=(Obstacle &&source);

  int x;
  int y;
  void CreateObstacle(Obstacle& obstacle, Snake snake);
  void PrintMessage();
  };

#endif