#include "font.h"
#include "card_graphic.h"
#include "deck.h"
#include "bitmap.h"
#include "ride_the_bus.h"
#include "blackjack.h"
#include "common.h"
#include "money.h"

/*
=========================================================================================
                                    GENERAL SETTINGS
=========================================================================================
*/

#define FRAME_WIDTH 320
#define FRAME_HEIGHT 240

#define COLOR_POKER 0x2D
#define COLOR_GOLD 0xF4   
#define COLOR_SHADOW 0x04   
#define COLOR_FELT 0x08   
#define COLOR_RED 0xA0   
#define COLOR_BLACK 0x00   
#define COLOR_WHITE 0xFF
#define COLOR_LIGHT_GRAY 0xB6

extern volatile char* CURRENT_BUFFER;

static const int red_suits[4]  = { SYMBOL_HEART, SYMBOL_DIAMOND, SYMBOL_HEART, SYMBOL_DIAMOND };
static const int black_suits[4] = { SYMBOL_SPADE, SYMBOL_CLUB,    SYMBOL_SPADE, SYMBOL_CLUB };

/*
=========================================================================================
                                    GENERAL FUNCTIONS
=========================================================================================
*/
void swap_buffer();

/*
Author: Axel Åhman
Clears one buffer with any color
*/
void draw_blank_background(char color){
    for (int i = 0; i < (FRAME_WIDTH * FRAME_HEIGHT); i++)
        CURRENT_BUFFER[i] = color;
}

/*
Author: Axel Åhman 
Determins the pixel width of a string
*/
static int text_width(const char *s, int scale) {
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n * 8 * scale;
}

/*
Author: Axel Åhman 
Draws text with a centered origin for ease of use
*/
static void draw_text_centered(int center_x, int y, const char *s, unsigned char color, int scale) {
    int x = center_x - text_width(s, scale) / 2;
    draw_string(x + scale, y + scale, s, COLOR_SHADOW, scale);
    draw_string(x, y, s, color, scale);
}

/*
Author: Axel Åhman
Draws the background border around the screen
*/
void draw_background_border(char color_outline, char color_border, char color_background) {
    draw_rectangle(156, 116, 4, 4, color_outline, 2, 6);
    draw_rectangle(154, 114, 6, 6, color_border, 2, 6);
    draw_rectangle(152, 112, 8, 8, color_background, 2, 5);
}

/*
Author: Claude
Prompt:
        Bad om en estetisk knapp, enbart visuell, ingen "knapp" funktionallitet
Context:
        Denna fil, bitmap, Card Graphics 
*/

static void draw_button(int x, int y, int w, int h, int scale, unsigned char bg, const int suits[4],
                             const char *label, int selected, int fill) {
    unsigned char border = selected ? COLOR_GOLD : COLOR_WHITE;
    int center = x + (w * scale) / 2;
    int text_scale = (scale > 1) ? scale / 2 : 1;

    // Indikator ovanför knappen (8x8 rutor, 2 rutor ovanför): rita om vald, sudda annars
    if (selected)
        draw_bitmap(SYMBOL(SYMBOL_DIAMOND), center - 4 * scale, y - 10 * scale, COLOR_GOLD, scale);
    else
        draw_rectangle(8, 8, center - 4 * scale, y - 10 * scale, COLOR_POKER, scale, 0);

    draw_rectangle(w,     h,     x + 2 * scale, y + 2 * scale, COLOR_SHADOW, scale, 5);  // skugga
    draw_rectangle(w,     h,     x,             y,             border,       scale, 5);  // kant
    draw_rectangle(w - 2, h - 2, x + scale,     y + scale,     bg,           scale, 4);  // fyllning

    // Fyra symboler: 8 rutor breda med 4 rutors mellanrum = 44 rutor totalt
    for (int i = 0; i < 4; i++) {
        unsigned char color = (i < fill) ? COLOR_GOLD : COLOR_WHITE;
        draw_bitmap(SYMBOL(suits[i]), center - 22 * scale + i * 12 * scale, y + 5 * scale, color, scale);
    }

    draw_text_centered(center, y + 16 * scale, label, COLOR_WHITE, text_scale);
}

