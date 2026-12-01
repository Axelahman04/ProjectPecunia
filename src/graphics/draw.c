/*
Purpose:
Draws each frame

Functions:
    draw_blackjack(game)
    draw_ride_the_bus(game)
    draw_menu()
*/

#include "font.h"
#include "card_graphic.h"
#include "deck.h"
#include "bitmap.h"
#include "ride_the_bus.h"
#include "blackjack.h"
#include "common.h"

#define FRAME_WIDTH 320
#define FRAME_HEIGHT 240
#define POKER_COLOR 0x2D

#define COLOR_GOLD   0xF4   
#define COLOR_SHADOW 0x04   
#define COLOR_FELT_D 0x08   
#define COLOR_RED    0xA0   
#define COLOR_BLACK  0x00   
#define COLOR_WHITE  0xFF
#define COLOR_LIGHT_GRAY  0xB6

extern volatile char* CURRENT_BUFFER;

static const int bet_amounts[] = {10, 25, 50, 100, 250, 500, 1000};
#define BET_AMOUNT_COUNT (sizeof(bet_amounts) / sizeof(bet_amounts[0]))

void swap_buffer();

void draw_blank_background(char color){
    for (int i = 0; i < (FRAME_WIDTH * FRAME_HEIGHT); i++)
        CURRENT_BUFFER[i] = color;
}

static int text_width(const char *s, int scale) {
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n * 8 * scale;
}

static void draw_text_centered(int center_x, int y, const char *s, unsigned char color, int scale) {
    int x = center_x - text_width(s, scale) / 2;
    draw_string(x + scale, y + scale, s, COLOR_SHADOW, scale);
    draw_string(x, y, s, color, scale);
}

void draw_react(int x, int y, char color, int scale) {
    if (x < 0 || y < 0) {
        return;
    }

    int position = x + (y * FRAME_WIDTH);

    for (int i = 0; i < scale; i++) {
        for (int r = 0; r < scale; r++) {
            if ((position % 320)  + i > (FRAME_WIDTH - 1) || (position / 320) + r > (FRAME_HEIGHT -1)) {
                continue;
            }

            CURRENT_BUFFER[position + i + (r * FRAME_WIDTH)] = color;
        }
    }
}

