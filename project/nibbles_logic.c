#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_timer.h>
#include "nibbles.h"
#include "nibbles_logic.h"


/**
 * TODO: Collision detection
 * TODO: Length
 * TODO: Level changing
 * TODO: Spawn numbers to eat
 */

// difficulty setting, default value
int difficulty = 10; 

void direction(SDL_Event* event, Nibbles* nibbles)
{
    // run cases for a specific keypress
    SDL_Keycode key_pressed = SDL_GetKeyFromScancode(event->key.keysym.scancode);
    SDL_Log("Key pressed was %d", key_pressed);
    switch (key_pressed) {
        case SDLK_w: // move up
            if (nibbles->curr_direction == SDLK_UNKNOWN) { // base case, we just started the game
                nibbles->curr_direction = SDLK_w;
            }
            else if(nibbles->curr_direction == SDLK_s) {} // can't move in opposite direction, collides with self
            else {
                nibbles->curr_direction = SDLK_w;
            } break;
        case SDLK_s: // move down
            if (nibbles->curr_direction == SDLK_UNKNOWN) {
                nibbles->curr_direction = SDLK_s;
            }
            else if(nibbles->curr_direction == SDLK_w) {}
            else {
                nibbles->curr_direction = SDLK_s;
            } break; 
        case SDLK_a: // move left
            if (nibbles->curr_direction == SDLK_UNKNOWN) {
                nibbles->curr_direction = SDLK_a;
            }
            else if(nibbles->curr_direction == SDLK_d) {}
            else {
                nibbles->curr_direction = SDLK_a;
            } break; 
        case SDLK_d: // move right
            if (nibbles->curr_direction == SDLK_UNKNOWN) {
                nibbles->curr_direction = SDLK_d;
            }
            else if(nibbles->curr_direction == SDLK_a) {}
            else {
                nibbles->curr_direction = SDLK_d;
            } break;
    }
}

void move_nibbles(Nibbles* rect)
{
    if (rect->curr_direction == SDLK_UNKNOWN) {} // wait for input from user
    else {
        update_tail(rect);
        if (rect->curr_direction == SDLK_w) { // moving up
            rect->head.y -= SPEED;
        }
        else if (rect->curr_direction == SDLK_s) { // moving down
            rect->head.y += SPEED;
        }
        else if (rect->curr_direction == SDLK_a) { // moving left
            rect->head.x -= SPEED;
        }
        else if (rect->curr_direction == SDLK_d) { // moving right
            rect->head.x += SPEED;
        }
        else {SDL_Log("Unknown direction. curr_direction is %d.\n", rect->curr_direction);}
    }
}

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
    while (rect->next != NULL) {
        rect = rect->next;
        SDL_RenderFillRect(rend, &rect->head);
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
    // Zero represents the edges of the window and WINDOW_SIZE represents the other edges of the window
    if (rect->head.x > WINDOW_SIZE || rect->head.y > WINDOW_SIZE || rect->head.x < 0 || rect->head.y < 0) {
        return true;
    }
    else {
        return false;
    }
}

void set_unknown_direction(Nibbles* nibbles)
{
    nibbles->curr_direction = SDLK_UNKNOWN;
}

Nibbles* get_last_node(Nibbles *nibbles)
{
    Nibbles *last_node = nibbles;
    int counter = 0;
    while(last_node->next != NULL)
    {
        counter++;
        last_node = last_node->next;
    }
    return last_node;
}

void update_tail(Nibbles* nibbles)
{
    Nibbles *last_node = get_last_node(nibbles);
    while(last_node->prev != NULL)
    {
        last_node->head.x = last_node->prev->head.x;
        last_node->head.y = last_node->prev->head.y;
        last_node = last_node->prev;
    }
}