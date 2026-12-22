#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_timer.h>
#include "nibbles_logic.h"

#define SPEED 10
#define WINDOW_SIZE 1000

/**
 * TODO: Collision detection
 * TODO: Length
 * TODO: Level changing
 */

// difficulty setting, default value
int difficulty = 10; 

void direction(SDL_Event* event, Nibbles* nibbles)
{
    // run cases for a specific keypress
    SDL_Log("Key %c was pressed.\n", event->key.keysym.sym);
    SDL_Keycode key_pressed = SDL_GetKeyFromScancode(event->key.keysym.scancode);
    switch (key_pressed) {
        case SDLK_w: // move up
            if (nibbles->curr_direction == SDLK_UNKNOWN) { // base case, we just started the game
                nibbles->curr_direction = SDLK_w;
                SDL_Log("Nibbles moved up. First move");
            }
            else if(nibbles->curr_direction == SDLK_s) {} // can't move in opposite direction, collides with self
            else {
                nibbles->curr_direction = SDLK_w;
                SDL_Log("Nibbles moved up");
            } break;
        case SDLK_s: // move down
            if (nibbles->curr_direction == SDLK_UNKNOWN) {
                nibbles->curr_direction = SDLK_s;
                SDL_Log("Nibbles moved down. First move");
            }
            else if(nibbles->curr_direction == SDLK_w) {}
            else {
                nibbles->curr_direction = SDLK_s;
                SDL_Log("Nibbles moved down");
            } break; 
        case SDLK_a: // move left
            if (nibbles->curr_direction == SDLK_UNKNOWN) {
                nibbles->curr_direction = SDLK_a;
                SDL_Log("Nibbles moved left. First move");
            }
            else if(nibbles->curr_direction == SDLK_d) {}
            else {
                nibbles->curr_direction = SDLK_a;
                SDL_Log("Nibbles moved left");
            } break; 
        case SDLK_d: // move right
            if (nibbles->curr_direction == SDLK_UNKNOWN) {
                nibbles->curr_direction = SDLK_d;
                SDL_Log("Nibbles moved right. First move");
            }
            else if(nibbles->curr_direction == SDLK_a) {}
            else {
                nibbles->curr_direction = SDLK_d;
                SDL_Log("Nibbles moved right");
            } break;
    }
}

void move_nibbles(Nibbles* rect)
{
    if (rect->curr_direction == SDLK_UNKNOWN) {} // wait for input from user
    else if (rect->curr_direction == SDLK_w) { // moving up
        rect->head.y -= SPEED;
    }
    else if (rect->curr_direction == SDLK_s) { // moving down
        rect->head.y += SPEED;
    }
    else if (rect->curr_direction == SDLK_a) { // moving left
        rect->head.x -= SPEED;
    }
    else { // last valid input is right SDLK_d
        rect->head.x += SPEED;
    }
}

// TODO: read if modules used in project should also be tested
void update_display(SDL_Renderer* rend, Nibbles* rect)
{
    // specify color of renderer with max opaque
    SDL_SetRenderDrawColor(rend, 0, 0, 0, SDL_ALPHA_OPAQUE);
      
    // clear window
    SDL_RenderClear(rend);

    // specify color of nibbles
    SDL_SetRenderDrawColor(rend, 255, 0, 0, SDL_ALPHA_OPAQUE);

    // fill the rect with a color
    SDL_RenderFillRect(rend, &rect->head);
    while (rect->tail != NULL) {
        SDL_RenderFillRect(rend, &rect->head); // FIXME
        rect = rect->tail;
    }

    // update renderer
    SDL_RenderPresent(rend);
}

void change_difficulty(int* new_difficulty)
{
    difficulty = *new_difficulty;
}

int curr_difficulty()
{
    return difficulty;
}

bool collision_detection(Nibbles* rect)
{
    if (rect->head.x > 1000 || rect->head.y > 1000 || rect->head.x < 0 || rect->head.y < 0) {
        return true;
    }
    else {
        return false;
    }
}