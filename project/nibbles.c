 #include <stdio.h>
 #include <stdbool.h>
 #include "nibbles_logic.h"

 /**
  * @game_specifications
  * Difficulty setting 1-100
  *     Defines speed of Nibbles
  * Different maps
  *     Changes after eating numbers 1-9
  * Score
  * Lives
  * Multiplayer compatability
  */

  /**
   * @software_TODO
   * Implement game logic
   *    Collision detection
   *    Position of Nibbles
   *        Increasing length of Nibbles
   *    Position of numbers
   *    Difficulty
   * Storing of scoreboard
   * Levels
   * TODO: game loop
   */

int main() {
  int current_direction;
  while (true) {
    current_direction = *input_from_user(&current_direction);
    printf("%d \n", current_direction);
  }
  return 0;
}