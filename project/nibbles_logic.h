#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>

#ifndef _NIBBLES_
#define _NIBBLES_

typedef struct Nibbles
{
    SDL_Rect head;
    int curr_direction;
    struct Nibbles* prev;
    struct Nibbles* next;
} Nibbles;
#endif

extern int difficulty;
extern int length_of_nibbles;

/// @brief Handles movement logic for nibbles
/// @param event input event, represents a keypress
/// @param nibbles the head of nibbles as a Nibbles struct
void direction(SDL_Event* event, Nibbles* nibbles);

/// @brief updates the display between frames
/// @param rend the SDL renderer used to render onto the screen
/// @param rect the head of nibbles
void update_display(SDL_Renderer* rend, Nibbles* rect);

/// @brief moves nibbles, called each tick
/// @param rect nibbles
void move_nibbles(Nibbles* rect);

/// @brief shows current difficulty
/// @return difficulty as integer
int curr_difficulty();

/// @brief changes the difficulty
/// @param new_difficulty the new difficulty
void change_difficulty(int* new_difficulty);

/// @brief detects if nibbles head collides with something
/// @param rect nibbles as struct Nibbles
/// @return true if collision occurs, else false
bool collision_detection(Nibbles* rect);

/// @brief sets nibbles current direction to SDLK_UNKONWN
/// @param nibbles nibbles as struct Nibbles
void set_unknown_direction(Nibbles* nibbles);

/// @brief gets the last node in nibbles
/// @param nibbles nibbles to search
/// @return last node
Nibbles* get_last_node(Nibbles *nibbles);

/// @brief updates position of the tail
/// @param nibbles nibbles to update
void update_tail(Nibbles* nibbles);