#include <CUnit/Basic.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_scancode.h>
#include "nibbles.h"
#include "nibbles_logic.h"


int init_suite(void) {
    // Change this function if you want to do something *before* you
    // run a test suite
    return 0;
}

int clean_suite(void) {
    // Change this function if you want to do something *after* you
    // run a test suite
    return 0;
}

void test_creates_nibbles_correctly(void)
{
    Nibbles *nibbles = create_nibbles(NIBBLES_SIZE, 1);
    Nibbles *nibbles_2 = create_nibbles(NIBBLES_SIZE, 2);
    Nibbles *nibbles_3 = create_nibbles(NIBBLES_SIZE, 3);

    CU_ASSERT_EQUAL(nibbles->head.x, 510);
    CU_ASSERT_EQUAL(nibbles_2->head.x, 520);
    CU_ASSERT_EQUAL(nibbles_3->head.x, 530);

    CU_ASSERT_EQUAL(nibbles->head.y, 500);
    CU_ASSERT_EQUAL(nibbles_2->head.y, 500);
    CU_ASSERT_EQUAL(nibbles_3->head.y, 500);

    destroy_nibbles(nibbles_2);
    destroy_nibbles(nibbles_3);

    CU_ASSERT_EQUAL(nibbles->head.h, 10);
    CU_ASSERT_EQUAL(nibbles->head.w, 10);

    CU_ASSERT_PTR_NULL(nibbles->next);
    CU_ASSERT_PTR_NULL(nibbles->prev);

    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_UNKNOWN);

    destroy_nibbles(nibbles);
}

void test_initializes_nibbles_correctly(void)
{
    Nibbles *nibbles = init_nibbles();

    CU_ASSERT_PTR_NULL(nibbles->prev);
    CU_ASSERT_PTR_EQUAL(nibbles->next->prev, nibbles);
    CU_ASSERT_PTR_EQUAL(nibbles->next->next->prev, nibbles->next);

    CU_ASSERT_PTR_NOT_NULL(nibbles->next);
    CU_ASSERT_PTR_NOT_NULL(nibbles->next->next);
    CU_ASSERT_PTR_NULL(nibbles->next->next->next);

    int counter = 0;
    Nibbles *current = nibbles;
    while(current != NULL)
    {
        counter++;
        current = current->next;
    }

    CU_ASSERT(counter == 3);

    destroy_nibbles(nibbles);
}

// Each case tests a single direction. It also tests so that nibbles cant move in opposite 
// direction of current direction and current direction after gamestart is correct.
// SDL is not needed for testing but makes easier to understand
void test_nibbles_direction_logic_is_correct(void)
{

    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        printf("error initializing SDL: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Event input;

    // This removes events that are added by default
    while(SDL_PollEvent(&input)){}

    Nibbles *nibbles = init_nibbles();
    SDL_Event test_event;
    SDL_zero(input);
    SDL_zero(test_event);
    // Defining a keypress in SDL_Event format
    test_event.type = SDL_KEYDOWN;
    test_event.key.type = SDL_KEYDOWN;
    test_event.key.keysym.scancode = SDL_SCANCODE_W;
    test_event.key.keysym.sym = SDLK_w;

    // Pushing the events onto the queue
    // Direction up
    SDL_PushEvent(&test_event);
    SDL_PushEvent(&test_event);
    // Opposite
    test_event.key.keysym.scancode = SDL_SCANCODE_S;
    test_event.key.keysym.sym = SDLK_s;
    SDL_PushEvent(&test_event);

    // Direction right
    test_event.key.keysym.scancode = SDL_SCANCODE_D;
    test_event.key.keysym.sym = SDLK_d;
    SDL_PushEvent(&test_event);
    SDL_PushEvent(&test_event);
    // Opposite
    test_event.key.keysym.scancode = SDL_SCANCODE_A;
    test_event.key.keysym.sym = SDLK_a;
    SDL_PushEvent(&test_event);

    // Direction left
    test_event.key.keysym.scancode = SDL_SCANCODE_S;
    test_event.key.keysym.sym = SDLK_s;
    SDL_PushEvent(&test_event);
    SDL_PushEvent(&test_event);
    // Opposite
    test_event.key.keysym.scancode = SDL_SCANCODE_W;
    test_event.key.keysym.sym = SDLK_w;
    SDL_PushEvent(&test_event);

    // Direction down
    test_event.key.keysym.scancode = SDL_SCANCODE_A;
    test_event.key.keysym.sym = SDLK_a;
    SDL_PushEvent(&test_event);
    SDL_PushEvent(&test_event);
    // Opposite
    test_event.key.keysym.scancode = SDL_SCANCODE_D;
    test_event.key.keysym.sym = SDLK_d;
    SDL_PushEvent(&test_event);
    
    /// Testing, removing events one by one
    // Direction up
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_w);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_w);
    // Opposite
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_w);

    // Direction right
    set_unknown_direction(nibbles);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_d);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_d);
    // Opposite
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_d);
    
    // Direction down
    set_unknown_direction(nibbles);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_s);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_s);
    // Opposite
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_s);

    // Direction left
    set_unknown_direction(nibbles);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_a);
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_a);
    // Opposite
    SDL_PollEvent(&input);
    direction(&input, nibbles);
    CU_ASSERT_EQUAL(nibbles->curr_direction, SDLK_a);

    destroy_nibbles(nibbles);
  	SDL_Quit();
}
// We test if the collision detection works. 
// The area tested is between (WINDOW_SIZE, WINDOW_SIZE) and (0, 0)
void test_nibbles_can_collide(void)
{
    Nibbles *nibbles = init_nibbles();
    CU_ASSERT_FALSE(collision_detection(nibbles));

    nibbles->head.x = WINDOW_SIZE + 1;
    CU_ASSERT_TRUE(collision_detection(nibbles));

    nibbles->head.x = -1;
    CU_ASSERT_TRUE(collision_detection(nibbles));

    nibbles->head.x = WINDOW_SIZE / 2; // Reset x position to starting position
    nibbles->head.y = WINDOW_SIZE + 1;
    CU_ASSERT_TRUE(collision_detection(nibbles));    

    nibbles->head.y = -1;
    CU_ASSERT_TRUE(collision_detection(nibbles));

    nibbles->head.x = WINDOW_SIZE;
    nibbles->head.y = WINDOW_SIZE;
    CU_ASSERT_FALSE(collision_detection(nibbles));

    nibbles->head.x = 0;
    nibbles->head.y = 0;
    CU_ASSERT_FALSE(collision_detection(nibbles));

    destroy_nibbles(nibbles);
}

