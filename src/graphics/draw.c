#include "font.h"
#include "card_graphic.h"
#include "deck.h"
#include "bitmap.h"
#include "ride_the_bus.h"
#include "blackjack.h"
#include "common.h"

#define FRAME_WIDTH 320
#define FRAME_HEIGHT 240

#define COLOR_POKER 0x2D
#define COLOR_GOLD 0xF4   
#define COLOR_SHADOW 0x04   
#define COLOR_FELT_D 0x08   
#define COLOR_RED 0xA0   
#define COLOR_BLACK 0x00   
#define COLOR_WHITE 0xFF
#define COLOR_LIGHT_GRAY 0xB6

extern volatile char* CURRENT_BUFFER;

static const int bet_amounts[] = {10, 25, 50, 100, 250, 500, 1000};
#define BET_AMOUNT_COUNT (sizeof(bet_amounts) / sizeof(bet_amounts[0]))


#define GAME_MENU_BTN_Y 200
#define GAME_MENU_BTN_W 56
#define GAME_MENU_BTN_H 26
#define GAME_MENU_SCALE 1
#define GAME_MENU_BTN_GAP 12
#define GAME_MENU_BTN_STEP (GAME_MENU_BTN_W * GAME_MENU_SCALE + GAME_MENU_BTN_GAP)

#define GAME_MENU_BTN_COUNT 3
#define GAME_MENU_BTN_X0 (160 - (GAME_MENU_BTN_COUNT * GAME_MENU_BTN_STEP - GAME_MENU_BTN_GAP) / 2)

static const int red_suits[4]  = { SYMBOL_HEART, SYMBOL_DIAMOND, SYMBOL_HEART, SYMBOL_DIAMOND };
static const int black_suits[4] = { SYMBOL_SPADE, SYMBOL_CLUB,    SYMBOL_SPADE, SYMBOL_CLUB };

/*
=========================================================================================
                                    GENERAL FUNCTIONS
=========================================================================================
*/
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

void draw_background_border(char color_outline, char color_border, char color_background) {
    draw_rectangle(156, 116, 4, 4, color_outline, 2, 6);
    draw_rectangle(154, 114, 6, 6, color_border, 2, 6);
    draw_rectangle(152, 112, 8, 8, color_background, 2, 5);
}

