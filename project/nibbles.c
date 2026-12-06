#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_timer.h>
#include "nibbles_logic.h"

 /**
  * @game_specifications
  * Difficulty setting 1-100
  *     Defines speed of Nibbles
  * Different maps
  *     Changes after eating numbers 1-9
  * Score
  * Lives
  * Multiplayer compatability
  */

  /**
   * @software_TODO
   * Implement game logic
   *    Collision detection
   *    Position of Nibbles
   *        Increasing length of Nibbles
   *    Position of numbers
   *    Difficulty
   * Storing of scoreboard
   * Levels
   * TODO: game loop
   */

int main(int argc, char *argv[]) {
  // returns zero on success else non-zero
  // TODO: put window init to seperate function 
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
      printf("error initializing SDL: %s\n", SDL_GetError());
  }
  SDL_Window* win = SDL_CreateWindow("GAME", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1000, 1000, 0);
  while (1);

  SDL_Event input;
  // gameloop
  while (SDL_PollEvent(&input)) {
    switch (input.type) {
      case SDL_KEYDOWN:
        direction(&input);
    }
  }
  return 0;
}