void test_can_change_difficulty_and_show_correct_difficulty(void)
{
    CU_ASSERT_TRUE(false);
}

void test_nibbles_head_and_tail_moves_correctly(void)
{
    Nibbles *nibbles_1 = init_nibbles();
    Nibbles *nibbles_2 = init_nibbles();
    Nibbles *nibbles_3 = init_nibbles();
    Nibbles *current = nibbles_1;
    int x, y = 500;
    // Should not move since curr_direction is not updated
    move_nibbles(nibbles_1);

    for (int i = 0; i < NIBBLES_LENGTH; i++) {
        CU_ASSERT_EQUAL(current->head.x, (WINDOW_SIZE / 2) + NIBBLES_SIZE * i);
        current = current->next;
    }

    nibbles_1->curr_direction = SDLK_w;
    nibbles_2->curr_direction = SDLK_a;
    nibbles_3->curr_direction = SDLK_s;

    for (int i = 0; i < 3; i++) {
        move_nibbles(nibbles_1);
        CU_ASSERT_EQUAL(nibbles_1->head.x, 500);
        CU_ASSERT_EQUAL(nibbles_1->head.y, 490 - (10 * i));
        CU_ASSERT_EQUAL(nibbles_1->next->head.x, 500);
        CU_ASSERT_EQUAL(nibbles_1->next->head.y, 500 - (10 * i));
        if(i == 0) {x = 510;} else {x = 500;}
        CU_ASSERT_EQUAL(nibbles_1->next->next->head.x, x);
        if(i == 2) {y = 490;} else {y = 500;}
        CU_ASSERT_EQUAL(nibbles_1->next->next->head.y, y);
    }

    for (int i = 0; i < 3; i++) {
        move_nibbles(nibbles_2);
        CU_ASSERT_EQUAL(nibbles_2->head.x, 490 - (10 * i));
        CU_ASSERT_EQUAL(nibbles_2->head.y, 500);
        CU_ASSERT_EQUAL(nibbles_2->next->head.x, 500 - (10 * i));
        CU_ASSERT_EQUAL(nibbles_2->next->head.y, 500);
        CU_ASSERT_EQUAL(nibbles_2->next->next->head.x, 510 - (10 * i));
        CU_ASSERT_EQUAL(nibbles_2->next->next->head.y, 500);
    }
    x = 500;
    y = 500;
    for (int i = 0; i < 3; i++) {
        move_nibbles(nibbles_3);
        CU_ASSERT_EQUAL(nibbles_3->head.x, 500);
        CU_ASSERT_EQUAL(nibbles_3->head.y, 510 + (10 * i));
        CU_ASSERT_EQUAL(nibbles_3->next->head.x, 500);
        CU_ASSERT_EQUAL(nibbles_3->next->head.y, 500 + (10 * i));
        if(i == 0) {x = 510;} else {x = 500;}
        CU_ASSERT_EQUAL(nibbles_3->next->next->head.x, x);
        if(i == 2) {y = 510;} else {y = 500;}
        CU_ASSERT_EQUAL(nibbles_3->next->next->head.y, y);
    }

    nibbles_3->curr_direction = SDLK_d;
    x = 500;
    y = 500;
    for (int i = 0; i < 3; i++) {
        move_nibbles(nibbles_3);
        CU_ASSERT_EQUAL(nibbles_3->head.x, 510 + (10 * i));
        CU_ASSERT_EQUAL(nibbles_3->head.y, 530);
        CU_ASSERT_EQUAL(nibbles_3->next->head.x, 500 + (10 * i));
        CU_ASSERT_EQUAL(nibbles_3->next->head.y, 530);
        if(i == 2) {x = 510;} else {x = 500;}
        CU_ASSERT_EQUAL(nibbles_3->next->next->head.x, x);
        if(i == 0) {y = 520;} else {y = 530;}
        CU_ASSERT_EQUAL(nibbles_3->next->next->head.y, y);
    }

    destroy_nibbles(nibbles_1);
    destroy_nibbles(nibbles_2);
    destroy_nibbles(nibbles_3);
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
        (CU_add_test(my_test_suite, "Nibbles node initializes with correct data", test_creates_nibbles_correctly) == NULL) ||
        (CU_add_test(my_test_suite, "Nibbles initializes with correct length and ptr", test_initializes_nibbles_correctly) == NULL) ||
        (CU_add_test(my_test_suite, "Nibbles is directed correctly", test_nibbles_direction_logic_is_correct) == NULL) ||
        (CU_add_test(my_test_suite, "Nibbles collides correctly", test_nibbles_can_collide) == NULL) ||
        (CU_add_test(my_test_suite, "Nibbles moves correctly", test_nibbles_head_and_tail_moves_correctly) == NULL) ||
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