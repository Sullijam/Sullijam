#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_timer.h>
#include "nibbles_logic.h"

#define WINDOW_SIZE 1000
#define NIBBLES_SIZE 10
#define NIBBLES_LENGTH 3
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
  	 * TODO: Storing of scoreboard
  	 * TODO: Levels
  	 * TODO: migrate to SDL3
  	 * TODO: write tests for all files
  	 */


struct Nibbles *create_nibbles(int width, int offset)
{
  	struct Nibbles *new_segment = (struct Nibbles*)calloc(1, sizeof(struct Nibbles));
  	new_segment->head.h = width;
  	new_segment->head.w = width;
  	new_segment->head.y = (WINDOW_SIZE / 2);
  	new_segment->head.x = (WINDOW_SIZE / 2) + width * offset;
  	new_segment->prev = NULL;
	new_segment->next = NULL;
  	// Put current direction of nibbles to UNKNOWN
  	new_segment->curr_direction = SDLK_UNKNOWN;
  	return new_segment;
}

Nibbles* init_nibbles()
{
  	Nibbles *nibbles = create_nibbles(NIBBLES_SIZE, 0);
  	Nibbles *current_tail = nibbles;
  	for (int i = 1; i <= NIBBLES_LENGTH; i++) {
    	current_tail->next = create_nibbles(NIBBLES_SIZE, i);
		current_tail->next->prev = current_tail;
		current_tail = current_tail->next;
  	}
  	return nibbles;
}

void destroy_nibbles(Nibbles *nibbles)
{
  	if (nibbles->next == NULL) {
  	  	free(nibbles);
  	}
  	else {
  	  	Nibbles *next_nibbles = nibbles->next;
  	  	while (next_nibbles != NULL) {
  	    	free(nibbles);
  	    	nibbles = next_nibbles;
  	    	next_nibbles = next_nibbles->next;
  	  	}
  	}
}

int game_loop()
{
  	// returns zero on success else non-zero
  	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
    	printf("error initializing SDL: %s\n", SDL_GetError());
      	return 1;
  	}
  	SDL_Window* win = SDL_CreateWindow("GAME", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_SIZE, WINDOW_SIZE, 0);
  	// triggers the program that controls
  	// your graphics hardware and sets flags
  	Uint32 render_flags = SDL_RENDERER_ACCELERATED;
  	// creates a renderer to render nibbles
  	SDL_Renderer* rend = SDL_CreateRenderer(win, -1, render_flags);
	
  	Nibbles *nibbles = init_nibbles();
  	// render screen and nibbles
  	update_display(rend, nibbles);

  	// where user input is stored
  	SDL_Event input;
  	bool close = 0;
  	/// TODO: add a start screen
  	// animation loop
  	while (!close) {
    	// gameloop
    	while (SDL_PollEvent(&input)) { // handles all inputs then exits while loop
    	  	switch (input.type) {
    	    	case SDL_QUIT:
    	      		// quitting the game
    	      		close = 1;
    	      		break;
    	    	case SDL_KEYDOWN:
    	      		direction(&input, nibbles);
    	      		break;
    	  	}
    	}
    	// update after each tick
    	move_nibbles(nibbles); // move each square of nibbles FIXME
    	if (collision_detection(nibbles)) {
    	  	SDL_Log("Nibbles collided, GAME OVER");
    	  	close = 1;
    	}
    	else {
    	  	update_display(rend, nibbles);
    	  	/// FIXME: fix magic number
    	  	SDL_Delay(117-difficulty); 
    	}
  	}
  	destroy_nibbles(nibbles);
  	SDL_DestroyRenderer(rend);
  	SDL_DestroyWindow(win);
  	SDL_Quit();

  	return 0;
}