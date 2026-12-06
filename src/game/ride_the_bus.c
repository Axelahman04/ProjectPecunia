/*
Handles game logic for ride the bus
*/

#include "deck.h"
#include "draw.h"
#include "input.h"
#include "ride_the_bus.h"
#include "common.h"
#include "money.h"
#include "bet.h"

/*
Author: Axel Åhman
Resets ride the bus by setting struct values to default
*/
void reset_ride_the_bus(struct ride_the_bus* game) {
    deck_init(&game->deck, 1);
    shuffle_deck(&game->deck);
    game->drawn_cards = 0;
    game->round = 1;
    game->multiplier = 1;
    game->win = 0;
}

/*
Author: Axel Åhman
Ends ride the bus, calls draw end screen and waits for input to proceed
*/
void end_ride_the_bus(struct ride_the_bus* game){
    draw_ride_end(game);

    int ok;
    do {
        ok = get_choice(1, draw_ride_end_buttons, 0, 0);
    } while (ok < 0);
}

/*
Author: Axel Åhman
Evaluate round win or lose, different logic for each round handled through switch.
Modifies multiplier depending on which round was won
*/
static int evaluate_round(struct ride_the_bus *game) {

    switch(game->round){
        case 1:
            //Logic for round 1
            if((game->choice)-1 == card_color(&game->cards[0])){
                game->multiplier = 2;
                return 0;
            }
            break;

        case 2:
            //Logic for round 2, 1 for next card lower, 2 for next card higher
            if(game->choice == 1 && game->cards[0].value > game->cards[1].value){
                game->multiplier = 3;
                return 0;
            }

            if(game->choice == 2 && game->cards[0].value < game->cards[1].value){
                game->multiplier = 3;
                return 0;
            }
            break;

        case 3:
        {
            //Logic for round 3
            int card1 = game->cards[0].value;
            int card2 = game->cards[1].value;
            int card3 = game->cards[2].value;

            int inside = is_inside(card1, card2, card3);

            if(game->choice == 1 && inside){
                game->multiplier = 4;
                return 0;
            }
            if(game->choice == 2 && !inside){
                game->multiplier = 4;
                return 0;
            }
        }
            break;

        case 4:
            //Logic for round 4
            if((game->choice)-1 == game->cards[3].suit){
                game->multiplier = 20;
                return 0;
            }
    }
    return 1;
}

/*
Author: Axel Åhman
Wait for input to play ride the bus, different calls for each round number to display different buttons
*/
static void get_ride_the_bus_input(struct ride_the_bus *game) {
    
    if (game->round == 1){ //Get input 0-2
        do {
            game->choice = get_choice(3, draw_ride_round1_buttons, 1, 1);
        } while (game->choice < 0);
    }
    if (game->round == 2){ //Get input 0-2
        do {
            game->choice = get_choice(3, draw_ride_round2_buttons, 1, 1);
        } while (game->choice < 0);
    }
    if (game->round == 3){ //Get input 0-2
        do {
            game->choice = get_choice(3, draw_ride_round3_buttons, 1, 1);
        } while (game->choice < 0);
    }
    if (game->round == 4){ //Get input 0-4
        do {
            game->choice = get_choice(5, draw_ride_round4_buttons, 1, 1);
        } while (game->choice < 0);
    }
    return;
}

/*
Author: Axel Åhman
Player recieves a new card, hidden by default
*/
static void take_card(struct ride_the_bus *game) {
    Card new_card = next_card(&game->deck);
    new_card.hidden = 1;

    game->cards[game->drawn_cards] = new_card;
    game->drawn_cards++;

}

/*
Author: Axel Åhman
Main game loop. Handles drawing current state of game, 
checks for forfeit and payout accordingly. 
Increment round at end of while loop.
*/
void play_ride_the_bus(struct ride_the_bus *game) {
    while(game->round <=4){

        //Take a new card, by default hidden
        take_card(game);

        //Draw the current state of the game
        draw_ride_game(game, 0);

        //Get player input, input is saved to game->choice
        get_ride_the_bus_input(game);

        //Change card to not hidden
        game->cards[game->drawn_cards-1].hidden = 0;

        if(game->choice == 0){ //Forfeit
            payout(game->bet_amount * game->multiplier);
            if(game->round > 1) { 
                game->win = 1;
                end_ride_the_bus(game);
            }
            return;
        }

        //Update the visuals (with the new card)
        draw_ride_game(game, game->choice);

        //Evaluate round and lose
        if(evaluate_round(game) != 0){
            end_ride_the_bus(game);
            return;
        }

        //Won round, if round 4 just ended, payout and stop
        if(game->round == 4){
            game->win = 1;
            payout(game->bet_amount * game->multiplier);
            end_ride_the_bus(game);
        }
        game->round++;
    }
}

/*
Author: Axel Åhman
Handles starting ride the bus, makes sure to reset and go back to bet menu after finishing
*/
static void handle_start(struct ride_the_bus* game) {
    while(bet_menu_loop(&game->bet_amount, &game->bet_choice)) {
        reset_ride_the_bus(game);
        play_ride_the_bus(game);
        draw_bet_menu(0, get_balance(), game->bet_choice, 0);
    }
}

/*
Author: Axel Åhman
Initializes ride the bus struct to store game information
*/
static struct ride_the_bus init_game(int bet_amount) {
    struct ride_the_bus game;

    Deck deck;
    deck_init(&deck, 1);
    shuffle_deck(&deck);

    game.deck = deck;
    game.drawn_cards = 0;

    game.bet_amount = bet_amount;
    game.round = 1;
    game.multiplier = 1;
    game.win = 0;
    game.bet_choice = 0;

    return game;
}

/*
Author: Axel Åhman
Start ride the bus, this is called from main and begins with bet menu, calls for stuct initialization and starts game
*/
void start_ride_the_bus() {
    draw_bet_menu(0, get_balance(), -1, 0);
    struct ride_the_bus game = init_game(10);
    handle_start(&game);
}