#include "deck.h"
#include "draw.h"

void enable_interrupt(void);
void enable_input(void);
void enable_timer(void);
int  get_choice(int num_choice, void (*draw)(int choice, int fill));
void draw_menu_buttons(int choice, int fill);
void draw_blank_background(char color);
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

int main() {
    enable_input();
    enable_timer();
    enable_interrupt();

    while (1) {
        draw_menu(0);

        int game_picked;
        do {
            game_picked = get_choice(2, draw_menu_buttons);
        } while (game_picked < 0);

        switch (game_picked) {
            case 0:
                start_ride_the_bus();
                break;
            case 1:
                start_blackjack();
                break;
        }
        swap_buffer();

        wait_ms(2000);   // visa färgen i 2 s, sedan tillbaka till menyn
    }
    return 0;
}