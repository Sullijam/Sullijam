#include <stdio.h>
#include <stdbool.h>
#include "nibbles_logic.h"

/// @brief function that callocs struct nibbles
/// @param width the width of nibbles head, all parts will be square
/// @return pointer to Nibbles struct
Nibbles *create_nibbles(int width);

/// @brief initialize nibbles in memory
/// @return pointer to nibbles
Nibbles* init_nibbles();

/// @brief free nibbles, goes through all parts of nibbles
/// @param nibbles the nibbles to free
void destroy_nibbles(Nibbles *nibbles);


/// @brief the main gameloop, ran in main.c
/// @return 0 on success, else 1
int game_loop();