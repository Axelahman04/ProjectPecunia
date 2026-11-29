#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck.h"

void start_ride_the_bus();
void start_blackjack();
void my_srand(unsigned int seed);
int get_choice(int num_choice);
int enable_input();
void test_draw(char color, Card card);

unsigned int get_cycles();

extern void enable_interrupt();
void draw_background(char color);

int main(){

    int r_seed = 10;

    enable_interrupt();
    enable_input();

    Deck deck;
    deck_init(&deck, 8);
    shuffle_deck(&deck);

    Card card = next_card(&deck);

    while(1) {
        int game_picked = get_choice(2);

        switch(game_picked){
            case 0:
                //start_ride_the_bus();
                test_draw(0x1C, card);
                card = next_card(&deck);
                break;
            case 1:
                //start_ride_the_bus();
                test_draw(0x4E, card);
                card = next_card(&deck);
                break;
        }
    }
    return 0;
}