#include "draw.h"
#include "input.h"
#include "common.h"
#include "money.h"
#include "perf.h"


void start_ride_the_bus();
void start_blackjack();

/*
Author: Anton Lennström & Axel Åhman
Gives choice of game, and handles that choice. Also handles secret cheat code, and random seed. 
*/
void start_menu(){
    draw_main_menu(0);

    int game_picked;
    do {
        game_picked = get_choice(2, draw_menu_buttons, 0, 0);

        int btn = button_down();
        if ((get_sw() == 7) && btn){
            payout(1);
        }
    } while (game_picked < 0);

    my_srand(5);

    switch (game_picked) {
        case 0:
            start_ride_the_bus();
            break;
        case 1:
            start_blackjack();
            break;
    }
}

/*
Author: Anton Lennström & Axel Åhman
Main function, enables all inputs, and timers and interrupts, and calls start_menu. 
*/
int main() {
    enable_input();
    enable_timer();
    enable_interrupt();

    perf_reset();


    while (1) {
        start_menu();
    }
}

/* 
====================
For full game
====================
*/

/*
enum press_result choices[] = {
    LONG_PRESS, SHORT_PRESS, LONG_PRESS, 
    SHORT_PRESS, SHORT_PRESS, LONG_PRESS, 
    SHORT_PRESS, SHORT_PRESS, LONG_PRESS, 
    SHORT_PRESS, LONG_PRESS, SHORT_PRESS, 
    LONG_PRESS, LONG_PRESS, LONG_PRESS,
    SHORT_PRESS, LONG_PRESS, SHORT_PRESS,
    SHORT_PRESS, LONG_PRESS, LONG_PRESS,
    SHORT_PRESS, SHORT_PRESS, LONG_PRESS, 
    LONG_PRESS, LONG_PRESS, SHORT_PRESS,
    LONG_PRESS, LONG_PRESS, LONG_PRESS
}; 
int choice_length = 30;
*/

/*
====================
For only ride the bus
====================
*/

/*
enum press_result choices[] = {
    LONG_PRESS, SHORT_PRESS, LONG_PRESS, 
    SHORT_PRESS, SHORT_PRESS, LONG_PRESS,
    SHORT_PRESS, SHORT_PRESS, LONG_PRESS, 
    SHORT_PRESS, LONG_PRESS, SHORT_PRESS, 
    SHORT_PRESS, LONG_PRESS, SHORT_PRESS, 
    SHORT_PRESS, LONG_PRESS, SHORT_PRESS, 
    SHORT_PRESS, SHORT_PRESS, LONG_PRESS, 
    LONG_PRESS, SHORT_PRESS, SHORT_PRESS, 
    LONG_PRESS, SHORT_PRESS, LONG_PRESS, 
    LONG_PRESS, LONG_PRESS
}; 

int choice_length = 29;
*/

/*
====================
For only blackjack
====================
*/

enum press_result choices[] = {
    SHORT_PRESS, LONG_PRESS, SHORT_PRESS, 
    LONG_PRESS, SHORT_PRESS, SHORT_PRESS, 
    LONG_PRESS, SHORT_PRESS, SHORT_PRESS, 
    LONG_PRESS, LONG_PRESS, SHORT_PRESS, 
    SHORT_PRESS, LONG_PRESS, LONG_PRESS, 
    LONG_PRESS, SHORT_PRESS, LONG_PRESS, 
    LONG_PRESS, LONG_PRESS
}; 

int choice_length = 20;

int choice_pointer = 0;

enum press_result next_choice(void) {
    if (choice_pointer >= choice_length) {
        perf_print();
        while (1) {}
    }

    return choices[choice_pointer++];
}