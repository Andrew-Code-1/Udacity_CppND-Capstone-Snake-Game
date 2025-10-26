#include "renderer.h"
#include <iostream>
#include <string>
#include <thread>
#include <mutex>

std::mutex mtx;

Renderer::Renderer(const std::size_t screen_width,
                   const std::size_t screen_height,
                   const std::size_t grid_width, const std::size_t grid_height)
    : screen_width(screen_width),
      screen_height(screen_height),
      grid_width(grid_width),
      grid_height(grid_height) {
  // Initialize SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cerr << "SDL could not initialize.\n";
    std::cerr << "SDL_Error: " << SDL_GetError() << "\n";
  }

  // Create Window
  sdl_window = SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_CENTERED,
                                SDL_WINDOWPOS_CENTERED, screen_width,
                                screen_height, SDL_WINDOW_SHOWN);

  if (nullptr == sdl_window) {
    std::cerr << "Window could not be created.\n";
    std::cerr << " SDL_Error: " << SDL_GetError() << "\n";
  }

  // Create renderer
  sdl_renderer = SDL_CreateRenderer(sdl_window, -1, SDL_RENDERER_ACCELERATED);
  if (nullptr == sdl_renderer) {
    std::cerr << "Renderer could not be created.\n";
    std::cerr << "SDL_Error: " << SDL_GetError() << "\n";
  }
}

Renderer::~Renderer() {
  SDL_DestroyWindow(sdl_window);
  SDL_Quit();
}

void Renderer::Render_Good_Food(SDL_Point const &food){
  std::lock_guard<std::mutex> lock(mtx);
  //std::thread::id thread_id = std::this_thread::get_id();
  SDL_Rect block;
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;
  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xCC, 0x00, 0xFF);
  block.x = food.x * block.w;
  block.y = food.y * block.h;
  SDL_RenderFillRect(sdl_renderer, &block);
  //std::cout << "Thread ID: " << thread_id << " for good food has run." << std::endl;
}

void Renderer::Render_Bonus_Food(SDL_Point const &bonus_add_food){
  SDL_Rect block;
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;
  SDL_SetRenderDrawColor(sdl_renderer, 0x66, 0xFF, 0x00, 0xFF);
  block.x = bonus_add_food.x * block.w;
  block.y = bonus_add_food.y * block.h;
  SDL_RenderFillRect(sdl_renderer, &block);
}

void Renderer::Render_Bad_Food(SDL_Point const &food_bad){
  std::lock_guard<std::mutex> lock(mtx);
  //std::thread::id thread_id = std::this_thread::get_id();
  SDL_Rect block;
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;
  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0x00, 0xFF, 0xFF);
  block.x = food_bad.x * block.w;
  block.y = food_bad.y * block.h;
  SDL_RenderFillRect(sdl_renderer, &block);
  //std::cout << "Thread ID: " << thread_id << " for bad food has run." << std::endl;
}

void Renderer::Render_Obstacle(Obstacle &obstacle){
  SDL_Rect block;
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;
  SDL_SetRenderDrawColor(sdl_renderer, 0x80, 0x80, 0x80, 0xFF);
  block.x = obstacle.x * block.w;
  block.y = obstacle.y * block.h;
  SDL_RenderFillRect(sdl_renderer, &block);
}

void Renderer::Render(Snake const snake, SDL_Point const &food, SDL_Point const &food_bad, Obstacle &obstacle, SDL_Point const &bonus_add_food) {
  SDL_Rect block;
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;

  // Clear screen
  SDL_SetRenderDrawColor(sdl_renderer, 0x1E, 0x1E, 0x1E, 0xFF);
  SDL_RenderClear(sdl_renderer);

  // Render food 
  std::thread thread1(&Renderer::Render_Good_Food, this, food);
  std::thread thread2(&Renderer::Render_Bad_Food, this, food_bad);

  thread1.join(); //thread 1
  thread2.join(); //thread 2

  Render_Bonus_Food(bonus_add_food);
  Render_Obstacle(obstacle);

  // Render snake's body
  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
  for (SDL_Point const &point : snake.body) {
    block.x = point.x * block.w;
    block.y = point.y * block.h;
    SDL_RenderFillRect(sdl_renderer, &block);
  }

  // Render snake's head
  block.x = static_cast<int>(snake.head_x) * block.w;
  block.y = static_cast<int>(snake.head_y) * block.h;
  if (snake.alive) {
    SDL_SetRenderDrawColor(sdl_renderer, 0x00, 0x7A, 0xCC, 0xFF);
  } else {
    SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0x00, 0x00, 0xFF);
  }
  
  SDL_RenderFillRect(sdl_renderer, &block);

  // Update Screen
  SDL_RenderPresent(sdl_renderer);
}

void Renderer::UpdateWindowTitle(int score, int fps) {
  std::string title{"Snake Score: " + std::to_string(score) + " FPS: " + std::to_string(fps)};
  SDL_SetWindowTitle(sdl_window, title.c_str());
}
