#include "deck.h"
#include "draw.h"
#include "input.h"
#include "ride_the_bus.h"
#include "common.h"


int clamp(int value, int min, int max);

int ride_balance = 1000;

int get_ride_the_bus_balance(){
    return ride_balance;
}

static void init_bet(int bet_picked) {
    draw_game_bet_amount(bet_picked % 7, 0);
}

static void place_bet(struct ride_the_bus* game) {
    while (1) {
        int bet_picked;
        do {
            bet_picked = get_choice(7, draw_game_bet_amount, 0, 1);
        } while (bet_picked < 0);
    
        static const int bet_values[] = {10, 25, 50, 100, 250, 500, 1000};
        int bet_amount = bet_values[bet_picked];

        if (bet_amount <= ride_balance) {
            game->bet_amount = bet_amount;
            game->bet_choice = bet_picked;
            return;
        }
    } 
}

void end_ride(struct ride_the_bus* game){
    draw_ride_end(game);

    int ok;
    do {
        ok = get_choice(1, draw_ride_end_buttons, 0, 1);
    } while (ok < 0);
}

static int is_inside(int value1, int value2, int value3) {
    int high;
    int low;
    
    if (value1 > value2){
        high = value1;
        low = value2;
    }

    if (value2 > value1){
        high = value2;
        low = value1;
    }   

    if (value1 == value2){
        low = value1;
        high = value1;
    }   
    
    return low <= value3 && value3 <= high;
}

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

static void get_ride_input(struct ride_the_bus *game) {
    
    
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

static void take_card(struct ride_the_bus *game) {
    Card new_card = next_card(&game->deck);
    new_card.hidden = 1;

    game->cards[game->drawn_cards] = new_card;
    game->drawn_cards++;

}

void play_ride_the_bus(struct ride_the_bus *game) {
    while(game->round <=4){

        //Take a new card, by default hidden
        take_card(game);

        //Draw the current state of the game
        draw_ride_game(game, 0);

        //Get player input, input is saved to game->choice
        get_ride_input(game);

        //Change card to not hidden
        game->cards[game->drawn_cards-1].hidden = 0;

        if(game->choice == 0){ //Forfeit
            ride_balance += game->bet_amount * game->multiplier;
            return;
        }

        //Update the visuals (with the new card)
        draw_ride_game(game, game->choice);

        //Evaluate round and lose
        if(evaluate_round(game) != 0){
            draw_ride_end(game);
            return;
        }

        //Won round, if round 4 just ended, payout and stop
        if(game->round == 4){
            game->win = 1;
            ride_balance += game->bet_amount * game->multiplier;
            draw_ride_end(game);
        }

        game->round++;
    }
}

static void handle_start(struct ride_the_bus* game) {
    while (1) {
        init_bet(game->bet_choice);

        int game_picked;
        do {
            game_picked = get_choice(3, draw_game_menu_buttons, 1, 1);
        } while (game_picked < 0);

        switch (game_picked) {
            case 0:
                return;
            case 1:
                place_bet(game);
                break;
            case 2:
                if(game->bet_amount > ride_balance)
                    continue;

                deck_init(&game->deck, 1);
                shuffle_deck(&game->deck);
                game->drawn_cards = 0;
                game->round = 1;
                game->multiplier = 1;
                game->win = 0;

                ride_balance -= game->bet_amount;
                play_ride_the_bus(game);
                draw_game_menu(0, ride_balance, game->bet_choice, 0);
                break;
        }
    }
}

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

void start_ride_the_bus() {
    draw_game_menu(0, ride_balance, -1, 0);
    struct ride_the_bus game = init_game(10);
    handle_start(&game);
}