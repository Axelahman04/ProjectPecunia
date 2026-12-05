#ifndef RIDE_THE_BUS_H
#define RIDE_THE_BUS_H

#include "deck.h"

/*
Author: Axel Åhman
Defines ride the bus struct with information needed to run the game
*/
struct ride_the_bus {
    Deck deck;

    Card cards[4];
    int drawn_cards;

    int bet_amount;
    int bet_choice;
    int multiplier;
    int round;
    int choice;
    int win;
};

#endif