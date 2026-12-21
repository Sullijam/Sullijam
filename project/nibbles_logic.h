#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>

typedef struct Nibbles
{
    SDL_Rect head;
    struct Nibbles* tail;
} Nibbles;

extern int difficulty;
extern int length_of_nibbles;

/// @brief Handles movement logic for nibbles
/// @param event input event, represents a keypress
/// @param curr_direction the current direction for nibbles
/// @param nibbles the head of nibbles as a Nibbles struct
void direction(SDL_Event* event, int* curr_direction, Nibbles* nibbles);

/// @brief updates the display between frames
/// @param rend the SDL renderer used to render onto the screen
/// @param rect the head of nibbles (TODO: must take care of rest of body)
void update_display(SDL_Renderer* rend, Nibbles* rect);

/// @brief moves nibbles, called each tick
/// @param rect nibbles
/// @param curr_direction the current direction nibbles is moving
void move_nibbles(Nibbles* rect, int* curr_direction);

/// @brief shows current difficulty
/// @return difficulty as integer
int curr_difficulty();

/// @brief changes the difficulty
/// @param new_difficulty the new difficulty
void change_difficulty(int* new_difficulty);

/// @brief detects collisions
/// @param rect nibbles as struct Nibbles
/// @return true if collision occurs, else false
bool collision_detection(Nibbles* rect);

/// @brief mallocs a square for nibbles
struct Nibbles *create_nibbles(int width, int height);