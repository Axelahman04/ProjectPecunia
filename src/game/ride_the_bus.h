#ifndef RIDE_THE_BUS_H
#define RIDE_THE_BUS_H

#include "deck.h"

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
int get_ride_the_bus_balance();

#endif