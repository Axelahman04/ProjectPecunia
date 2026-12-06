/*
Handles bet logic
*/
#include "money.h"
#include "draw.h"
#include "input.h"

/*
Author: Anton Lennström & Axel Åhman
This takes pointers to a games bet amount and bet choice, and starts + waits for a choice 
*/
void place_bet(int *bet_amount, int *bet_choice) {
    while (1) {
        int bet_picked;
        do {
            bet_picked = get_choice(BET_VALUES_COUNT, draw_game_bet_amount, 0, 1);
        } while (bet_picked < 0);
    
        int chosen = bet_values[bet_picked];
        
        *bet_amount = chosen;
        *bet_choice = bet_picked;
        return;
        
    }
}

/*
Author: Anton Lennström & Axel Åhamn
Controls the choices in bet menu 
*/
int bet_menu_loop(int *bet_amount, int *bet_choice) {
    int option;
    while (1) {
        draw_game_bet_amount(*bet_choice % BET_VALUES_COUNT, 0);

        do {
            option = get_choice(3, draw_bet_menu_buttons, 0, 0);
        } while (option < 0);

        switch(option) {
            case 0: 
                return 0;
            case 1:
                place_bet(bet_amount, bet_choice);
                break;
            case 2:
                if(!can_afford(*bet_amount)) {
                    continue;
                }
                withdraw_bet(*bet_amount);
                return 1;
        }
    }
}