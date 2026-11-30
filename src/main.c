#include "deck.h"
#include "draw.h"
#include "input.h"

void swap_buffer(void);

void start_ride_the_bus();
void start_blackjack();
extern volatile unsigned int time_since_start;

#define COLOR_RIDE_THE_BUS 0xE0   // röd
#define COLOR_BLACKJACK    0x03   // blå

static void wait_ms(unsigned int ms) {
    unsigned int start = time_since_start;
    while (time_since_start - start < ms) {}
}

void start_menu(){
    draw_menu(0);

    int game_picked;
    do {
        game_picked = get_choice(2, draw_menu_buttons, 0, 0);
    } while (game_picked < 0);

    switch (game_picked) {
        case 0:
            start_ride_the_bus();
            break;
        case 1:
            start_blackjack();
            break;
    }
}

int main() {
    enable_input();
    enable_timer();
    enable_interrupt();

    start_menu();

    return 0;
}