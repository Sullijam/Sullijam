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
   * TODO: migrate to SDL3
   * TODO: write tests for all files
   */

int main(int argc, char *argv[])
{
  // returns zero on success else non-zero
  // TODO: put window init to separate function 
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
      printf("error initializing SDL: %s\n", SDL_GetError());
  }
  SDL_Window* win = SDL_CreateWindow("GAME", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1000, 1000, 0);
  // triggers the program that controls
  // your graphics hardware and sets flags
  Uint32 render_flags = SDL_RENDERER_ACCELERATED;
  // creates a renderer to render our images
  SDL_Renderer* rend = SDL_CreateRenderer(win, -1, render_flags);
  
  // stores position and size of image
  SDL_Rect rect;

  // adjust height and width of our image box.
  rect.w = 20;
  rect.h = 20;

  // sets initial x-position of object
  rect.x = (1000 - rect.w) / 2;

  // sets initial y-position of object
  rect.y = (1000 - rect.h) / 2;

  // colors in Uint8
  Uint8 red = 255;
  Uint8 green = 255;
  Uint8 blue = 255;

  // specify color of renderer with max opaque
  SDL_SetRenderDrawColor(rend, 0, 0, 0, SDL_ALPHA_OPAQUE);
  
  // clear window
  SDL_RenderClear(rend);

  // specify color of rectangle
  SDL_SetRenderDrawColor(rend, red, 0, 0, SDL_ALPHA_OPAQUE);

  // fill the rect with a color
  SDL_RenderFillRect(rend, &rect);

  // update renderer
  SDL_RenderPresent(rend);

  SDL_Event input;
  int curr_direction = SDLK_UNKNOWN;
  int close = 0;

  // animation loop
  while (!close) {
    // gameloop
    while (SDL_PollEvent(&input)) {
      switch (input.type) {
        case SDL_QUIT:
          // quitting the game
          close = 1;
          break;
        case SDL_KEYDOWN:
          direction(&input, &curr_direction, &rect);
          break;
      }
      // specify color of renderer with max opaque
      SDL_SetRenderDrawColor(rend, 0, 0, 0, SDL_ALPHA_OPAQUE);
      
      // clear window
      SDL_RenderClear(rend);

      // specify color of renderer with max opaque
      SDL_SetRenderDrawColor(rend, red, 0, 0, SDL_ALPHA_OPAQUE);

      // fill the rect with a color
      SDL_RenderFillRect(rend, &rect);
      // update renderer
      SDL_RenderPresent(rend);
      // TODO: erase rectangles after moving
    }
  }

  // destroy renderer
  SDL_DestroyRenderer(rend);

  // destroy window
  SDL_DestroyWindow(win);
    
  // close SDL
  SDL_Quit();

  return 0;
}