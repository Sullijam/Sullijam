#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_timer.h>
#include "nibbles_logic.h"

/**
 * TODO: Movement
 * TODO: Collision detection
 * TODO: Length
 * TODO: Level changing
 * TODO: Current difficulty
 * TODO: handle input
 */

void direction(SDL_Event* event, int* curr_direction, SDL_Rect* nibbles)
{
    // run cases for a specific keypress
    SDL_Log("Key %c was pressed.\n", event->key.keysym.sym);
    SDL_Keycode key_pressed = SDL_GetKeyFromScancode(event->key.keysym.scancode);
    switch (key_pressed) {
        case SDLK_w: // move up
            if (*curr_direction == SDLK_UNKNOWN) { // base case, we just started the game
                *curr_direction = SDLK_w;
                nibbles->y -= 10;
                SDL_Log("Nibbles moved up. First move");
            }
            else if(*curr_direction == SDLK_s) {} // can't move in opposite direction, collides with self
            else {
                *curr_direction = SDLK_w;
                nibbles->y -= 10;
                SDL_Log("Nibbles moved up");
            } break;
        case SDLK_s: // move down
            if (*curr_direction == SDLK_UNKNOWN) {
                *curr_direction = SDLK_s;
                nibbles->y += 10;
                SDL_Log("Nibbles moved down. First move");
            }
            else if(*curr_direction == SDLK_w) {}
            else {
                *curr_direction = SDLK_s;
                nibbles->y += 10;
                SDL_Log("Nibbles moved down");
            } break; 
        case SDLK_a: // move left
            if (*curr_direction == SDLK_UNKNOWN) {
                *curr_direction = SDLK_a;
                nibbles->x -= 50;
                SDL_Log("Nibbles moved left. First move");
            }
            else if(*curr_direction == SDLK_d) {}
            else {
                *curr_direction = SDLK_a;
                nibbles->x -= 50;
                SDL_Log("Nibbles moved left");
            } break; 
        case SDLK_d: // move right
            if (*curr_direction == SDLK_UNKNOWN) {
                *curr_direction = SDLK_d;
                nibbles->x += 50;
                SDL_Log("Nibbles moved right. First move");
            }
            else if(*curr_direction == SDLK_a) {}
            else {
                *curr_direction = SDLK_d;
                nibbles->x += 50;
                SDL_Log("Nibbles moved right");
            } break;
    }
    return;
}


void update_display(SDL_Renderer* rend, SDL_Rect* rect)
{
    // specify color of renderer with max opaque
    SDL_SetRenderDrawColor(rend, 0, 0, 0, SDL_ALPHA_OPAQUE);
      
    // clear window
    SDL_RenderClear(rend);

    // specify color of renderer with max opaque
    SDL_SetRenderDrawColor(rend, 255, 0, 0, SDL_ALPHA_OPAQUE);

    // fill the rect with a color
    SDL_RenderFillRect(rend, &rect);

    // update renderer
    SDL_RenderPresent(rend);
}

int update_score()
{
    return 1;
}

int show_score()
{
    return 1;
}