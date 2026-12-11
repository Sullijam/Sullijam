#include <stdio.h>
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
 * TODO: Use SDL for keypress
 * TODO: handle input
 */

void direction(SDL_Event* event, int* curr_direction) {
    // run cases for a specific keypress
    SDL_Log("Key %c was pressed.\n", event->key.keysym.scancode);
    SDL_Keycode key_pressed = SDL_GetKeyFromScancode(event->key.keysym.scancode);
    switch (key_pressed) {
        case SDLK_UP: // move up
            if (&curr_direction == NULL) { // base case, we just started the game
                *curr_direction = SDLK_UP;
            }
            else if(&curr_direction == SDLK_DOWN) {} // cant move in opposite direction, collides with self
            else {
                *curr_direction = SDLK_UP;
            } break;
        case SDLK_DOWN: // move down
            if (&curr_direction == NULL) {
                *curr_direction = SDLK_DOWN;
            }
            else if(&curr_direction == SDLK_UP) {}
            else {
                *curr_direction = SDLK_DOWN;
            } break; 
        case SDLK_LEFT: // move left
            if (&curr_direction == NULL) {
                *curr_direction = SDLK_LEFT;
            }
            else if(&curr_direction == SDLK_RIGHT) {}
            else {
                *curr_direction = SDLK_LEFT;
            } break; 
        case SDLK_RIGHT: // move right
            if (&curr_direction == NULL) {
                *curr_direction = SDLK_RIGHT;
            }
            else if(&curr_direction == SDLK_LEFT) {}
            else {
                *curr_direction = SDLK_RIGHT;
            } break;
    }
    return;
}


bool update_display() {
    return false;
}

int update_score() {
    return 0;
}

int show_score() {
    return 0;
}