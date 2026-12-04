#include <stdio.h>
#include <stdbool.h>
#include "nibbles_logic.h"

/**
 * TODO: Movement
 * TODO: Collision detection
 * TODO: Length
 * TODO: Level changing
 * TODO: Current difficulty
 */


int* input_from_user(int* direction) {
    int new_direction;
    new_direction = getchar(); // scan for input from user, store in new_direction
    if (new_direction == *direction) { // dont do anything if input is same as direction for Nibbles
        return direction;
    }
    *direction = new_direction;
    return direction;
}

int movement() {
    
    return 0;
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