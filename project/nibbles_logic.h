#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>

/// @brief Handles movement logic for nibbles
/// @param event input event, represents a keypress
/// @param curr_direction the current direction for nibbles
/// @param nibbles the head of nibbles
void direction(SDL_Event* event, int* curr_direction, SDL_Rect* nibbles);

/// @brief updates the display between frames
/// @param rend the SDL renderer used to render onto the screen
/// @param rect the head of nibbles (TODO: must take care of rest of body)
void update_display(SDL_Renderer* rend, SDL_Rect* rect);