/*
Handels all blackjack logic
*/

#include "deck.h"
#include "draw.h"
#include "input.h"
#include "blackjack.h"
#include "common.h"
#include "money.h"
#include "bet.h"

/*
Author: Anton Lennström
Shows the current state of the cards in blackjack game
*/
void update_cards_display(struct  blackjack* game) {
    draw_blackjack_playing_cards(game, 1);
    draw_blackjack_playing_cards(game, 1);

    wait_ms(400);
}

/*
Author: Anton Lennström
Ends blackjack by drawing end screen and waiting for confirmation
*/
void end_blackjack(struct blackjack* game, int end_state, float bet_multiplier){
    draw_blackjack_end(0, game, end_state, bet_multiplier);

    int ok;
    do {
        ok = get_choice(1, draw_blackjack_end_buttons, 0, 1);
    } while (ok < 0);
}

/*
Author: Anton Lennström
Takes a card for the player, takes from top of the deck and updates display
*/
void take_card_player(struct blackjack *game) {
    Card new_card = next_card(&game->deck);

    game->player_hand[game->player_pointer] = new_card;
    game->player_pointer++;

    update_cards_display(game);
}

/*
Author: Anton Lennström
Takes a card for the dealer, takes from top of the deck and updates display
*/
void take_card_dealer(struct blackjack *game, int hidden) {
    Card new_card = next_card(&game->deck);

    new_card.hidden = hidden;

    game->dealer_hand[game->dealer_pointer] = new_card;
    game->dealer_pointer++;

    update_cards_display(game);
}

/*
Author: Anton Lennström
Calculates and returns the value of a hand and handles aces.
*/
int hand_value(Card *hand, int hand_pointer, int *ace_count) {
    int value = 0;
    *ace_count = 0;

    for (int i=0; i < hand_pointer; i++) {
        int card_value = hand[i].value;

        if (card_value == 14) {
            card_value = 11;
            (*ace_count)++;
        } else {
            card_value = clamp(card_value, 0, 10);
        }

        value += card_value;
    }

    while (value > 21 && *ace_count > 0) {
        value -= 10;
        (*ace_count)--;
    }

    return value;
}


/*
Author: Anton Lennström
Gives action choice for player and waits for response, 
depending on choice either takes new card or stands (returns)
*/
int player_turn(struct blackjack *game) {
    int ace_count = 0;

    int action_picked;
    do {
        action_picked = get_choice(2, draw_blackjack_playing_buttons, 1, 1);
    } while (action_picked < 0);


    switch (action_picked) {
        case 0:
            take_card_player(game);
            int new_hand_v = hand_value(game->player_hand, game->player_pointer, &ace_count);

            if (new_hand_v > 21)
                return 1;
            
            return player_turn(game);
        case 1:
            return 0;
    }
    return 0;
}

/*
Author: Anton Lennström
Checks if dealer should reveal hidden card, and if hand is above 17.
If above 17, dealer stands, otherwise takes a new card
*/
void dealer_turn(struct blackjack *game, int reveal) {
    int ace_count = 0;
    if (reveal == 1) {
        game->dealer_hand[1].hidden = 0;
        update_cards_display(game);
        int hand_v = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count); 
        
        if (hand_v >= 17) {
            return;
        }
    }
    
    take_card_dealer(game, 0);

    int new_hand_v = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count);

    if (new_hand_v >= 17) {
        return;
    }
    
    dealer_turn(game, 0);
}

/*
Author: Anton Lennström
The start sequence in blackjack, handels values and if dealer gets 21 . 
*/
int start_sequence(struct blackjack *game){
    take_card_player(game);

    take_card_dealer(game, 0);

    take_card_player(game);

    take_card_dealer(game, 1);

    int ace_count = 0;
    int dealer_hand_v = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count);

    ace_count = 0;
    int player_hand_v = hand_value(game->player_hand, game->player_pointer, &ace_count);
    
    if (dealer_hand_v == 21 || player_hand_v == 21) 
        return 1;
    return 0;
}

/*
Author: Anton Lennström
Evaluates if a player wins or not. Ut calculates both hand 
values and compares them against eachother. Gives Payout according to blackjack rules 
*/
void evaluate_win(struct blackjack *game){
    int ace_count = 0;
    int player_hand_value = hand_value(game->player_hand, game->player_pointer, &ace_count);
    int dealer_hand_value = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count);

    if (player_hand_value < dealer_hand_value && dealer_hand_value > 21) {
        payout(game->bet_amount * 2);
        end_blackjack(game, 1, 1);
    } else if (player_hand_value < dealer_hand_value) {
        end_blackjack(game, 0, 1);
    } else if (player_hand_value == 21 && (deck_contains(game->player_hand, game->player_pointer, 14) && game->player_pointer == 2)) {
        payout(game->bet_amount * 5 / 2);
        end_blackjack(game, 1, 1.5);
    } else if (player_hand_value == dealer_hand_value) {
        payout(game->bet_amount);
        end_blackjack(game, 2, 0);
    } else {
        payout(game->bet_amount * 2);
        end_blackjack(game, 1, 1);
    }
}

/*
Author: Anton Lennström
Initilizes a blackjack game, generates a shuffeled deck and sets 
all values to their appropriate numbers
*/
struct blackjack init_game(int bet_amount){
    struct blackjack game;

    Deck deck;
    deck_init(&deck, 8);
    shuffle_deck(&deck);
    
    game.deck = deck;
    game.player_pointer = 0;
    game.dealer_pointer = 0;
    game.bet_amount = bet_amount;
    game.bet_choice = 0;

    return game;
}

/*
Author: Anton Lennström
Resets both player and dealers hand when a new game is started, 
and checks so that there are a few cards left in the deck
*/
void handle_deck_new_game(struct blackjack* game) {
    game->dealer_pointer = 0;
    game->player_pointer = 0;

    if (game->deck.pointer + 10 >= game->deck.deck_amount * 52) {
        shuffle_deck(&game->deck);
    }
}

/*
Author: Anton Lennström
The main gameloop of blackjack. Runs start sequence, handles wins and losses and changes turns
*/
void blackjack_gameloop(struct blackjack* game){

    draw_blackjack_playing(0, game);

    int response = start_sequence(game);

    if (response == 1) {        
        game->dealer_hand[1].hidden = 0;

        update_cards_display(game);
        evaluate_win(game);
        return;
    }    

    response = player_turn(game);

    if (response == 1){
        end_blackjack(game, 0, 1);
        return;
    }

    dealer_turn(game, 1);
    evaluate_win(game);
}

/*
Author: Anton Lennström
Handels the start of a new blackjack game
*/
static void handle_start(struct blackjack* game) {
    while(bet_menu_loop(&game->bet_amount, &game->bet_choice)) {
        handle_deck_new_game(game);
        blackjack_gameloop(game);
        draw_bet_menu(0, get_balance(), game->bet_choice, 1);
    }
}

/*
Author: Anton Lennström
Starts a brand new blackjack instance, is called from main only
*/
void start_blackjack() {
    draw_bet_menu(0, get_balance(), -1, 1);
    struct blackjack game = init_game(10);

    handle_start(&game);
}