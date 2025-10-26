#include "game.h"
#include <iostream>
#include "SDL.h"
#include "obstacle.h"
#include <fstream> //For reading and writing files
#include <chrono>
#include <thread>
#include <ctime>

std::mutex mutex;
std::condition_variable condition_var;
bool already_appeared = false;
bool is_bonus_food_active = false;

Game::Game(std::size_t grid_width, std::size_t grid_height)
    : snake(grid_width, grid_height),
      obstacle_obj(grid_width, grid_height),
      engine(dev()),
      random_w(0, static_cast<int>(grid_width - 1)),
      random_h(0, static_cast<int>(grid_height - 1)) {
  PlaceFood();
  PlaceFood_Bad(); //Added line
  PlaceBonusFood();
}


void Game::Run(Controller const &controller, Renderer &renderer,
               std::size_t target_frame_duration) {
  Uint32 title_timestamp = SDL_GetTicks();
  Uint32 frame_start;
  Uint32 frame_end;
  Uint32 frame_duration;
  int frame_count = 0;
  bool running = true;
  while (running) {
    frame_start = SDL_GetTicks();

    // Input, Update, Render - the main game loop.
    controller.HandleInput(running, snake);
    Update();
    renderer.Render_Good_Food(food);
    renderer.Render(snake, food, food_bad, obstacle_obj, bonus_add_food);

    frame_end = SDL_GetTicks();

    // Keep track of how long each loop through the input/update/render cycle
    // takes.
    frame_count++;
    frame_duration = frame_end - frame_start;

    // After every second, update the window title.
    if (frame_end - title_timestamp >= 1000) {
      renderer.UpdateWindowTitle(score, frame_count);
      frame_count = 0;
      title_timestamp = frame_end;
    }

    // If the time for this frame is too small (i.e. frame_duration is
    // smaller than the target ms_per_frame), delay the loop to
    // achieve the correct frame rate.
    if (frame_duration < target_frame_duration) {
      SDL_Delay(target_frame_duration - frame_duration);
    }

  }
}

void Game::PlaceFood() {
  int x, y;
  while (true) {
    x = random_w(engine);
    y = random_h(engine);
    // Check that the location is not occupied by a snake item before placing
    // food.
    if (!snake.SnakeCell(x, y)) {
      food.x = x;
      food.y = y;
      return;
    }
  }
}

void Game::PlaceFood_Bad() {   //Added
  int x, y;
  while (true) {
    x = random_w(engine);
    y = random_h(engine);
    // Check that the location is not occupied by a snake item before placing
    // food.
    if (!snake.SnakeCell(x, y)) {
      food_bad.x = x;
      food_bad.y = y;
      return;
    }
  }
}

void Game::PlaceBonusFood(){
  int x, y;
  while (true) {
    x = random_w(engine);
    y = random_h(engine);
    // Check that the location is not occupied by a snake item before placing
    // food.
    if (!snake.SnakeCell(x, y)) {
      bonus_add_food.x = x;
      bonus_add_food.y = y;
      return;
    }
  }
}


void Game::BonusFoodTimer()
{
  const int bonusSeconds = 5;
  auto startTime = std::chrono::high_resolution_clock::now();
  std::unique_lock<std::mutex> lock(mutex);
  while (true)
  { 
    lock.unlock();
    auto current_Time = std::chrono::high_resolution_clock::now();
    auto elapsed_Seconds_t = std::chrono::duration_cast<std::chrono::seconds>(current_Time - startTime);
    int elapsed_Seconds = static_cast<int>(elapsed_Seconds_t.count());
    if (elapsed_Seconds >= bonusSeconds)
    {
      // Bonus food time is up
      PlaceBonusFood();
      is_bonus_food_active = false;
      break;
    }
    lock.lock();
    // Wait for a short interval or until the condition_variable is notified
    condition_var.wait_for(lock, std::chrono::milliseconds(800));
  }
}


void Game::Update() {
  if (!snake.alive) return;

  snake.Update();

  int new_x = static_cast<int>(snake.head_x);
  int new_y = static_cast<int>(snake.head_y);
  if (!already_appeared){
  is_bonus_food_active = false;
  }

  // Check if there's food over here
  if (food.x == new_x && food.y == new_y) {
    score++;
    PlaceFood();
    PlaceFood_Bad();
    obstacle_obj.CreateObstacle(obstacle_obj, snake);
    // Grow snake and increase speed.
    snake.GrowBody();
    snake.speed += 0.02;
  }
  // Check if there's bonus food over here
  if (bonus_add_food.x == new_x && bonus_add_food.y == new_y) {
    score++;
    score++;
    PlaceFood();
    PlaceFood_Bad();
    PlaceBonusFood();
    obstacle_obj.CreateObstacle(obstacle_obj, snake);
    // Grow snake and increase speed.
    snake.GrowBody();
    snake.speed += 0.04;
  }
   // Check if there's bad food over here
  if (food_bad.x == new_x && food_bad.y == new_y) {
    score--;
    PlaceFood_Bad();
    // Reduce snake size.
    if (!snake.body.empty()){
      snake.body.erase(snake.body.begin());
    } else {
      std::cout << "Minimum snake size reached\n";
    }
    //snake.body.erase(snake.body.begin());
  }

  if (!is_bonus_food_active)
    { // Check if bonus food is already active
      is_bonus_food_active = true;
      std::thread bonusFoodThread(&Game::BonusFoodTimer, this);
      bonusFoodThread.detach();
      already_appeared = true;
    }

  // Check if there's an obstacle over here
  if (obstacle_obj.x == new_x && obstacle_obj.y == new_y) {
  // Teleport snake to random location.
  int x, y;
  x = random_w(engine);
  y = random_h(engine);
  snake.head_x = x;
  snake.head_y = y;
  }
}

bool Game::Create_File(const std::string& filename, const std::string& content){
  std::fstream file;
  file.open(filename, std::ios::out | std::ios::app);
  if (file.is_open()){
    file << content << std::endl;
    file.close();
    std::cout << "Scores saved to file: " << filename << "\n";
    return true;
  } else {
    std::cerr << "Error saving to file: " << filename << "\n";
    return false;
  }
}

int Game::GetScore() const { return score; }
int Game::GetSize() const { return snake.size; }