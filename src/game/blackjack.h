#ifndef BLACKJACK_H
#define BLACKJACK_H

#include "deck.h"

/*
Author: Anton Lennström
Tha blackjack game struct, store everything needed for a blackjack game
*/
struct blackjack {
    Deck deck;
    Card player_hand[11];
    int player_pointer;

    Card dealer_hand[11];
    int dealer_pointer;
    int bet_amount;
    int bet_choice;
};

#endif