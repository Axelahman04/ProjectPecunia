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

extern volatile char* CURRENT_BUFFER;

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

static void draw_text_centered(int center_x, int y, const char *s,
                               unsigned char color, int scale) {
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

void test_draw(char color, Card card) {
    draw_blank_background(POKER_COLOR);
    draw_string(10, 10, "GAME", color, 1);

    draw_card(100, 100, 2, card);

    swap_buffer();
}

void draw_ride_the_bus(struct ride_the_bus *game) {

    draw_blank_background(POKER_COLOR);

    int x_offset = 50;
    int balance = get_ride_the_bus_balance();

    draw_string(100, 10, "RIDE THE BUS", 0xFF, 2);
    draw_string(100, 30, "BALANCE", 0xFF, 2);
    draw_string(140, 30, balance, 0xFF, 2);

    for(int i = 0; i < game->drawn_cards; i++){
        draw_card(50 + (i+1) * x_offset, 100, 1, game->cards[i]);
    }

    swap_buffer();
}

void draw_blackjack() {
    draw_string(100, 10, "BLACK JACK", 0xFF, 2);
}

/*---------------------------- Startmeny ----------------------------*/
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
#define MENU_BTN_LEFT_X  24
#define MENU_BTN_RIGHT_X 168
#define MENU_BTN_W      64
#define MENU_BTN_H      26
#define MENU_SCALE      2

// Knapp med fyra symboler. De första `fill` symbolerna ritas i guld.
// Den valda knappen får en vit kant och en ruter ovanför.
static void draw_menu_button(int x, int y, int w, int h, int scale, unsigned char bg, const int suits[4],
                             const char *label, int selected, int fill) {
    unsigned char border = selected ? COLOR_GOLD : COLOR_WHITE;
    int center = x + (w * scale) / 2;

    // Indikator ovanför knappen: rita den om knappen är vald, sudda annars
    if (selected)
        draw_bitmap_1bit(SYMBOL(SYMBOL_DIAMOND), center - 8, y - 20, COLOR_GOLD, 2);
    else
        draw_rectangle(8, 8, center - 8, y - 20, POKER_COLOR, 2, 0);

    draw_rectangle(w, h, x + 4, y + 4, COLOR_SHADOW, scale, 5);  // skugga
    draw_rectangle(w, h, x,     y,     border,      scale, 5);  // kant
    draw_rectangle(w - 2, h - 2, x + 2, y + 2, bg,          scale, 4);  // fyllning

    // Fyra symboler: 16 px breda med 8 px mellanrum = 88 px totalt
    for (int i = 0; i < 4; i++) {
        unsigned char color = (i < fill) ? COLOR_GOLD : COLOR_WHITE;
        draw_bitmap_1bit(SYMBOL(suits[i]), center - 44 + i * 24, y + 10, color, scale);
    }

    draw_text_centered(center, y + 34, label, COLOR_WHITE, scale / 2);
}

static const int ride_suits[4]  = { SYMBOL_HEART, SYMBOL_DIAMOND, SYMBOL_HEART, SYMBOL_DIAMOND };
static const int black_suits[4] = { SYMBOL_SPADE, SYMBOL_CLUB,    SYMBOL_SPADE, SYMBOL_CLUB };

// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_menu_buttons(int choice, int fill) {
    draw_menu_button(MENU_BTN_LEFT_X,  MENU_BTN_Y, MENU_BTN_W, MENU_BTN_H, MENU_SCALE, 
        COLOR_RED, ride_suits,  "RIDE THE BUS", choice == 0, choice == 0 ? fill : 0);
    draw_menu_button(MENU_BTN_RIGHT_X, MENU_BTN_Y, MENU_BTN_W, MENU_BTN_H, MENU_SCALE, 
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

#define RIDE_MENU_BTN_Y      120
#define RIDE_MENU_BTN_LEFT_X  24
#define RIDE_MENU_BTN_MIDDLE_X 96
#define RIDE_MENU_BTN_RIGHT_X 168
#define RIDE_MENU_BTN_W      64
#define RIDE_MENU_BTN_H      26
#define RIDE_MENU_SCALE      1


// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_ride_menu_buttons(int choice, int fill) {
    draw_menu_button(RIDE_MENU_BTN_LEFT_X,  RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_RED, ride_suits,  "EXIT", choice == 0, choice == 0 ? fill : 0);
    draw_menu_button(RIDE_MENU_BTN_MIDDLE_X, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_BLACK, black_suits, "BET:", choice == 1, choice == 1 ? fill : 0);
    draw_menu_button(RIDE_MENU_BTN_RIGHT_X, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_BLACK, black_suits, "START", choice ==2, choice == 2 ? fill : 0);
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

    char* balanceStr; 
    intToStr(balance, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

void draw_ride_menu(int choice, int balance) {
    for (int i = 0; i < 2; i++) {
        draw_ride_menu_static(balance);
        swap_buffer();
        draw_ride_menu_buttons(choice, 0);
    }
}