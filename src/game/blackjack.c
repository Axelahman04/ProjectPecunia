#include "deck.h"
#include "draw.h"
#include "input.h"
#include "blackjack.h"
#include "common.h"

int clamp(int value, int min, int max);

int blackjack_balance = 1000;

void update_cards_display(struct  blackjack* game) {
    draw_blackjack_playing_cards(game, 1);
    draw_blackjack_playing_cards(game, 1);

    wait_ms(400);
}

void end_blackjack(struct blackjack* game, int end_state, float bet_multiplier){
    draw_blackjack_end(0, game, end_state, bet_multiplier);

    int ok;
    do {
        ok = get_choice(1, draw_blackjack_end_buttons, 0, 1);
    } while (ok < 0);

    
}

void draw_card_player(struct blackjack *game) {
    Card new_card = next_card(&game->deck);

    game->player_hand[game->player_pointer] = new_card;
    game->player_pointer++;

    update_cards_display(game);
}

void draw_card_dealer(struct blackjack *game, int hidden) {
    Card new_card = next_card(&game->deck);

    new_card.hidden = hidden;

    game->dealer_hand[game->dealer_pointer] = new_card;
    game->dealer_pointer++;

    update_cards_display(game);
}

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

int player_turn(struct blackjack *game) {
    int ace_count = 0;

    int action_picked;
    do {
        action_picked = get_choice(2, draw_blackjack_playing_buttons, 1, 1);
    } while (action_picked < 0);


    switch (action_picked) {
        case 0:
            draw_card_player(game);
            int new_hand_v = hand_value(game->player_hand, game->player_pointer, &ace_count);

            if (new_hand_v > 21)
                return 1;
            
            return player_turn(game);
        case 1:
            return 0;
    }
    return 0;
}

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
    
    draw_card_dealer(game, 0);

    int new_hand_v = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count);

    if (new_hand_v >= 17) {
        return;
    }
    
    dealer_turn(game, 0);
}

int start_sequence(struct blackjack *game){
    draw_card_player(game);

    draw_card_dealer(game, 0);

    draw_card_player(game);

    draw_card_dealer(game, 1);

    int ace_count = 0;
    int dealer_hand_v = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count);
    
    if (dealer_hand_v == 21) 
        return 1;
    return 0;
}

void evaluate_win(struct blackjack *game){
    int ace_count = 0;
    int player_hand_value = hand_value(game->player_hand, game->player_pointer, &ace_count);
    int dealer_hand_value = hand_value(game->dealer_hand, game->dealer_pointer, &ace_count);

    if (player_hand_value < dealer_hand_value && dealer_hand_value > 21) {
        blackjack_balance += game->bet_amount * 2;
        end_blackjack(game, 1, 1);
    } else if (player_hand_value < dealer_hand_value) {
        end_blackjack(game, 0, 1);
    } else if (player_hand_value == 21 && (deck_contains(game->player_hand, game->player_pointer, 14) && game->player_pointer == 2)) {
        blackjack_balance += game->bet_amount * 5 / 2;
        end_blackjack(game, 1, 1.5);
    } else if (player_hand_value == dealer_hand_value) {
        blackjack_balance += game->bet_amount;
        end_blackjack(game, 2, 0);
    } else {
        blackjack_balance += game->bet_amount * 2;
        end_blackjack(game, 1, 1);
    }
}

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

void place_bet(struct blackjack* game) {
    while (1) {
        int bet_picked;
        do {
            bet_picked = get_choice(7, draw_blackjack_bet_amount, 0, 1);
        } while (bet_picked < 0);
    
        static const int bet_values[] = {10, 25, 50, 100, 250, 500, 1000};
        int bet_amount = bet_values[bet_picked];

        if (bet_amount <= blackjack_balance) {
            game->bet_amount = bet_amount;
            game->bet_choice = bet_picked;
            return;
        }
    } 
}

void init_bet(int bet_picked) {
    draw_blackjack_bet_amount(bet_picked % 7, 0);
}

void handle_deck_new_game(struct blackjack* game) {
    game->dealer_pointer = 0;
    game->player_pointer = 0;

    if (game->deck.pointer + 10 >= game->deck.deck_amount * 52) {
        shuffle_deck(&game->deck);
    }
}

void blackjack_gameloop(struct blackjack* game){
    blackjack_balance -= game->bet_amount;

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

void handle_start(struct blackjack* game) {
    while (1) {
        handle_deck_new_game(game);
        init_bet(game->bet_choice);

        int game_picked;
        do {
            game_picked = get_choice(3, draw_blackjack_menu_buttons, 1, 1);
        } while (game_picked < 0);

        switch (game_picked) {
            case 0:
                return;
            case 1:
                place_bet(game);
                break;
            case 2:
                if(game->bet_amount > blackjack_balance)
                    continue;

                blackjack_gameloop(game);
                draw_blackjack_menu(0, blackjack_balance, game->bet_choice);
                break;
        }
    }
}

void start_blackjack() {
    draw_blackjack_menu(0, blackjack_balance, -1);
    struct blackjack game = init_game(10);

    handle_start(&game);
}