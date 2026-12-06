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
 */

void direction(SDL_Event* event) {
    // run cases for a specific keypress
    SDL_Log("Key %c was pressed.\n", event->key.keysym.scancode);
    SDL_Keycode key_pressed = SDL_GetKeyFromScancode(event->key.keysym.scancode);
    switch (key_pressed) {
        case SDLK_UP:
            // move up
        case SDLK_DOWN:
            // move down
        case SDLK_LEFT:
            // move left
        case SDLK_RIGHT:
            // move right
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