/*
Author: Axel Åhman
Draws an ace spread from a start position
*/
void draw_ace_spread(int start_x, int start_y){
    Card ace;
    ace.value = 14;
    ace.hidden = 0;
    for (int i = 0; i < 4; i++) {
        ace.suit = i;
        draw_card(start_x + i * 22, start_y, 2, ace);
    }
}

/*
Author: Anton Lennström
Draws bet amount for bet screen
*/
void draw_bet_amount(int x, int y, int scale, const int* values, int values_count, int selected, int fill){
    char selected_value[12];
    char value_up[12];
    int real_selected = clamp(selected, 0, values_count);

    intToStr(values[real_selected], selected_value);
    intToStr(values[(real_selected + 1) % values_count], value_up);


    draw_bitmap(SYMBOL(SYMBOL_DIAMOND), x - 22 * scale, y + 15, COLOR_GOLD, scale / 2);
    draw_bitmap(SYMBOL(SYMBOL_DIAMOND), x + 18 * scale, y + 15, COLOR_GOLD, scale / 2);

    draw_text_centered(x, y + 11, selected_value, COLOR_WHITE, scale);
    draw_text_centered(x, y, value_up, COLOR_LIGHT_GRAY, scale - 1);
    draw_rectangle(18, 6, x - 39, y + 30, fill >= 1 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
    draw_rectangle(18, 6, x - 19, y + 30, fill >= 2 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
    draw_rectangle(18, 6, x + 1, y + 30, fill >= 3 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
    draw_rectangle(18, 6, x + 21, y + 30, fill >= 4 ? COLOR_GOLD : COLOR_WHITE, 1, 3);
}

/*
=========================================================================================
                                  BET MENU  
=========================================================================================
*/
#define BET_MENU_BTN_Y 200
#define BET_MENU_BTN_W 56
#define BET_MENU_BTN_H 26
#define BET_MENU_SCALE 1
#define BET_MENU_BTN_GAP 12
#define BET_MENU_BTN_STEP (BET_MENU_BTN_W * BET_MENU_SCALE + BET_MENU_BTN_GAP)

#define BET_MENU_BTN_COUNT 3
#define BET_MENU_BTN_X0 (160 - (BET_MENU_BTN_COUNT * BET_MENU_BTN_STEP - BET_MENU_BTN_GAP) / 2)

/*
Author: Axel Åhamn
Draws and updates the "state" of the 3 buttons in bet menu and updates buffer 
*/
void draw_bet_menu_buttons(int choice, int fill) {
    draw_button(BET_MENU_BTN_X0 + 0 * BET_MENU_BTN_STEP, BET_MENU_BTN_Y, BET_MENU_BTN_W, BET_MENU_BTN_H, BET_MENU_SCALE, 
        COLOR_RED, red_suits,  "EXIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(BET_MENU_BTN_X0 + 1 * BET_MENU_BTN_STEP, BET_MENU_BTN_Y, BET_MENU_BTN_W, BET_MENU_BTN_H, BET_MENU_SCALE, 
        COLOR_BLACK, black_suits, "BET", choice == 1, choice == 1 ? fill : 0);
    draw_button(BET_MENU_BTN_X0 + 2 * BET_MENU_BTN_STEP, BET_MENU_BTN_Y, BET_MENU_BTN_W, BET_MENU_BTN_H, BET_MENU_SCALE, 
        COLOR_RED, red_suits, "START", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

/*
Author: Anton Lennström & Axel Åhman
Handels bet amount text on screen
*/
void draw_game_bet_amount(int choice, int fill) {
    draw_rectangle(80, 40, 120, 82, COLOR_POKER, 1, 0);
    draw_bet_amount(160, 82, 2, bet_values, BET_VALUES_COUNT, choice, fill);
    swap_buffer();
}

/*
Author: Anton Lennström
Handles the static (non changing between frames) elements of bet menu
*/
static void draw_bet_menu_static(int balance, int game_type) {
    draw_blank_background(COLOR_POKER);

    draw_background_border(COLOR_FELT, COLOR_GOLD, COLOR_POKER);

    draw_text_centered(160, 22, game_type ? "BLACKJACK" : "RIDE THE BUS", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BALANCE -", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(balance, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

/*
Author: Anton Lennström & Axel Åhman
Handles displaying of bet menu
*/
void draw_bet_menu(int choice, int balance, int start_bet, int game_type) {
    for (int i = 0; i < 2; i++) {
        draw_bet_menu_static(balance, game_type);
        draw_bet_amount(160, 82, 2, bet_values, BET_VALUES_COUNT, start_bet, 0);
        draw_bet_menu_buttons(choice, 0);
    }
}

/*
=========================================================================================
                                    MAIN MENU
=========================================================================================
*/
//Offset and size settings
#define MAIN_MENU_BTN_Y 120
#define MAIN_MENU_BTN_W 64
#define MAIN_MENU_BTN_H 26
#define MAIN_MENU_SCALE 2
#define MAIN_MENU_BTN_GAP 16 
#define MAIN_MENU_BTN_STEP (MAIN_MENU_BTN_W * MAIN_MENU_SCALE + MAIN_MENU_BTN_GAP)

#define MAIN_MENU_BTN_COUNT 2
#define MAIN_MENU_BTN_X0 (160 - (MAIN_MENU_BTN_COUNT * MAIN_MENU_BTN_STEP - MAIN_MENU_BTN_GAP) / 2)

/*
Author: Anton Lennström
Draws and updates the "state" of the 2 buttons in the main menu and updates buffer 
*/
void draw_menu_buttons(int choice, int fill) {
    draw_button(MAIN_MENU_BTN_X0 + 0 * MAIN_MENU_BTN_STEP, MAIN_MENU_BTN_Y, MAIN_MENU_BTN_W, MAIN_MENU_BTN_H, MAIN_MENU_SCALE,
        COLOR_RED, red_suits,  "RIDE THE BUS", choice == 0, choice == 0 ? fill : 0);
    draw_button(MAIN_MENU_BTN_X0 + 1 * MAIN_MENU_BTN_STEP, MAIN_MENU_BTN_Y, MAIN_MENU_BTN_W, MAIN_MENU_BTN_H, MAIN_MENU_SCALE,
        COLOR_BLACK, black_suits, "BLACKJACK", choice == 1, choice == 1 ? fill : 0);
    swap_buffer();
}

/*
Author: Anton Lennström
Handles the static (non changing between frames) elements of main menu
*/
static void draw_main_menu_static() {

    draw_blank_background(COLOR_POKER);

    draw_background_border(COLOR_FELT, COLOR_GOLD, COLOR_POKER);

    draw_text_centered(160, 22, "PECUNIA", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- CASINO -", COLOR_WHITE, 1);

    draw_ace_spread(118, 70);

    draw_text_centered(160, 204, "PRESS: NEXT   HOLD: SELECT", COLOR_GOLD, 1);
}

/*
Author: Anton Lennström & Axel Åhman
Handles displaying of bet menu
*/
void draw_main_menu(int choice) {
    for (int i = 0; i < 2; i++) {
        draw_main_menu_static();
        draw_menu_buttons(choice, 0);
    }
}

/*
=========================================================================================
                                    RIDE THE BUS
=========================================================================================

SETINGS FOR BUTTONS FOR THE DIFFERENT ROUNDS AND ENDING
*/

//ROUND 1-3 BUTTONS SETTINGS
#define RIDE_ROUND_BTN_Y 200
#define RIDE_ROUND_BTN_W 56
#define RIDE_ROUND_BTN_H 26
#define RIDE_ROUND_SCALE 1
#define RIDE_ROUND_BTN_GAP 12
#define RIDE_ROUND_BTN_STEP (RIDE_ROUND_BTN_W * RIDE_ROUND_SCALE + RIDE_ROUND_BTN_GAP)
#define RIDE_ROUND_BTN_COUNT 3
#define RIDE_ROUND_BTN_X0 (160 - (RIDE_ROUND_BTN_COUNT * RIDE_ROUND_BTN_STEP - RIDE_ROUND_BTN_GAP) / 2)

//ROUND 4 BUTTONS SETTINGS
#define RIDE_ROUND4_BTN_Y 200
#define RIDE_ROUND4_BTN_W 50
#define RIDE_ROUND4_BTN_H 26
#define RIDE_ROUND4_SCALE 1
#define RIDE_ROUND4_BTN_GAP 12
#define RIDE_ROUND4_BTN_STEP (RIDE_ROUND4_BTN_W * RIDE_ROUND4_SCALE + RIDE_ROUND4_BTN_GAP)
#define RIDE_ROUND4_BTN_COUNT 5
#define RIDE_ROUND4_BTN_X0 (160 - (RIDE_ROUND4_BTN_COUNT * RIDE_ROUND4_BTN_STEP - RIDE_ROUND4_BTN_GAP) / 2)

//END BUTTONS SETTINGS
#define RIDE_END_BTN_Y 200
#define RIDE_END_BTN_W 56
#define RIDE_END_BTN_H 26
#define RIDE_END_SCALE 1
#define RIDE_END_BTN_GAP 12
#define RIDE_END_BTN_STEP (RIDE_END_BTN_W * RIDE_END_SCALE + RIDE_END_BTN_GAP)
#define RIDE_END_BTN_COUNT 1
#define RIDE_END_BTN_X0 (160 - (RIDE_END_BTN_COUNT * RIDE_END_BTN_STEP - RIDE_END_BTN_GAP) / 2)

/*
Author: Axel Åhman
Draws all active cards on the screen utilizing the draw_card function from card_graphics.c
*/
void draw_ride_playing_cards(struct ride_the_bus* game){
    //Card placement settings
    int card_size = 4;
    int start_x = 32;
    int offset_x = 72;
    int start_y = 100;
    int offset_y = 0;

    //Loop through and draw all the active cards
    for(int i = 0; i < game->drawn_cards; i++){
        draw_card(start_x + (i * offset_x), start_y + (i * offset_y), card_size, game->cards[i]);
    }
}

/*
Author: Axel Åhman
Draws background, border, game title
and current bet amount along with multiplier for guessing correct this round
*/
static void draw_ride_static(struct ride_the_bus *game) {
    draw_blank_background(COLOR_POKER);

    //Border around the game
    draw_background_border(COLOR_FELT, COLOR_GOLD, COLOR_POKER);

    //Title of game
    draw_text_centered(160, 22, "RIDE THE BUS", COLOR_GOLD, 3);

    //Display bet amount multiplied by current multiplier (displays how much is at stake)
    draw_text_centered(160, 52, "- BET AMOUNT -", COLOR_WHITE, 1);
    char currentBetStr[12];
    int currentBet = game->bet_amount * game->multiplier;
    intToStr(currentBet, currentBetStr);
    draw_text_centered(160, 62, currentBetStr, COLOR_WHITE, 1);

    const char *multiplier_text = "";

    //Change multiplier text based on which round is active, 
    //this does not effect the actual multiplier
    switch(game->round){
        case 1:
            multiplier_text = "2X";
            break;
        case 2:
            multiplier_text = "3X";
            break;
        case 3:
            multiplier_text = "4X";
            break;
        case 4:
            multiplier_text = "20X";
            break;
    }

    //Display the multiplier
    draw_text_centered(160, 76, multiplier_text, COLOR_GOLD, 2);
}

/*
Author: Axel Åhman
Draws background, border, display WIN or LOSE, 
along with balance change (eg. +500, or -25)
*/
static void draw_ride_end_static(struct ride_the_bus *game) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_background_border(COLOR_FELT, COLOR_GOLD, COLOR_POKER);

    char currentBetStr[12];
    if(game->win == 1){
        int currentBet = game->bet_amount * (game->multiplier - 1);
        intToStr(currentBet, currentBetStr);
        draw_text_centered(160, 22, "YOU WIN", COLOR_GOLD, 3);
        draw_text_centered(130, 60, "+", COLOR_WHITE, 2);
        draw_text_centered(190, 60, currentBetStr, COLOR_WHITE, 2);
    } else {
        intToStr(game->bet_amount, currentBetStr);
        draw_text_centered(160, 22, "- YOU LOSE -", COLOR_GOLD, 3);
        draw_text_centered(130, 60, "-", COLOR_WHITE, 2);
        draw_text_centered(190, 60, currentBetStr, COLOR_WHITE, 2);
    }
}

/*
Author: Axel Åhman
Utilized for round 1,2,3 and changes the text on the buttons
depending on what choice is to be made.
*/
void draw_ride_round_buttons(int choice, int fill, int round){

    const char *btn1_text = "";
    const char *btn2_text = "";

    switch(round){
        case 1:
            btn1_text = "RED";
            btn2_text = "BLACK";
            break;
        case 2:
            btn1_text = "LOWER";
            btn2_text = "HIGHER";
            break;
        case 3:
            btn1_text = "INSIDE";
            btn2_text = "OUTSIDE";
            break;
    }

    draw_button(RIDE_ROUND_BTN_X0 + 0 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_BLACK, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 1 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, black_suits, btn1_text, choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 2 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_BLACK, red_suits, btn2_text, choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

/*
Author: Axel Åhman
Helper functions to pass round number into draw_ride_buttons
*/
void draw_ride_round1_buttons(int choice, int fill){
    draw_ride_round_buttons(choice, fill, 1);
}
void draw_ride_round2_buttons(int choice, int fill){
    draw_ride_round_buttons(choice, fill, 2);
}
void draw_ride_round3_buttons(int choice, int fill){
    draw_ride_round_buttons(choice, fill, 3);
}

/*
Author: Axel Åhman
Draws the round 4 buttons with appropriate labeling
*/
void draw_ride_round4_buttons(int choice, int fill){
    draw_button(RIDE_ROUND4_BTN_X0 + 0 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 1 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_BLACK, black_suits, "CLUB", choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 2 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits, "DIAMOND", choice ==2, choice == 2 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 3 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits, "HEART", choice ==3, choice == 3 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 4 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_BLACK, red_suits, "SPADE", choice ==4, choice == 4 ? fill : 0);
    swap_buffer();
}

/*
Author: Axel Åhman
Helper function to determine which buttons to draw based on round number.
*/
void draw_ride_current_buttons(int round, int choice, int fill) {
    if (round == 4){
        draw_ride_round4_buttons(choice, fill); 
    } else {
        draw_ride_round_buttons(choice, fill, round); 
    }
}

/*
Author: Axel Åhman
Draws the buttons for end screen.
*/
void draw_ride_end_buttons(int choice, int fill){
    draw_button(RIDE_END_BTN_X0 + 0 * RIDE_END_BTN_STEP, RIDE_END_BTN_Y, RIDE_END_BTN_W, RIDE_END_BTN_H, RIDE_END_SCALE, 
        COLOR_RED, red_suits,  "OK", choice == 0, choice == 0 ? fill : 0);
    swap_buffer();
}

/*
Author: Axel Åhman
Draws everything for the end screen to both buffers. 
*/
void draw_ride_end(struct ride_the_bus * game){
    for (int i = 0; i < 2; i++) {
    draw_ride_end_static(game);
    draw_ride_playing_cards(game);
    draw_ride_end_buttons(1, 1);
    }
}

/*
Author: Axel Åhman
Draws the current state of ride the bus game, 
used in every instance (updating cards, round etc) except for drawing end screen.
*/
void draw_ride_game(struct ride_the_bus *game, int choice) {
    for (int i = 0; i < 2; i++) {
        draw_ride_static(game);
        draw_ride_playing_cards(game);
        draw_ride_current_buttons(game->round, choice, 0);
    }
}

/*
=========================================================================================
                                    BLACKJACK
=========================================================================================
*/

// General button settings for blackjack
#define BLACKJACK_BTN_Y 200
#define BLACKJACK_BTN_W 56
#define BLACKJACK_BTN_H 26
#define BLACKJACK_SCALE 1
#define BLACKJACK_BTN_GAP 12
#define BLACKJACK_BTN_STEP (BLACKJACK_BTN_W * BLACKJACK_SCALE + BLACKJACK_BTN_GAP)

#define BLACKJACK_PLAYING_BTN_COUNT 2
#define BLACKJACK_PLAYING_BTN_X0 (160 - (BLACKJACK_PLAYING_BTN_COUNT * BET_MENU_BTN_STEP - BET_MENU_BTN_GAP) / 2)

#define BLACKJACK_END_BTN_COUNT 1
#define BLACKJACK_END_BTN_X0 (160 - (BLACKJACK_END_BTN_COUNT * BET_MENU_BTN_STEP - BET_MENU_BTN_GAP) / 2)


/*
Author: Anton Lennström
Handles the static (non changing between frames) elements of main menu
*/
static void draw_blackjack_playing_static(int bet_amount) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_background_border(COLOR_FELT, COLOR_GOLD, COLOR_POKER);

    draw_text_centered(160, 22, "BLACKJACK", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BET AMOUNT -", COLOR_WHITE, 1);

    draw_text_centered(160, 82, "DEALERS HAND", COLOR_WHITE, 1);

    draw_text_centered(160, 172, "YOUR HAND", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(bet_amount, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

/*
Author: Anton Lennström
Handles the static (non changing between frames) elements of main menu
*/
void draw_blackjack_playing_cards(struct blackjack* game, int update_buffer) {
    draw_rectangle(200, 78, 60, 92, COLOR_POKER, 1, 0);
    int scale = 2;

    int width = (10 * scale) + (2 * scale);

    for (int d = 0; d < game->dealer_pointer; d++) {
        draw_card((160 - (width * game->dealer_pointer) / 2) + (24 * d), 94, scale, game->dealer_hand[d]);
    };

    for (int p = 0; p < game->player_pointer; p++) {
        draw_card((160 - (width * game->player_pointer) / 2) + (24 * p), 140, scale, game->player_hand[p]);
    };

    if(update_buffer)
        swap_buffer();
}

/*
Author: Anton Lennström
Draws and updates the "state" of the 2 buttons in blackjack playing menu and updates buffer 
*/
void draw_blackjack_playing_buttons(int choice, int fill) {
    draw_button(BLACKJACK_PLAYING_BTN_X0 + 0 * BET_MENU_BTN_STEP, BET_MENU_BTN_Y, BET_MENU_BTN_W, BET_MENU_BTN_H, BET_MENU_SCALE, 
        COLOR_RED, red_suits,  "HIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(BLACKJACK_PLAYING_BTN_X0 + 1 * BET_MENU_BTN_STEP, BET_MENU_BTN_Y, BET_MENU_BTN_W, BET_MENU_BTN_H, BET_MENU_SCALE, 
        COLOR_BLACK, black_suits, "STAND", choice == 1, choice == 1 ? fill : 0);

    swap_buffer();
}

/*
Author: Anton Lennström & Axel Åhman
Handles displaying of blackjack playing menu
*/
void draw_blackjack_playing(int choice, struct blackjack* game) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_playing_static(game->bet_amount);
        draw_blackjack_playing_buttons(choice, 0);
    }
}

/*
Author: Anton Lennström
Handles the static (non changing between frames) elements of main menu
*/
void draw_blackjack_end_static(int bet_amount, int end_state, float bet_multiplier) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_background_border(COLOR_FELT, COLOR_GOLD, COLOR_POKER);

    draw_text_centered(160, 82, "DEALERS HAND", COLOR_WHITE, 1);

    draw_text_centered(160, 172, "YOUR HAND", COLOR_WHITE, 1);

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
    draw_text_centered(160, 52, betStr, COLOR_WHITE, 2);
}

/*
Author: Anton Lennström
Draws and updates the "state" of the 2 buttons in blackjack end menu and updates buffer 
*/
void draw_blackjack_end_buttons(int choice, int fill) {
    draw_button(BLACKJACK_END_BTN_X0 + 0 * BET_MENU_BTN_STEP, BET_MENU_BTN_Y, BET_MENU_BTN_W, BET_MENU_BTN_H, BET_MENU_SCALE, 
        COLOR_RED, red_suits,  "OK", choice == 0, choice == 0 ? fill : 0);

    swap_buffer();
}

/*
Author: Anton Lennström & Axel Åhman
Handles displaying of blackjack end menu
*/
void draw_blackjack_end(int choice, struct blackjack* game, int end_state, float bet_multiplier) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_end_static(game->bet_amount, end_state, bet_multiplier);
        draw_blackjack_playing_cards(game, 0);
        draw_blackjack_end_buttons(choice, 0);
    }
}

/*
Author: Anton Lennström
Only for testing, displays what the average from test_randomness
*/
void draw_randomness_test(){
    int average = test_randomness();

    char betStr[32];
    
    intToStr(average, betStr);
    draw_text_centered(100, 100, betStr, 0xFF, 4);
    swap_buffer();
}