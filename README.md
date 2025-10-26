# CPPND: Capstone Snake Game Example

This is a starter repo for the Capstone project in the [Udacity C++ Nanodegree Program](https://www.udacity.com/course/c-plus-plus-nanodegree--nd213). The code for this repo was inspired by [this](https://codereview.stackexchange.com/questions/212296/snake-game-in-c-with-sdl) excellent StackOverflow post and set of responses.

<img src="snake_game.gif"/>

The Capstone Project gives you a chance to integrate what you've learned throughout this program. This project will become an important part of your portfolio to share with current and future colleagues and employers.

In this project, you can build your own C++ application or extend this Snake game, following the principles you have learned throughout this Nanodegree Program. This project will demonstrate that you can independently create applications using a wide range of C++ features.

## Dependencies for Running Locally
* cmake >= 3.7
  * All OSes: [click here for installation instructions](https://cmake.org/install/)
* make >= 4.1 (Linux, Mac), 3.81 (Windows)
  * Linux: make is installed by default on most Linux distros
  * Mac: [install Xcode command line tools to get make](https://developer.apple.com/xcode/features/)
  * Windows: [Click here for installation instructions](http://gnuwin32.sourceforge.net/packages/make.htm)
* SDL2 >= 2.0
  * All installation instructions can be found [here](https://wiki.libsdl.org/Installation)
  >Note that for Linux, an `apt` or `apt-get` installation is preferred to building from source. 
* gcc/g++ >= 5.4
  * Linux: gcc / g++ is installed by default on most Linux distros
  * Mac: same deal as make - [install Xcode command line tools](https://developer.apple.com/xcode/features/)
  * Windows: recommend using [MinGW](http://www.mingw.org/)

## Basic Build Instructions

1. Clone this repo.
2. Make a build directory in the top level directory: `mkdir build && cd build`
3. Compile: `cmake .. && make`
4. Run it: `./SnakeGame`.


## CC Attribution-ShareAlike 4.0 International


Shield: [![CC BY-SA 4.0][cc-by-sa-shield]][cc-by-sa]

This work is licensed under a
[Creative Commons Attribution-ShareAlike 4.0 International License][cc-by-sa].

[![CC BY-SA 4.0][cc-by-sa-image]][cc-by-sa]

[cc-by-sa]: http://creativecommons.org/licenses/by-sa/4.0/
[cc-by-sa-image]: https://licensebuttons.net/l/by-sa/4.0/88x31.png
[cc-by-sa-shield]: https://img.shields.io/badge/License-CC%20BY--SA%204.0-lightgrey.svg

## Added Items for Project:

-Created a bad food item that reduces the size of the snake and subtracts from the player's score.
-Created a function for saving scores to a text file.
-Utilized multiple threads for food and bad food rendering, and used mutex to lock thread when accessing resources. Used std::lock_guard to ensure mutex is automatically unlocked when object goes out of scope.
-Concurrency implemented by having a thread that runs a bonus food timer and moves the bonus food item at certain intervals.
-Added Class for obstacle which includes function for creating obstacle. Added behavior that teleports snake to random location when snake hits obstacle. Class uses Rule of 5.
-Added unique pointer when obstacle is created, and pointer is used to call print function.


### 1. README

#### 1.1. A README with instructions is included in the project :heavy_check_mark:

  - README file completed.

#### 1.2. The README indicates the new features you added to the game. :heavy_check_mark:

  - Information in README file.

#### 1.3. The README includes information about each rubric point addressed. :heavy_check_mark:

  - Information in README file.

### 2. Compiling and Testing (All Rubric Points REQUIRED)

#### 2.1. The submission must compile and run without errors on the Udacity project workspace.:heavy_check_mark:
	
  - Completed.

### 3. Loops, Functions, I/O - meet at least 2 criteria

#### 3.1. The project demonstrates an understanding of C++ functions and control structures. :heavy_check_mark:

  -Function "Create_File" created for writing scores to text file. Function implements control structure (if statement) for writing content to file or returning error message if there is an error. [game.cpp, Lines 204 - 216]
  -Added function "PlaceFood_Bad" which adds food to the map which will reduce the snake size when eaten. [game.cpp, Lines 83 - 96] 
  -Method "CreateObstacle" created which creates an obstacle at a random location. [obstacle.cpp, Lines 79 - 91]
  -Function "PrintMessage" created which prints message when called when new obstacle is created. [obstacle.cpp, Lines 74 - 76]

#### 3.2. The project reads data from a file and process the data, or the program writes data to a file. :heavy_check_mark:

  - Function "Create_File" created which writes scores for completed games to text file (text file "Scores.txt" which is stored in the build folder). [game.cpp, Lines 204 - 216]

#### 3.3. The project accepts user input and processes the input. 

#### 3.4. The project uses data structures and immutable variables.

### 4. Object Oriented Programming - meet at least 3 criteria

#### 4.1. One or more classes are added to the project with appropriate access specifiers for class members. :heavy_check_mark:
   
  -Obstacle class created for obstacle object which teleports snake to random location when crossed. Public and private members created as part of class, and class implements various methods (including methods for the Rule of 5, creating an obstacle, and function for printing a message when an obstacle is created). [obstacle.h, obstacle.cpp]

#### 4.2. Class constructors utilize member initialization lists. :heavy_check_mark:

  -Member initialization list utilized for obstacle class constructor. [obstacle.cpp, Lines 7 - 12]

#### 4.3. Classes abstract implementation details from their interfaces :heavy_check_mark:

  -Obstacle class abstracts obstacle creation at random location with CreateObstacle method, and comment utilized for function for additional context. [obstacle.cpp, Lines 79 - 91]

#### 4.4. Overloaded functions allow the same function to operate on different parameters.

#### 4.5. Classes follow an appropriate inheritance hierarchy with virtual and override functions.

#### 4.6. Templates generalize functions or classes in the project.

### 5. Memory Management - meet at least 3 criteria

#### 5.1. The project makes use of references in function declarations. :heavy_check_mark:

  -Function "Create_File" has two variables that are passed by reference (filename and content). [game.cpp, Line 204]
  -Method "CreateObstacle" passes the object variable obstacle by reference. [obstacle.cpp, Line 79]

#### 5.2. The project uses destructors appropriately.

#### 5.3. The project uses scope / Resource Acquisition Is Initialization (RAII) where appropriate. :heavy_check_mark:

  -Object scope is utilized for automatic destruction, and message is printed to confirm when destructor is used. [obstacle.cpp, Lines 15 - 17]

#### 5.4. The project follows the Rule of 5. :heavy_check_mark:
  
  -Obstacle class implements the Rule of 5 by having a destructor, copy constructor, copy assignment operator, move constructor, and move assignment operator. [obstacle.cpp, Lines 14 - 68]

#### 5.5. The project uses move semantics to move data instead of copying it, where possible.

#### 5.6. The project uses smart pointers instead of raw pointers. :heavy_check_mark:

  -CreateObstacle method makes use of a smart pointer (unique_ptr) which provides exclusive ownership to allocated object, and is utilized to call the PrintMessage function. [obstacle.cpp, Lines 80 - 87]

### 6. Concurrency

#### 6.1. The project uses multithreading :heavy_check_mark:

  -Multiple threads are used for rendering food on the map; one thread is used for rendering good food, and one thread is used for rendering bad food. To ensure threads have completed, join() is used for each thread. [renderer.cpp, Lines 101 - 105]
  -Added thread for running a bonus food timer which runs timer on thread and moves bonus food to random location at defined intervals. [game.cpp, Lines 114 - 136 and Lines 185 - 191]

#### 6.2. A promise and future is used in the project.

#### 6.3. A mutex or lock is used in the project. :heavy_check_mark:

  -lock_guard is utilized for the "Render_Good_Food" and "Render_Bad_Food" threads (along with mutexes) to ensure that the mutex is automatically locked and then unlocked when the object goes out of scope. [renderer.cpp, Lines 46 and 59]
  -Mutex is created and unique_lock is used for thread running the bonus food timer so only this thread can modify the shared data when running. [game.cpp, Lines 114 - 136]

#### 6.4. A condition variable is used in the project. :heavy_check_mark:

  -Condition variable used when running bonus food timer to wait for short interval (to save CPU resources and improve performance). [game.cpp, Line 134]