void draw_bet_amount(int x, int y, int scale, int* values, int values_count, int selected, int fill){
    char selected_value[12];
    char value_up[12];
    int real_selected = clamp(selected, 0, values_count);

    intToStr(values[real_selected], selected_value);
    intToStr(values[(real_selected + 1) % values_count], value_up);


    draw_bitmap_1bit(SYMBOL(SYMBOL_DIAMOND), x - 22 * scale, y + 15, COLOR_GOLD, scale / 2);
    draw_bitmap_1bit(SYMBOL(SYMBOL_DIAMOND), x + 18 * scale, y + 15, COLOR_GOLD, scale / 2);

    draw_text_centered(x, y + 11, selected_value, COLOR_WHITE, scale);
    draw_text_centered(x, y, value_up, COLOR_LIGHT_GRAY, scale - 1);
    draw_rectangle(18, 6, x - 39, y + 30, fill >= 1 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
    draw_rectangle(18, 6, x - 19, y + 30, fill >= 2 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
    draw_rectangle(18, 6, x + 1, y + 30, fill >= 3 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
    draw_rectangle(18, 6, x + 21, y + 30, fill >= 4 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
}

/*
=========================================================================================
                                    START MENU
=========================================================================================
*/

/*                  GENEREAT AV CLAUDE 2026-11-29                    */
/* PROMPT:     
        Kan du ge mig layouten för en bra start menu, 
        med 2 rektanglar som är knappar 
        (de ska inte fungera, utan allt du gör är enbartvisuellt), 
        ena knappen ska vara för spelet ride the bus, andra för blackjack. 
        Gör det visuellt coolt med de verktyg som redan finns
*/

// Knapp: skugga, guldkant, fyllning, symbol och text.
// Storlek i pixlar: 128 x 56 (64 x 28 rutor i skala 2)
#define MENU_BTN_Y      120
#define MENU_BTN_W      64     // rutor, minst 52
#define MENU_BTN_H      26     // rutor
#define MENU_SCALE      2
#define MENU_BTN_GAP    16     // pixlar mellan knapparna
#define MENU_BTN_STEP   (MENU_BTN_W * MENU_SCALE + MENU_BTN_GAP)

// Antal knappar som visas. Första knappen placeras så att raden blir centrerad.
#define MENU_BTN_COUNT  2
#define MENU_BTN_X0     (160 - (MENU_BTN_COUNT * MENU_BTN_STEP - MENU_BTN_GAP) / 2)


// Knapp med fyra symboler. De första `fill` symbolerna ritas i guld.
// Den valda knappen får en guldkant och en ruter ovanför.
// Alla mått räknas i rutor och multipliceras med scale, så knappen ser
// likadan ut i alla skalor. w måste vara minst 52 (symbolerna tar 44).
static void draw_menu_button(int x, int y, int w, int h, int scale, unsigned char bg, const int suits[4],
                             const char *label, int selected, int fill) {
    unsigned char border = selected ? COLOR_GOLD : COLOR_WHITE;
    int center = x + (w * scale) / 2;
    int text_scale = (scale > 1) ? scale / 2 : 1;

    // Indikator ovanför knappen (8x8 rutor, 2 rutor ovanför): rita om vald, sudda annars
    if (selected)
        draw_bitmap_1bit(SYMBOL(SYMBOL_DIAMOND), center - 4 * scale, y - 10 * scale, COLOR_GOLD, scale);
    else
        draw_rectangle(8, 8, center - 4 * scale, y - 10 * scale, POKER_COLOR, scale, 0);

    draw_rectangle(w,     h,     x + 2 * scale, y + 2 * scale, COLOR_SHADOW, scale, 5);  // skugga
    draw_rectangle(w,     h,     x,             y,             border,       scale, 5);  // kant
    draw_rectangle(w - 2, h - 2, x + scale,     y + scale,     bg,           scale, 4);  // fyllning

    // Fyra symboler: 8 rutor breda med 4 rutors mellanrum = 44 rutor totalt
    for (int i = 0; i < 4; i++) {
        unsigned char color = (i < fill) ? COLOR_GOLD : COLOR_WHITE;
        draw_bitmap_1bit(SYMBOL(suits[i]), center - 22 * scale + i * 12 * scale, y + 5 * scale, color, scale);
    }

    draw_text_centered(center, y + 16 * scale, label, COLOR_WHITE, text_scale);
}

static const int red_suits[4]  = { SYMBOL_HEART, SYMBOL_DIAMOND, SYMBOL_HEART, SYMBOL_DIAMOND };
static const int black_suits[4] = { SYMBOL_SPADE, SYMBOL_CLUB,    SYMBOL_SPADE, SYMBOL_CLUB };

// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_menu_buttons(int choice, int fill) {
    draw_menu_button(MENU_BTN_X0 + 0 * MENU_BTN_STEP, MENU_BTN_Y, MENU_BTN_W, MENU_BTN_H, MENU_SCALE,
        COLOR_RED, red_suits,  "RIDE THE BUS", choice == 0, choice == 0 ? fill : 0);
    draw_menu_button(MENU_BTN_X0 + 1 * MENU_BTN_STEP, MENU_BTN_Y, MENU_BTN_W, MENU_BTN_H, MENU_SCALE,
        COLOR_BLACK, black_suits, "BLACKJACK", choice == 1, choice == 1 ? fill : 0);
    swap_buffer();
}

// Ritar allt som inte ändras: bakgrund, ram, titel, ess och instruktion
static void draw_menu_static(void) {
    draw_blank_background(POKER_COLOR);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  POKER_COLOR, 2, 5);

    // Titel
    draw_text_centered(160, 22, "PECUNIA", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- CASINO -", COLOR_WHITE, 1);

    // Solfjäder med de fyra essen
    Card ace;
    ace.value = 14;
    for (int i = 0; i < 4; i++) {
        ace.suit = i;
        draw_card(118 + i * 22, 70, 2, ace);
    }

    draw_text_centered(160, 204, "PRESS: NEXT   HOLD: SELECT", COLOR_GOLD, 1);
}

// Ritar hela menyn i båda buffertarna, så att bara knapparna
// behöver ritas om efteråt
void draw_menu(int choice) {
    for (int i = 0; i < 2; i++) {
        draw_menu_static();
        draw_menu_buttons(choice, 0);
    }
}

/*
=========================================================================================
                                    RIDE THE BUS
=========================================================================================
*/

#define RIDE_MENU_BTN_Y      200
#define RIDE_MENU_BTN_W      56
#define RIDE_MENU_BTN_H      26
#define RIDE_MENU_SCALE      1
#define RIDE_MENU_BTN_GAP    12
#define RIDE_MENU_BTN_STEP   (RIDE_MENU_BTN_W * RIDE_MENU_SCALE + RIDE_MENU_BTN_GAP)

// Antal knappar som visas. Första knappen placeras så att raden blir centrerad.
#define RIDE_MENU_BTN_COUNT  3
#define RIDE_MENU_BTN_X0     (160 - (RIDE_MENU_BTN_COUNT * RIDE_MENU_BTN_STEP - RIDE_MENU_BTN_GAP) / 2)


// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_ride_menu_buttons(int choice, int fill) {
    draw_menu_button(RIDE_MENU_BTN_X0 + 0 * RIDE_MENU_BTN_STEP, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_RED, red_suits,  "EXIT", choice == 0, choice == 0 ? fill : 0);
    draw_menu_button(RIDE_MENU_BTN_X0 + 1 * RIDE_MENU_BTN_STEP, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_BLACK, black_suits, "BET", choice == 1, choice == 1 ? fill : 0);
    draw_menu_button(RIDE_MENU_BTN_X0 + 2 * RIDE_MENU_BTN_STEP, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_RED, red_suits, "START", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

static void draw_ride_menu_static(int balance) {
    draw_blank_background(POKER_COLOR);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  POKER_COLOR, 2, 5);

    draw_text_centered(160, 22, "RIDE THE BUS", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BALANCE -", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(balance, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

void draw_ride_menu(int choice, int balance) {
    for (int i = 0; i < 2; i++) {
        draw_ride_menu_static(balance);
        draw_ride_menu_buttons(choice, 0);
    }
}

/*
=========================================================================================
                                    BLACKJACK
=========================================================================================
*/

#define BLACKJACK_MENU_BTN_Y      200
#define BLACKJACK_MENU_BTN_W      56     // rutor, minst 52
#define BLACKJACK_MENU_BTN_H      26     // rutor
#define BLACKJACK_MENU_SCALE      1
#define BLACKJACK_MENU_BTN_GAP    12     // pixlar mellan knapparna
#define BLACKJACK_MENU_BTN_STEP   (BLACKJACK_MENU_BTN_W * BLACKJACK_MENU_SCALE + BLACKJACK_MENU_BTN_GAP)

// Antal knappar som visas. Första knappen placeras så att raden blir centrerad.
#define BLACKJACK_MENU_BTN_COUNT  3
#define BLACKJACK_MENU_BTN_X0     (160 - (BLACKJACK_MENU_BTN_COUNT * BLACKJACK_MENU_BTN_STEP - BLACKJACK_MENU_BTN_GAP) / 2)

#define BLACKJACK_PLAYING_BTN_COUNT  2
#define BLACKJACK_PLAYING_BTN_X0     (160 - (BLACKJACK_PLAYING_BTN_COUNT * BLACKJACK_MENU_BTN_STEP - BLACKJACK_MENU_BTN_GAP) / 2)


// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_blackjack_menu_buttons(int choice, int fill) {
    draw_menu_button(BLACKJACK_MENU_BTN_X0 + 0 * BLACKJACK_MENU_BTN_STEP, BLACKJACK_MENU_BTN_Y, BLACKJACK_MENU_BTN_W, BLACKJACK_MENU_BTN_H, BLACKJACK_MENU_SCALE, 
        COLOR_RED, red_suits,  "EXIT", choice == 0, choice == 0 ? fill : 0);
    draw_menu_button(BLACKJACK_MENU_BTN_X0 + 1 * BLACKJACK_MENU_BTN_STEP, BLACKJACK_MENU_BTN_Y, BLACKJACK_MENU_BTN_W, BLACKJACK_MENU_BTN_H, BLACKJACK_MENU_SCALE, 
        COLOR_BLACK, black_suits, "BET", choice == 1, choice == 1 ? fill : 0);
    draw_menu_button(BLACKJACK_MENU_BTN_X0 + 2 * BLACKJACK_MENU_BTN_STEP, BLACKJACK_MENU_BTN_Y, BLACKJACK_MENU_BTN_W, BLACKJACK_MENU_BTN_H, BLACKJACK_MENU_SCALE, 
        COLOR_RED, red_suits, "START", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

void draw_blackjack_bet_amount(int choice, int fill) {
    draw_rectangle(80, 40, 120, 82, POKER_COLOR, 1, 0);
    draw_bet_amount(160, 82, 2, bet_amounts, BET_AMOUNT_COUNT, choice, fill);
    swap_buffer();
}

static void draw_blackjack_menu_static(int balance) {
    draw_blank_background(POKER_COLOR);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  POKER_COLOR, 2, 5);

    draw_text_centered(160, 22, "BLACKJACK", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BALANCE -", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(balance, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

void draw_blackjack_menu(int choice, int balance) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_menu_static(balance);
        draw_bet_amount(160, 82, 2, bet_amounts, BET_AMOUNT_COUNT, -1, 0);
        draw_blackjack_menu_buttons(choice, 0);
    }
}


static void draw_blackjack_playing_static(int bet_amount) {
    draw_blank_background(POKER_COLOR);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  POKER_COLOR, 2, 5);

    draw_text_centered(160, 22, "BLACKJACK", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BET AMOUNT -", COLOR_WHITE, 1);

    draw_text_centered(160, 82, "DEALERS HAND", COLOR_WHITE, 1);

    draw_text_centered(160, 172, "YOUR HAND", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(bet_amount, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

void draw_blackjack_playing_cards(struct blackjack* game) {
    draw_rectangle(200, 78, 60, 92, POKER_COLOR, 1, 0);
    int scale = 2;

    int width = (10 * scale) + (2 * scale);

    for (int d = 0; d < game->dealer_pointer; d++) {
        draw_card((160 - (width * game->dealer_pointer) / 2) + (24 * d), 94, scale, game->dealer_hand[d]);
    };

    for (int p = 0; p < game->player_pointer; p++) {
        draw_card((160 - (width * game->player_pointer) / 2) + (24 * p), 140, scale, game->player_hand[p]);
    };

    swap_buffer();
}

void draw_blackjack_playing_buttons(int choice, int fill) {
    draw_menu_button(BLACKJACK_PLAYING_BTN_X0 + 0 * BLACKJACK_MENU_BTN_STEP, BLACKJACK_MENU_BTN_Y, BLACKJACK_MENU_BTN_W, BLACKJACK_MENU_BTN_H, BLACKJACK_MENU_SCALE, 
        COLOR_RED, red_suits,  "HIT", choice == 0, choice == 0 ? fill : 0);
    draw_menu_button(BLACKJACK_PLAYING_BTN_X0 + 1 * BLACKJACK_MENU_BTN_STEP, BLACKJACK_MENU_BTN_Y, BLACKJACK_MENU_BTN_W, BLACKJACK_MENU_BTN_H, BLACKJACK_MENU_SCALE, 
        COLOR_BLACK, black_suits, "STAND", choice == 1, choice == 1 ? fill : 0);

    swap_buffer();
}


void draw_blackjack_playing(int choice, struct blackjack* game) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_playing_static(game->bet_amount);
        draw_blackjack_playing_buttons(choice, 0);
    }
}


#define BLACKJACK_END_BTN_Y      120
#define BLACKJACK_END_BTN_W      64     // rutor, minst 52
#define BLACKJACK_END_BTN_H      26     // rutor
#define BLACKJACK_END_SCALE      2
#define BLACKJACK_END_BTN_GAP    16     // pixlar mellan knapparna
#define BLACKJACK_END_BTN_STEP   (BLACKJACK_END_BTN_W * BLACKJACK_END_SCALE + BLACKJACK_END_BTN_GAP)

// Antal knappar som visas. Första knappen placeras så att raden blir centrerad.
#define BLACKJACK_END_BTN_COUNT  1
#define BLACKJACK_END_BTN_X0     (160 - (BLACKJACK_END_BTN_COUNT * BLACKJACK_END_BTN_STEP - BLACKJACK_END_BTN_GAP) / 2)


void draw_blackjack_end_static(int bet_amount, int end_state, float bet_multiplier) {
    draw_blank_background(POKER_COLOR);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  POKER_COLOR, 2, 5);

    char betStr[32];

    switch (end_state) {
        case 0:
            draw_text_centered(160, 22, "YOU LOST :(", COLOR_GOLD, 3);
            betStr[0] = '-';
            break;
        case 1:
            draw_text_centered(160, 22, "YOU WON!", COLOR_GOLD, 3);
            betStr[0] = '+';
            break;    
        case 2:
            draw_text_centered(160, 22, "IT'S A DRAW", COLOR_GOLD, 3);
            betStr[0] = '+';
            break;
    }
    betStr[1] = ' ';

    intToStr(bet_amount * bet_multiplier,  betStr + 2);
    draw_text_centered(160, 62, betStr, COLOR_WHITE, 3);
}

void draw_blackjack_end_buttons(int choice, int fill) {
    draw_menu_button(BLACKJACK_END_BTN_X0 + 0 * BLACKJACK_END_BTN_STEP, BLACKJACK_END_BTN_Y, BLACKJACK_END_BTN_W, BLACKJACK_END_BTN_H, BLACKJACK_END_SCALE, 
        COLOR_RED, red_suits,  "OK", choice == 0, choice == 0 ? fill : 0);

    swap_buffer();
}

void draw_blackjack_end(int choice, struct blackjack* game, int end_state, float bet_multiplier) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_end_static(game->bet_amount, end_state, bet_multiplier);
        draw_blackjack_end_buttons(choice, 0);
    }
}