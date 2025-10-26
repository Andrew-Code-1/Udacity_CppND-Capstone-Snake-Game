#include "obstacle.h"
#include <iostream>
#include "SDL.h"
#include "snake.h"

//Constructor
Obstacle::Obstacle(int grid_width, int grid_height)
  : grid_width(grid_width),
    grid_height(grid_height),
    x(grid_width/2),
    y(grid_height/2)
    {}

//1. Destructor
Obstacle::~Obstacle(){
    std::cout << "Destructor called (RAII successfully used)." << std::endl;
  }

//2. Copy constructor
Obstacle::Obstacle(const Obstacle &source)
    {
      grid_width = source.grid_width;
      grid_height = source.grid_height;
      x = source.x;
      y = source.y;
      std::cout << "Copy constructor called." << std::endl;
    }

//3. Copy assignment operator
Obstacle &Obstacle::operator=(const Obstacle &source){
  if(this == &source){
    return *this;}
  grid_width = source.grid_width;
  grid_height = source.grid_height;
  x = source.x;
  y = source.y;
  std::cout << "Copy assignment operator called." << std::endl;
  return *this;
  }

//4. Move Constructor
Obstacle::Obstacle(Obstacle &&source){
  grid_width = source.grid_width;
  grid_height = source.grid_height;
  x = source.x;
  y = source.y;

  source.grid_width = 0;
  source.grid_height = 0;
  source.x = 0;
  source.y = 0;

  std::cout << "Move constructor called." << std::endl;
}

//5. Move assignment operator
Obstacle &Obstacle::operator=(Obstacle &&source){
  if(this == &source){
    return *this;}
  grid_width = source.grid_width;
  grid_height = source.grid_height;
  x = source.x;
  y = source.y;

  source.grid_width = 0;
  source.grid_height = 0;
  source.x = 0;
  source.y = 0;

  std::cout << "Move assignment operator called." << std::endl;
  return *this;
}

void Obstacle::PrintMessage(){
  std::cout << "New obstacle created\n";
}

//Function for creating new obstacle in random location
void Obstacle::CreateObstacle(Obstacle& obstacle, Snake snake){  
  std::unique_ptr<Obstacle> ptr = std::make_unique<Obstacle>(obstacle.grid_width, obstacle.grid_height);
  while (true) {
    random_w = std::uniform_int_distribution<>(0, static_cast<int>(grid_width - 1));
    random_h = std::uniform_int_distribution<>(0, static_cast<int>(grid_height - 1));
    if (!snake.SnakeCell(x, y)) {
      obstacle.x = random_w(engine);
      obstacle.y = random_h(engine);
      ptr->PrintMessage();
      return;
    }
  }
}