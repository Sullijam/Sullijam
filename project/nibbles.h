#include <stdio.h>
#include <stdbool.h>
#include "nibbles_logic.h"

/// @brief function that callocs struct nibbles
/// @param width the width of nibbles head
/// @param height the height of nibbles head
/// @return pointer to Nibbles struct
Nibbles *create_nibbles(int width, int height);