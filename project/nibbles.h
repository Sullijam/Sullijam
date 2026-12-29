#include <stdio.h>
#include <stdbool.h>
#include "nibbles_logic.h"

#ifndef NIBBLE_MACRO
#define NIBBLE_MACRO

#define WINDOW_SIZE 1000
#define NIBBLES_SIZE 10
#define NIBBLES_LENGTH 3
#define SPEED 10

#endif

/// @brief function that callocs struct nibbles
/// @param width the width of nibbles, all parts will be square
/// @param offset offsets the nibbles node position along the x-axis
/// @return pointer to Nibbles struct
Nibbles *create_nibbles(int width, int offset);

/// @brief initialize nibbles in memory
/// @return pointer to nibbles
Nibbles* init_nibbles();

/// @brief free nibbles, goes through all parts of nibbles
/// @param nibbles the nibbles to free
void destroy_nibbles(Nibbles *nibbles);


/// @brief the main gameloop, ran in main.c
/// @return 0 on success, else 1
int game_loop();