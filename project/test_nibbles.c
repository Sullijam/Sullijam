#include <CUnit/Basic.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_scancode.h>
#include "nibbles.h"
#include "nibbles_logic.h"

#define NIBBLES_SIZE 10

int init_suite(void) {
    // Change this function if you want to do something *before* you
    // run a test suite
    return 0;
}

int clean_suite(void) {
    // Change this function if you want to something *after* you
    // run a test suite
    return 0;
}

void test_nibbles_moves_in_correct_direction(void)
{
    Nibbles *nibbles = init_nibbles();
    SDL_Event input;
    bool close = 0;
    SDL_Event *event;
    SDL_Event test_event;
    SDL_zero(test_event);
    test_event.type = SDL_KEYDOWN;
    test_event.key.type = SDL_KEYDOWN;
    test_event.key.keysym.scancode = SDL_SCANCODE_W;
    test_event.key.keysym.sym = SDLK_w;
    SDL_PushEvent(&test_event);
    /// TODO: put SDL_PushEvent() inside of for loop. Loop through each direction and add onto event list
    /// and then test after each move if nibbles moved correctly
    while (!close) {
      while (SDL_PollEvent(&input)) { // handles all inputs then exits while loop
        switch (input.type) {
          case SDL_QUIT:
            // quitting the game
            close = 1;
            break;
          case SDL_KEYDOWN:
            direction(&input, nibbles);
            break;
        }
      }
        move_nibbles(nibbles); // move each square of nibbles FIXME
    }
    CU_ASSERT_TRUE(false);
}

void test_nibbles_can_collide(void)
{
    CU_ASSERT_TRUE(false);
}

void test_can_change_difficulty_and_show_correct_difficulty(void)
{
    CU_ASSERT_TRUE(false);
}

int main(int argc, char *argv[])
{
    // First we try to set up CUnit, and exit if we fail
    if (CU_initialize_registry() != CUE_SUCCESS)
        return CU_get_error();

    // We then create an empty test suite and specify the name and
    // the init and cleanup functions
    CU_pSuite my_test_suite = CU_add_suite("nibbles", init_suite, clean_suite);
    if (my_test_suite == NULL) {
        // If the test suite could not be added, tear down CUnit and exit
        CU_cleanup_registry();
        return CU_get_error();
    }

    if (
        (CU_add_test(my_test_suite, "Nibbles moves correctly", test_nibbles_moves_in_correct_direction) == NULL) ||
        (CU_add_test(my_test_suite, "Nibbles collides correctly", test_nibbles_can_collide) == NULL) ||
        (CU_add_test(my_test_suite, "Can change difficulty", test_can_change_difficulty_and_show_correct_difficulty) == NULL) ||
        0)
    {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if (argc == 1)
    {
        // If no extra arguments is given
        CU_basic_set_mode(CU_BRM_VERBOSE);
    }
    else
    {
        // if any extra argument is given
        CU_basic_set_mode(CU_BRM_SILENT);
    }

    // This is where the tests are actually run!
    CU_basic_run_tests();
    unsigned int no_failed_tests = CU_get_number_of_failures();

    // Tear down CUnit before exiting
    CU_cleanup_registry();
    if (CU_get_error() != 0)
    {
        return CU_get_error();
    }
    else
    {
        return no_failed_tests;
    }
}