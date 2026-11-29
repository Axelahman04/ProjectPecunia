#include "deck.h"
#include "draw.h"

void start_ride_the_bus();
void start_blackjack();
void my_srand(unsigned int seed);
int get_choice(int num_choice);
int enable_input();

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
        draw_menu(game_picked);
    }
    return 0;
}