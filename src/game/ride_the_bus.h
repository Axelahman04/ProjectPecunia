#ifndef RIDE_THE_BUS_H
#define RIDE_THE_BUS_H

struct ride_the_bus {
    Deck deck;

    Card cards[4];
    int drawn_cards;

    int bet_amount;
    int multiplier;
    int round;
    int choice;
};
int get_ride_the_bus_balance();

#endif