static void draw_button(int x, int y, int w, int h, int scale, unsigned char bg, const int suits[4],
                             const char *label, int selected, int fill) {
    unsigned char border = selected ? COLOR_GOLD : COLOR_WHITE;
    int center = x + (w * scale) / 2;
    int text_scale = (scale > 1) ? scale / 2 : 1;

    // Indikator ovanför knappen (8x8 rutor, 2 rutor ovanför): rita om vald, sudda annars
    if (selected)
        draw_bitmap_1bit(SYMBOL(SYMBOL_DIAMOND), center - 4 * scale, y - 10 * scale, COLOR_GOLD, scale);
    else
        draw_rectangle(8, 8, center - 4 * scale, y - 10 * scale, COLOR_POKER, scale, 0);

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

void draw_ace_spread(int start_x, int start_y){
    Card ace;
    ace.value = 14;
    for (int i = 0; i < 4; i++) {
        ace.suit = i;
        draw_card(start_x + i * 22, start_y, 2, ace);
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




void draw_game_menu_buttons(int choice, int fill) {
    draw_button(GAME_MENU_BTN_X0 + 0 * GAME_MENU_BTN_STEP, GAME_MENU_BTN_Y, GAME_MENU_BTN_W, GAME_MENU_BTN_H, GAME_MENU_SCALE, 
        COLOR_RED, red_suits,  "EXIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(GAME_MENU_BTN_X0 + 1 * GAME_MENU_BTN_STEP, GAME_MENU_BTN_Y, GAME_MENU_BTN_W, GAME_MENU_BTN_H, GAME_MENU_SCALE, 
        COLOR_BLACK, black_suits, "BET", choice == 1, choice == 1 ? fill : 0);
    draw_button(GAME_MENU_BTN_X0 + 2 * GAME_MENU_BTN_STEP, GAME_MENU_BTN_Y, GAME_MENU_BTN_W, GAME_MENU_BTN_H, GAME_MENU_SCALE, 
        COLOR_RED, red_suits, "START", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

void draw_game_bet_amount(int choice, int fill) {
    draw_rectangle(80, 40, 120, 82, COLOR_POKER, 1, 0);
    draw_bet_amount(160, 82, 2, bet_amounts, BET_AMOUNT_COUNT, choice, fill);
    swap_buffer();
}

static void draw_game_menu_static(int balance, int game_type) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  COLOR_POKER, 2, 5);

    draw_text_centered(160, 22, game_type ? "BLACKJACK" : "RIDE THE BUS", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BALANCE -", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(balance, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

void draw_game_menu(int choice, int balance, int start_bet, int game_type) {
    for (int i = 0; i < 2; i++) {
        draw_game_menu_static(balance, game_type);
        draw_bet_amount(160, 82, 2, bet_amounts, BET_AMOUNT_COUNT, start_bet, 0);
        draw_game_menu_buttons(choice, 0);
    }
}

/*
=========================================================================================
                                    START MENU
=========================================================================================
*/

//Offset and size settings
#define MENU_BTN_Y 120
#define MENU_BTN_W 64
#define MENU_BTN_H 26
#define MENU_SCALE 2
#define MENU_BTN_GAP 16 
#define MENU_BTN_STEP (MENU_BTN_W * MENU_SCALE + MENU_BTN_GAP)

#define MENU_BTN_COUNT 2
#define MENU_BTN_X0 (160 - (MENU_BTN_COUNT * MENU_BTN_STEP - MENU_BTN_GAP) / 2)

// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_menu_buttons(int choice, int fill) {
    draw_button(MENU_BTN_X0 + 0 * MENU_BTN_STEP, MENU_BTN_Y, MENU_BTN_W, MENU_BTN_H, MENU_SCALE,
        COLOR_RED, red_suits,  "RIDE THE BUS", choice == 0, choice == 0 ? fill : 0);
    draw_button(MENU_BTN_X0 + 1 * MENU_BTN_STEP, MENU_BTN_Y, MENU_BTN_W, MENU_BTN_H, MENU_SCALE,
        COLOR_BLACK, black_suits, "BLACKJACK", choice == 1, choice == 1 ? fill : 0);
    swap_buffer();
}

// Ritar allt som inte ändras: bakgrund, ram, titel, ess och instruktion
static void draw_menu_static(void) {

    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_background_border(COLOR_FELT_D, COLOR_GOLD, COLOR_POKER);

    // Titel
    draw_text_centered(160, 22, "PECUNIA", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- CASINO -", COLOR_WHITE, 1);

    // Solfjäder med de fyra essen
    draw_ace_spread(118, 70);

    //Instruction text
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

//Offset and size settings for menu
#define RIDE_MENU_BTN_Y 200
#define RIDE_MENU_BTN_W 56
#define RIDE_MENU_BTN_H 26
#define RIDE_MENU_SCALE 1
#define RIDE_MENU_BTN_GAP 12
#define RIDE_MENU_BTN_STEP (RIDE_MENU_BTN_W * RIDE_MENU_SCALE + RIDE_MENU_BTN_GAP)

#define RIDE_MENU_BTN_COUNT 3
#define RIDE_MENU_BTN_X0 (160 - (RIDE_MENU_BTN_COUNT * RIDE_MENU_BTN_STEP - RIDE_MENU_BTN_GAP) / 2)

//Offset and size settings for round 1-3
#define RIDE_ROUND_BTN_Y 200
#define RIDE_ROUND_BTN_W 56
#define RIDE_ROUND_BTN_H 26
#define RIDE_ROUND_SCALE 1
#define RIDE_ROUND_BTN_GAP 12
#define RIDE_ROUND_BTN_STEP (RIDE_ROUND_BTN_W * RIDE_ROUND_SCALE + RIDE_ROUND_BTN_GAP)

#define RIDE_ROUND_BTN_COUNT 3
#define RIDE_ROUND_BTN_X0 (160 - (RIDE_ROUND_BTN_COUNT * RIDE_ROUND_BTN_STEP - RIDE_ROUND_BTN_GAP) / 2)

//Offset and size settings for round 4
#define RIDE_ROUND4_BTN_Y 200
#define RIDE_ROUND4_BTN_W 56
#define RIDE_ROUND4_BTN_H 26
#define RIDE_ROUND4_SCALE 1
#define RIDE_ROUND4_BTN_GAP 12
#define RIDE_ROUND4_BTN_STEP (RIDE_ROUND4_BTN_W * RIDE_ROUND4_SCALE + RIDE_ROUND4_BTN_GAP)

#define RIDE_ROUND4_BTN_COUNT 5
#define RIDE_ROUND4_BTN_X0 (160 - (RIDE_ROUND4_BTN_COUNT * RIDE_ROUND4_BTN_STEP - RIDE_ROUND4_BTN_GAP) / 2)

//Offset and size settings for end button
#define RIDE_END_BTN_Y 200
#define RIDE_END_BTN_W 56
#define RIDE_END_BTN_H 26
#define RIDE_END_SCALE 1
#define RIDE_END_BTN_GAP 12
#define RIDE_END_BTN_STEP (RIDE_END_BTN_W * RIDE_END_SCALE + RIDE_END_BTN_GAP)

#define RIDE_END_BTN_COUNT 5
#define RIDE_END_BTN_X0 (160 - (RIDE_END_BTN_COUNT * RIDE_END_BTN_STEP - RIDE_END_BTN_GAP) / 2)

void draw_ride_playing_cards(struct ride_the_bus* game){

    int card_size = 2;
    int start_x = 50;
    int offset_x = 40;
    int start_y = 100;
    int offset_y = 0;
    
    for(int i = 0; i < game->drawn_cards; i++){
        draw_card(start_x + (i * offset_x), start_y + (i * offset_y), card_size, game->cards[i]);
    }
}

void draw_ride_lose(){
    draw_text_centered(160, 32, "YOU LOST", COLOR_RED, 2);
}

void draw_ride_win(){
    draw_text_centered(160, 32, "YOU WIN!", COLOR_WHITE, 2);
}

static void draw_ride_static(int balance) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_background_border(COLOR_FELT_D, COLOR_GOLD, COLOR_POKER);

    //Titel
    draw_text_centered(160, 22, "RIDE THE BUS", COLOR_GOLD, 3);

    //Balance
    draw_text_centered(160, 52, "- BALANCE -", COLOR_WHITE, 1);
    char balanceStr[12];
    intToStr(balance, balanceStr);
    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

/*
Ride the bus menu
*/

// Ritar om båda knapparna utifrån läget. fill gäller bara den valda knappen.
void draw_ride_menu_buttons(int choice, int fill) {
    draw_button(RIDE_MENU_BTN_X0 + 0 * RIDE_MENU_BTN_STEP, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_RED, red_suits,  "EXIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_MENU_BTN_X0 + 1 * RIDE_MENU_BTN_STEP, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_BLACK, black_suits, "BET", choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_MENU_BTN_X0 + 2 * RIDE_MENU_BTN_STEP, RIDE_MENU_BTN_Y, RIDE_MENU_BTN_W, RIDE_MENU_BTN_H, RIDE_MENU_SCALE, 
        COLOR_RED, red_suits, "START", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

void draw_ride_menu(int choice, int balance) {
    for (int i = 0; i < 2; i++) {
        draw_ride_static(balance);
        draw_ride_menu_buttons(choice, 0);
    }
}

/*
Ride the bus round 1 menu
*/
void draw_ride_round1_buttons(int choice, int fill){
    draw_button(RIDE_ROUND_BTN_X0 + 0 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 1 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_BLACK, black_suits, "RED", choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 2 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, red_suits, "BLACK", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

/*
Ride the bus round 2 menu
*/

void draw_ride_round2_buttons(int choice, int fill){
    draw_button(RIDE_ROUND_BTN_X0 + 0 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 1 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_BLACK, black_suits, "LOWER", choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 2 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, red_suits, "HIGHER", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

/*
Ride the bus round 3 menu
*/

void draw_ride_round3_buttons(int choice, int fill){
    draw_button(RIDE_ROUND_BTN_X0 + 0 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 1 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_BLACK, black_suits, "INSIDE", choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_ROUND_BTN_X0 + 2 * RIDE_ROUND_BTN_STEP, RIDE_ROUND_BTN_Y, RIDE_ROUND_BTN_W, RIDE_ROUND_BTN_H, RIDE_ROUND_SCALE, 
        COLOR_RED, red_suits, "OUTSIDE", choice ==2, choice == 2 ? fill : 0);
    swap_buffer();
}

/*
Ride the bus round 4 menu
*/

void draw_ride_round4_buttons(int choice, int fill){
    draw_button(RIDE_ROUND4_BTN_X0 + 0 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 1 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_BLACK, black_suits, "CLUB", choice == 1, choice == 1 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 2 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits, "DIAMOND", choice ==2, choice == 2 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 2 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits, "HEART", choice ==3, choice == 3 ? fill : 0);
    draw_button(RIDE_ROUND4_BTN_X0 + 2 * RIDE_ROUND4_BTN_STEP, RIDE_ROUND4_BTN_Y, RIDE_ROUND4_BTN_W, RIDE_ROUND4_BTN_H, RIDE_ROUND4_SCALE, 
        COLOR_RED, red_suits, "SPADE", choice ==4, choice == 4 ? fill : 0);
    swap_buffer();
}

/*
Helper funciton regarding which round buttons to draw
*/
void draw_ride_current_buttons(int round, int choice, int fill) {
    switch (round) {
        case 1: draw_ride_round1_buttons(choice, fill); break;
        case 2: draw_ride_round2_buttons(choice, fill); break;
        case 3: draw_ride_round3_buttons(choice, fill); break;
        case 4: draw_ride_round4_buttons(choice, fill); break;
    }
}

/*
Draws the current state of ride the bus game
*/
void draw_ride_game(struct ride_the_bus *game, int choice) {
    for (int i = 0; i < 2; i++) {
        draw_ride_static(get_ride_the_bus_balance());
        draw_ride_playing_cards(game);
        draw_ride_current_buttons(game->round, choice, 0);
    }
}

/*
End screen
*/
void draw_ride_end_buttons(int choice, int fill){
    draw_button(RIDE_END_BTN_X0 + 0 * RIDE_END_BTN_STEP, RIDE_END_BTN_Y, RIDE_END_BTN_W, RIDE_END_BTN_H, RIDE_END_SCALE, 
        COLOR_RED, red_suits,  "FORFEIT", choice == 0, choice == 0 ? fill : 0);
}

void draw_ride_end(struct ride_the_bus * game){
    for (int i = 0; i < 2; i++) {
    draw_ride_static(get_ride_the_bus_balance());
    draw_ride_playing_cards(game);
    draw_ride_end_buttons(1, 1);
    if(game->win == 1){
        draw_text_centered(160, 52, "- YOU WIN -", COLOR_WHITE, 1);
    } else {
        draw_text_centered(160, 52, "- YOU LOSE -", COLOR_RED, 1);
        }
    }
}


/*
=========================================================================================
                                    BLACKJACK
=========================================================================================
*/

#define GAME_MENU_BTN_Y      200
#define GAME_MENU_BTN_W      56     // rutor, minst 52
#define GAME_MENU_BTN_H      26     // rutor
#define GAME_MENU_SCALE      1
#define GAME_MENU_BTN_GAP    12     // pixlar mellan knapparna
#define GAME_MENU_BTN_STEP   (GAME_MENU_BTN_W * GAME_MENU_SCALE + GAME_MENU_BTN_GAP)

// Antal knappar som visas. Första knappen placeras så att raden blir centrerad.
#define GAME_MENU_BTN_COUNT  3
#define GAME_MENU_BTN_X0     (160 - (GAME_MENU_BTN_COUNT * GAME_MENU_BTN_STEP - GAME_MENU_BTN_GAP) / 2)

#define BLACKJACK_PLAYING_BTN_COUNT  2
#define BLACKJACK_PLAYING_BTN_X0     (160 - (BLACKJACK_PLAYING_BTN_COUNT * GAME_MENU_BTN_STEP - GAME_MENU_BTN_GAP) / 2)

#define BLACKJACK_END_BTN_COUNT  1
#define BLACKJACK_END_BTN_X0     (160 - (BLACKJACK_END_BTN_COUNT * GAME_MENU_BTN_STEP - GAME_MENU_BTN_GAP) / 2)



static void draw_blackjack_playing_static(int bet_amount) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  COLOR_POKER, 2, 5);

    draw_text_centered(160, 22, "BLACKJACK", COLOR_GOLD, 3);
    draw_text_centered(160, 52, "- BET AMOUNT -", COLOR_WHITE, 1);

    draw_text_centered(160, 82, "DEALERS HAND", COLOR_WHITE, 1);

    draw_text_centered(160, 172, "YOUR HAND", COLOR_WHITE, 1);

    char balanceStr[12];
    intToStr(bet_amount, balanceStr);

    draw_text_centered(160, 62, balanceStr, COLOR_WHITE, 1);
}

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

void draw_blackjack_playing_buttons(int choice, int fill) {
    draw_button(BLACKJACK_PLAYING_BTN_X0 + 0 * GAME_MENU_BTN_STEP, GAME_MENU_BTN_Y, GAME_MENU_BTN_W, GAME_MENU_BTN_H, GAME_MENU_SCALE, 
        COLOR_RED, red_suits,  "HIT", choice == 0, choice == 0 ? fill : 0);
    draw_button(BLACKJACK_PLAYING_BTN_X0 + 1 * GAME_MENU_BTN_STEP, GAME_MENU_BTN_Y, GAME_MENU_BTN_W, GAME_MENU_BTN_H, GAME_MENU_SCALE, 
        COLOR_BLACK, black_suits, "STAND", choice == 1, choice == 1 ? fill : 0);

    swap_buffer();
}


void draw_blackjack_playing(int choice, struct blackjack* game) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_playing_static(game->bet_amount);
        draw_blackjack_playing_buttons(choice, 0);
    }
}

void draw_blackjack_end_static(int bet_amount, int end_state, float bet_multiplier) {
    draw_blank_background(COLOR_POKER);

    // Ram runt hela skärmen: mörk filt, guldlinje, filt innanför
    draw_rectangle(156, 116, 4,  4,  COLOR_FELT_D, 2, 6);
    draw_rectangle(154, 114, 6,  6,  COLOR_GOLD,   2, 6);
    draw_rectangle(152, 112, 8,  8,  COLOR_POKER, 2, 5);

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

void draw_blackjack_end_buttons(int choice, int fill) {
    draw_button(BLACKJACK_END_BTN_X0 + 0 * GAME_MENU_BTN_STEP, GAME_MENU_BTN_Y, GAME_MENU_BTN_W, GAME_MENU_BTN_H, GAME_MENU_SCALE, 
        COLOR_RED, red_suits,  "OK", choice == 0, choice == 0 ? fill : 0);

    swap_buffer();
}

void draw_blackjack_end(int choice, struct blackjack* game, int end_state, float bet_multiplier) {
    for (int i = 0; i < 2; i++) {
        draw_blackjack_end_static(game->bet_amount, end_state, bet_multiplier);
        draw_blackjack_playing_cards(game, 0);
        draw_blackjack_end_buttons(choice, 0);
    }
}